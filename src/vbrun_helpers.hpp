// Shared parts of the VBRUN helpers (REQ-0002 to REQ-0006).
//
// The helpers are written from the disassembly of the installed MSVBVM60
// 6.00.9848 (see requirements/vbrun/implementation-status.md): each one has
// the argument list and the result the reference code has, and the same
// observable effect on its arguments. They are exported under the names and
// ordinals of the reference (wfcvbrun.def); the calling convention is
// `__stdcall` on x86, the only architecture whose binaries import them.

#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <oleauto.h>

#include <string>
#include <string_view>
#include <vector>

namespace vbrun {

// A run-time error of the program (`Err.Number`): remembered for the thread
// that raised it (set_error), then signalled (signal_error). Returns the
// HRESULT a helper hands back for the error; while a compiled program runs
// on x86 it does not return, the error goes to the program's handler.
HRESULT raise(int vb_error);

// InStrB counts bytes, including an odd final byte of a BSTR.
inline LONG find_in_bstr_bytes(BSTR needle, BSTR haystack, LONG start) {
    const UINT count = SysStringByteLen(haystack);
    if (count == 0 || (start >= 1 && static_cast<UINT>(start) > count)) {
        return 0;
    }
    const UINT target_count = SysStringByteLen(needle);
    if (target_count == 0) {
        return start;
    }
    if (start < 1) {
        static_cast<void>(raise(5));
        return 0;
    }
    const std::string_view source(reinterpret_cast<const char*>(haystack),
                                  count);
    const std::string_view target(reinterpret_cast<const char*>(needle),
                                  target_count);
    const auto position = source.find(target, static_cast<UINT>(start - 1));
    return position == source.npos ? 0 : static_cast<LONG>(position + 1);
}

// The error is remembered (its details cleared) but not signalled: for the
// helpers that only set the number (Err.Number = n) or add details first.
void set_error(int vb_error);

// The error of the thread, if any, goes to the On Error handler of the
// running compiled program: an exception 0xC000008F with two parameters,
// which __vbaExceptHandler turns into the thread's error. Nothing happens
// outside a compiled program (no program started with ThunRTMain), on other
// architectures, or inside a QuietErrors scope.
void signal_error();

// The VBA Collection (helpers_collection.cpp): its class, and a new one
// (one reference).
bool is_collection_class(const CLSID& clsid);
IUnknown* new_collection();

// ThunRTMain marks the process as running a compiled program.
void set_program_running(bool running);
bool program_running();

// While one exists on the thread, errors are only remembered (the exception
// handler records the error of an exception this way).
class QuietErrors {
public:
    QuietErrors();
    ~QuietErrors();
    QuietErrors(const QuietErrors&) = delete;
    QuietErrors& operator=(const QuietErrors&) = delete;
};

// What the Err object keeps besides the number, per thread: it is cleared
// whenever a new error is raised.
struct ErrorDetail {
    std::wstring source;
    std::wstring description;
    std::wstring help_file;
    LONG help_context = 0;
};
ErrorDetail& error_detail();

// The error most recently raised on this thread (0 for none).
int last_error();
void clear_error();

// Erl (the line number of the failing statement) and Err.LastDllError (the
// system error code of the last Declare'd call), both per thread.
int erl();
void set_erl(int line);
DWORD last_dll_error();
void set_last_dll_error(DWORD code);

// The Visual Basic error number for an HRESULT (the reference maps a few
// well-known results and keeps the code of `0x800Axxxx` results).
int error_of_hresult(HRESULT result);

// Raises the error for a failed HRESULT; returns the HRESULT to hand back.
HRESULT raise_hresult(HRESULT result);

// The message of a Visual Basic error number (the generic one when there is
// none; null for 0).
const wchar_t* error_message(int number);

// One key press or release of SendKeys: a virtual key, or (unicode) the
// character itself.
struct KeyEvent {
    WORD key;
    bool up;
    bool unicode;
};

// The key events for a SendKeys string (+ shift, ^ control, % alt, ~ enter,
// ( ) groups, {NAME} and {NAME count} for named keys); false when the string
// is not valid (SendKeys then raises error 5).
bool parse_send_keys(const std::wstring& text, std::vector<KeyEvent>& events);

}  // namespace vbrun
