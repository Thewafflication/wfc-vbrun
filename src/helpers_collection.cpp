// The VBA Collection: `New Collection` in a compiled program (__vbaNew with
// the class {A4C4671C-499F-101B-BB78-00AA00383CBB}).
//
// The layout is that of the _Collection interface of the Visual Basic type
// library: after IDispatch come Item (+0x1c), Add (+0x20), Count (+0x24),
// Remove (+0x28) and _NewEnum (+0x2c), COM methods that a compiled program
// checks with __vbaHresultCheckObj (measured with a program compiled by
// VB6.EXE). Late binding and For Each go through IDispatch (Item is the
// default member, _NewEnum is DISPID_NEWENUM). Keys are compared as text,
// without regard to case. Errors: a duplicate key is 457, a missing key 5,
// an index outside 1 to Count 9, a key that is not a String 13, Before and
// After given together 5.

#include <new>
#include <string>
#include <utility>
#include <vector>

#include "vbrun_helpers.hpp"

namespace {

// {A4C4671C-499F-101B-BB78-00AA00383CBB}
const CLSID kClsidCollection = {
    0xA4C4671C,
    0x499F,
    0x101B,
    {0xBB, 0x78, 0x00, 0xAA, 0x00, 0x38, 0x3C, 0xBB}};

// {A4C46780-499F-101B-BB78-00AA00383CBB}
const IID kIidCollection = {0xA4C46780,
                            0x499F,
                            0x101B,
                            {0xBB, 0x78, 0x00, 0xAA, 0x00, 0x38, 0x3C, 0xBB}};

constexpr DISPID kItem = 0;
constexpr DISPID kAdd = 1;
constexpr DISPID kCount = 2;
constexpr DISPID kRemove = 3;

constexpr int kInvalidCall = 5;
constexpr int kOutOfRange = 9;
constexpr int kTypeMismatch = 13;
constexpr int kDuplicateKey = 457;

// The error is the thread's; the caller answers it as an HRESULT, which the
// compiled program's check (or the late-binding helper) raises.
HRESULT fail(const int error) {
    vbrun::set_error(error);
    return static_cast<HRESULT>(0x800A0000U | static_cast<unsigned>(error));
}

bool present(const VARIANT* const value) {
    return value != nullptr &&
           !(value->vt == VT_ERROR &&
             value->scode == static_cast<SCODE>(DISP_E_PARAMNOTFOUND));
}

// The value of an argument, with a reference followed.
VARIANT plain(const VARIANT* const value) {
    VARIANT copy;
    VariantInit(&copy);
    if (value != nullptr) {
        static_cast<void>(VariantCopyInd(&copy, const_cast<VARIANT*>(value)));
    }
    return copy;
}

bool same_key(const std::wstring& a, const BSTR b) {
    return CompareStringW(LOCALE_USER_DEFAULT, NORM_IGNORECASE, a.c_str(),
                          static_cast<int>(a.size()), b,
                          static_cast<int>(SysStringLen(b))) == CSTR_EQUAL;
}

ITypeInfo* collection_type_info() {
    static ITypeInfo* cached = nullptr;
    if (cached == nullptr) {
        ICreateTypeLib2* library = nullptr;
#if defined(_WIN64)
        const SYSKIND kind = SYS_WIN64;
#else
        const SYSKIND kind = SYS_WIN32;
#endif
        if (FAILED(
                CreateTypeLib2(kind, L"wfcvbrun-collection.tlb", &library))) {
            return nullptr;
        }
        ICreateTypeInfo* create = nullptr;
        if (SUCCEEDED(
                library->CreateTypeInfo(const_cast<LPOLESTR>(L"Collection"),
                                        TKIND_DISPATCH, &create))) {
            static_cast<void>(create->LayOut());
            static_cast<void>(create->QueryInterface(
                IID_ITypeInfo, reinterpret_cast<void**>(&cached)));
            create->Release();
        }
        library->Release();
        if (cached == nullptr) {
            return nullptr;
        }
    }
    cached->AddRef();
    return cached;
}

struct Entry {
    VARIANT value;
    std::wstring key;
    bool keyed = false;
};

// For Each over a Collection: the items as they were when the loop started.
class Enumerator : public IEnumVARIANT {
public:
    explicit Enumerator(std::vector<VARIANT> items)
        : items_(std::move(items)) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,
                                             void** object) override {
        if (object == nullptr) {
            return E_POINTER;
        }
        if (IsEqualIID(id, IID_IUnknown) || IsEqualIID(id, IID_IEnumVARIANT)) {
            *object = static_cast<IEnumVARIANT*>(this);
            AddRef();
            return S_OK;
        }
        *object = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&references_));
    }
    ULONG STDMETHODCALLTYPE Release() override {
        const LONG left = InterlockedDecrement(&references_);
        if (left == 0) {
            delete this;
        }
        return static_cast<ULONG>(left);
    }
    HRESULT STDMETHODCALLTYPE Next(const ULONG count, VARIANT* const out,
                                   ULONG* const fetched) override {
        ULONG given = 0;
        while (given < count && next_ < items_.size()) {
            VariantInit(&out[given]);
            static_cast<void>(VariantCopy(&out[given], &items_[next_]));
            ++given;
            ++next_;
        }
        if (fetched != nullptr) {
            *fetched = given;
        }
        return given == count ? S_OK : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE Skip(const ULONG count) override {
        next_ += count;
        return next_ <= items_.size() ? S_OK : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE Reset() override {
        next_ = 0;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Clone(IEnumVARIANT** const out) override {
        if (out == nullptr) {
            return E_POINTER;
        }
        std::vector<VARIANT> copies(items_.size());
        for (std::size_t at = 0; at < items_.size(); ++at) {
            VariantInit(&copies[at]);
            static_cast<void>(VariantCopy(&copies[at], &items_[at]));
        }
        auto* const clone = new (std::nothrow) Enumerator(std::move(copies));
        if (clone == nullptr) {
            return E_OUTOFMEMORY;
        }
        clone->next_ = next_;
        *out = clone;
        return S_OK;
    }

private:
    ~Enumerator() {
        for (VARIANT& item : items_) {
            VariantClear(&item);
        }
    }

    std::vector<VARIANT> items_;
    std::size_t next_ = 0;
    LONG references_ = 1;
};

class Collection : public IDispatch {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,
                                             void** object) override {
        if (object == nullptr) {
            return E_POINTER;
        }
        if (IsEqualIID(id, IID_IUnknown) || IsEqualIID(id, IID_IDispatch) ||
            IsEqualIID(id, kIidCollection)) {
            *object = static_cast<IDispatch*>(this);
            AddRef();
            return S_OK;
        }
        *object = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&references_));
    }
    ULONG STDMETHODCALLTYPE Release() override {
        const LONG left = InterlockedDecrement(&references_);
        if (left == 0) {
            delete this;
        }
        return static_cast<ULONG>(left);
    }

    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* const count) override {
        if (count == nullptr) {
            return E_POINTER;
        }
        *count = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID,
                                          ITypeInfo** const info) override {
        if (info == nullptr) {
            return E_POINTER;
        }
        *info = collection_type_info();
        return *info != nullptr ? S_OK : E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR* const names,
                                            const UINT count, LCID,
                                            DISPID* const ids) override {
        static const struct {
            const wchar_t* name;
            DISPID id;
        } kMembers[] = {{L"item", kItem},
                        {L"add", kAdd},
                        {L"count", kCount},
                        {L"remove", kRemove},
                        {L"_newenum", DISPID_NEWENUM}};
        HRESULT result = S_OK;
        for (UINT at = 0; at < count; ++at) {
            ids[at] = DISPID_UNKNOWN;
            bool found = false;
            for (const auto& member : kMembers) {
                if (at == 0 && _wcsicmp(names[at], member.name) == 0) {
                    ids[at] = member.id;
                    found = true;
                }
            }
            if (!found) {
                result = DISP_E_UNKNOWNNAME;
            }
        }
        return result;
    }
    HRESULT STDMETHODCALLTYPE Invoke(const DISPID id, REFIID, LCID, WORD,
                                     DISPPARAMS* const params,
                                     VARIANT* const result, EXCEPINFO*,
                                     UINT*) override {
        const UINT count = params == nullptr ? 0 : params->cArgs;
        // The arguments are in reverse order.
        const auto argument = [&](const UINT at) -> const VARIANT* {
            return at < count ? &params->rgvarg[count - 1 - at] : nullptr;
        };
        VARIANT ignored;
        VariantInit(&ignored);
        VARIANT* const out = result != nullptr ? result : &ignored;
        HRESULT status = S_OK;
        switch (id) {
            case kItem:
                if (count != 1) {
                    return DISP_E_BADPARAMCOUNT;
                }
                status = Item(argument(0), out);
                break;
            case kAdd:
                if (count < 1 || count > 4) {
                    return DISP_E_BADPARAMCOUNT;
                }
                status =
                    Add(argument(0), argument(1), argument(2), argument(3));
                break;
            case kCount:
                VariantInit(out);
                out->vt = VT_I4;
                status = Count(&out->lVal);
                break;
            case kRemove:
                if (count != 1) {
                    return DISP_E_BADPARAMCOUNT;
                }
                status = Remove(argument(0));
                break;
            case DISPID_NEWENUM:
                VariantInit(out);
                out->vt = VT_UNKNOWN;
                status = NewEnum(&out->punkVal);
                break;
            default:
                return DISP_E_MEMBERNOTFOUND;
        }
        VariantClear(&ignored);
        return status;
    }

    // The members, in the order of the interface after IDispatch.
    virtual HRESULT STDMETHODCALLTYPE Item(const VARIANT* const index,
                                           VARIANT* const result) {
        if (result == nullptr) {
            return E_POINTER;
        }
        VariantInit(result);
        std::size_t at = 0;
        const int error = position(index, at);
        if (error != 0) {
            return fail(error);
        }
        return VariantCopy(result, &items_[at].value);
    }
    virtual HRESULT STDMETHODCALLTYPE Add(const VARIANT* const item,
                                          const VARIANT* const key,
                                          const VARIANT* const before,
                                          const VARIANT* const after) {
        Entry entry;
        VariantInit(&entry.value);
        if (present(key)) {
            VARIANT text = plain(key);
            if (text.vt != VT_BSTR) {
                VariantClear(&text);
                return fail(kTypeMismatch);
            }
            for (const Entry& existing : items_) {
                if (existing.keyed && same_key(existing.key, text.bstrVal)) {
                    VariantClear(&text);
                    return fail(kDuplicateKey);
                }
            }
            entry.key.assign(text.bstrVal == nullptr ? L"" : text.bstrVal,
                             SysStringLen(text.bstrVal));
            entry.keyed = true;
            VariantClear(&text);
        }
        std::size_t insert = items_.size();
        if (present(before) && present(after)) {
            return fail(kInvalidCall);
        }
        if (present(before) || present(after)) {
            std::size_t at = 0;
            const int error = position(present(before) ? before : after, at);
            if (error != 0) {
                return fail(error);
            }
            insert = present(before) ? at : at + 1;
        }
        if (item != nullptr) {
            entry.value = plain(item);
        }
        items_.insert(items_.begin() + static_cast<std::ptrdiff_t>(insert),
                      std::move(entry));
        return S_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE Count(LONG* const count) {
        if (count == nullptr) {
            return E_POINTER;
        }
        *count = static_cast<LONG>(items_.size());
        return S_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE Remove(const VARIANT* const index) {
        std::size_t at = 0;
        const int error = position(index, at);
        if (error != 0) {
            return fail(error);
        }
        VariantClear(&items_[at].value);
        items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(at));
        return S_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE NewEnum(IUnknown** const out) {
        if (out == nullptr) {
            return E_POINTER;
        }
        std::vector<VARIANT> copies(items_.size());
        for (std::size_t at = 0; at < items_.size(); ++at) {
            VariantInit(&copies[at]);
            static_cast<void>(VariantCopy(&copies[at], &items_[at].value));
        }
        auto* const enumerator =
            new (std::nothrow) Enumerator(std::move(copies));
        if (enumerator == nullptr) {
            return E_OUTOFMEMORY;
        }
        *out = enumerator;
        return S_OK;
    }

private:
    ~Collection() {
        for (Entry& entry : items_) {
            VariantClear(&entry.value);
        }
    }

    // The position (from 0) of an index (a number from 1) or a key; the
    // Visual Basic error when there is none.
    int position(const VARIANT* const index, std::size_t& at) const {
        if (!present(index)) {
            return kInvalidCall;
        }
        VARIANT value = plain(index);
        int error = 0;
        if (value.vt == VT_BSTR) {
            error = kInvalidCall;
            for (std::size_t i = 0; i < items_.size(); ++i) {
                if (items_[i].keyed && same_key(items_[i].key, value.bstrVal)) {
                    at = i;
                    error = 0;
                    break;
                }
            }
        } else if (value.vt == VT_EMPTY || value.vt == VT_NULL ||
                   value.vt == VT_ERROR) {
            error = kInvalidCall;
        } else {
            VARIANT number;
            VariantInit(&number);
            if (FAILED(VariantChangeType(&number, &value, 0, VT_I4))) {
                error = kTypeMismatch;
            } else if (number.lVal < 1 ||
                       static_cast<std::size_t>(number.lVal) > items_.size()) {
                error = kOutOfRange;
            } else {
                at = static_cast<std::size_t>(number.lVal) - 1;
            }
        }
        VariantClear(&value);
        return error;
    }

    std::vector<Entry> items_;
    LONG references_ = 1;
};

}  // namespace

namespace vbrun {

bool is_collection_class(const CLSID& clsid) {
    return IsEqualCLSID(clsid, kClsidCollection) != FALSE;
}

IUnknown* new_collection() {
    return static_cast<IDispatch*>(new (std::nothrow) Collection());
}

}  // namespace vbrun
