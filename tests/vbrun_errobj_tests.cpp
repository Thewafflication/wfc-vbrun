// The Err object: the members through the interface as compiled code calls
// them (COM methods) and through late binding.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <oleauto.h>

#include <cstdio>
#include <cwchar>

#include "../src/vbrun_helpers.hpp"

extern "C" {
IDispatch* WINAPI rtcErrObj();
}

namespace {

int failures = 0;

void expect(const bool ok, const char* const what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

// The interface as the Visual Basic type library lays it out: COM methods,
// as a compiled program calls them.
struct IErr : IDispatch {
    virtual HRESULT STDMETHODCALLTYPE get_Number(LONG* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Number(LONG number) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Source(BSTR* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Source(BSTR text) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Description(BSTR* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Description(BSTR text) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_HelpFile(BSTR* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HelpFile(BSTR text) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_HelpContext(LONG* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HelpContext(LONG context) = 0;
    virtual HRESULT STDMETHODCALLTYPE Raise(LONG number, const VARIANT* source,
                                            const VARIANT* description,
                                            const VARIANT* help_file,
                                            const VARIANT* help_context) = 0;
    virtual HRESULT STDMETHODCALLTYPE Clear() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_LastDllError(LONG* value) = 0;
};

LONG err_number(IErr* const err) {
    LONG value = -1;
    return err->get_Number(&value) == S_OK ? value : -1;
}

LONG help_context(IErr* const err) {
    LONG value = -1;
    return err->get_HelpContext(&value) == S_OK ? value : -1;
}

LONG last_dll_error(IErr* const err) {
    LONG value = -1;
    return err->get_LastDllError(&value) == S_OK ? value : -1;
}

BSTR text_of(IErr* const err,
             HRESULT (STDMETHODCALLTYPE IErr::*getter)(BSTR*)) {
    BSTR value = nullptr;
    return (err->*getter)(&value) == S_OK ? value : nullptr;
}

VARIANT absent() {
    VARIANT value;
    VariantInit(&value);
    value.vt = VT_ERROR;
    value.scode = DISP_E_PARAMNOTFOUND;
    return value;
}

VARIANT text(const wchar_t* const characters) {
    VARIANT value;
    VariantInit(&value);
    value.vt = VT_BSTR;
    value.bstrVal = SysAllocString(characters);
    return value;
}

bool same(BSTR got, const wchar_t* const wanted) {
    const bool equal = got != nullptr && std::wcscmp(got, wanted) == 0;
    SysFreeString(got);
    return equal;
}

DISPID id_of(IDispatch* const object, const wchar_t* const name) {
    DISPID id = DISPID_UNKNOWN;
    LPOLESTR names[1] = {const_cast<LPOLESTR>(name)};
    object->GetIDsOfNames(IID_NULL, names, 1, LOCALE_USER_DEFAULT, &id);
    return id;
}

}  // namespace

int main() {
    IDispatch* const object = rtcErrObj();
    expect(object != nullptr, "the Err object");
    IErr* const err = static_cast<IErr*>(object);
    vbrun::clear_error();

    // Number and the message that goes with it.
    expect(err_number(err) == 0, "no error");
    err->put_Number(11);
    expect(err_number(err) == 11, "Err.Number = 11");
    expect(same(text_of(err, &IErr::get_Description), L"Division by zero"),
           "the description of error 11");
    expect(same(text_of(err, &IErr::get_Source), L""), "no source");

    // Setting Description and Source.
    BSTR own = SysAllocString(L"my words");
    err->put_Description(own);
    SysFreeString(own);
    own = SysAllocString(L"MyApp");
    err->put_Source(own);
    SysFreeString(own);
    err->put_HelpContext(42);
    expect(same(text_of(err, &IErr::get_Description), L"my words"),
           "Err.Description");
    expect(same(text_of(err, &IErr::get_Source), L"MyApp"), "Err.Source");
    expect(help_context(err) == 42, "Err.HelpContext");

    // Raise with details.
    VARIANT source = text(L"Tester");
    VARIANT description = text(L"it broke");
    VARIANT none = absent();
    VARIANT context = {};
    VariantInit(&context);
    context.vt = VT_I4;
    context.lVal = 7;
    expect(err->Raise(1234, &source, &description, &none, &context) ==
               static_cast<HRESULT>(0x800A04D2),
           "Err.Raise answers the error as an HRESULT");
    expect(err_number(err) == 1234 && vbrun::last_error() == 1234,
           "Err.Raise sets the number");
    expect(same(text_of(err, &IErr::get_Description), L"it broke"),
           "Raise description");
    expect(same(text_of(err, &IErr::get_Source), L"Tester"), "Raise source");
    expect(help_context(err) == 7, "Raise help context");
    expect(same(text_of(err, &IErr::get_HelpFile), L""),
           "Raise without a help file");

    // Raise of zero is error 5; a new error clears the details.
    expect(err->Raise(0, &none, &none, &none, &none) ==
               static_cast<HRESULT>(0x800A0005),
           "Err.Raise 0 answers error 5");
    expect(err_number(err) == 5, "Err.Raise 0 is error 5");
    expect(same(text_of(err, &IErr::get_Source), L""),
           "a new error clears the source");

    // Clear.
    err->Clear();
    expect(err_number(err) == 0 && vbrun::last_error() == 0, "Err.Clear");

    // LastDllError.
    vbrun::set_last_dll_error(87);
    expect(last_dll_error(err) == 87, "Err.LastDllError");

    // The interfaces it answers to.
    IUnknown* unknown = nullptr;
    expect(object->QueryInterface(IID_IUnknown,
                                  reinterpret_cast<void**>(&unknown)) == S_OK &&
               unknown != nullptr,
           "QueryInterface for IUnknown");
    if (unknown != nullptr) {
        unknown->Release();
    }
    void* other = nullptr;
    expect(object->QueryInterface(IID_IStream, &other) == E_NOINTERFACE,
           "no other interface");

    // Late binding: Err.Number = 3, Err.Description, Err.Raise 9, , "d".
    const DISPID number = id_of(object, L"Number");
    const DISPID desc = id_of(object, L"description");
    const DISPID raise = id_of(object, L"Raise");
    expect(number == 0 && desc != DISPID_UNKNOWN && raise != DISPID_UNKNOWN,
           "names of members");
    VARIANT value;
    VariantInit(&value);
    value.vt = VT_I4;
    value.lVal = 3;
    DISPID put_id = DISPID_PROPERTYPUT;
    DISPPARAMS put = {&value, &put_id, 1, 1};
    expect(object->Invoke(number, IID_NULL, 0, DISPATCH_PROPERTYPUT, &put,
                          nullptr, nullptr, nullptr) == S_OK &&
               err_number(err) == 3,
           "Err.Number = 3 by late binding");
    VARIANT got;
    VariantInit(&got);
    DISPPARAMS no_args = {nullptr, nullptr, 0, 0};
    expect(object->Invoke(number, IID_NULL, 0, DISPATCH_PROPERTYGET, &no_args,
                          &got, nullptr, nullptr) == S_OK &&
               got.vt == VT_I4 && got.lVal == 3,
           "Err.Number by late binding");
    VARIANT args[3];  // reverse order: Description, Source, Number
    args[0] = text(L"late");
    args[1] = none;
    VariantInit(&args[2]);
    args[2].vt = VT_I4;
    args[2].lVal = 9;
    DISPPARAMS raise_args = {args, nullptr, 3, 0};
    expect(object->Invoke(raise, IID_NULL, 0, DISPATCH_METHOD, &raise_args,
                          nullptr, nullptr, nullptr) == S_OK &&
               err_number(err) == 9,
           "Err.Raise by late binding");
    expect(same(text_of(err, &IErr::get_Description), L"late"),
           "the description of a late Raise");
    VariantClear(&args[0]);
    VariantClear(&source);
    VariantClear(&description);

    err->Clear();
    object->Release();
    if (failures == 0) {
        std::puts("errobj ok");
    }
    return failures == 0 ? 0 : 1;
}
