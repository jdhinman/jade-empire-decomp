// Function: je_crt_00517d50
// Address:  0x00517d50 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:20.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517d50
/*
 * Notes:
 * Purpose: Event handler member function (`__thiscall`, callee-clean `ret 0x8`) on a UI panel/widget controller (`ControlPanel::sub_00517d50(void* sender, int eventType)`). When `eventType == 1` (e.g., focus/selection notification), it compares the `sender` control pointer against the address of an embedded sub-control at `this + 0xd4`. If it matches, it retrieves the target display via the zero-argument virtual slot 0 (`vtable[0]`) on the owner pointer at `this + 0x28` and invokes `je_crt_00560520(0x1fc14)` to set localized TLK string ID `130068` (`0x1fc14`). Otherwise, it constructs a 12-byte local string object via `je_crt_006534b0(const char*)`, calls `vtable[0]` on `this + 0x28`, passes the local object by reference to `je_crt_00560500(const LocalizedStr&)`, and destroys it via `je_render_005a1a50()`. Struct offsets: `0x28` (`DisplayOwner*`), `0xd4` (embedded control compared by address). ABI/codegen notes: Under `/EHsc`, the 12-byte local object (`sub esp, 0xc`) establishes a standard `fs:0x0` SEH frame with trylevel `0` active across the virtual call and `SetText` invocation and reset to `-1` prior to the destructor call. Because `GetDisplay()` takes zero stack arguments, MSVC pushes the `SetText` argument prior to `call DWORD PTR [edx]` and passes `eax` straight into `ecx` for the chained method call. Using a named local variable (or implicit conversion) rather than an explicit temporary prevents MSVC from reusing the constructor's `eax` return value, yielding the exact `lea eax,[esp+0x4]` and `edx` vtable allocation. Edge cases: Any `eventType != 1` exits immediately after restoring the SEH chain without touching `m_displayOwner`.
 */

#include "je_common.h"

struct LocalizedStr {
    uint32_t m_data[3];
    LocalizedStr(const char* text);
    ~LocalizedStr();
};

struct TextDisplay {
    void SetText(const LocalizedStr& text);
    void SetTextById(uint32_t strRef);
};

struct DisplayOwner {
    virtual TextDisplay* GetDisplay() = 0;
};

struct ControlPanel {
    uint8_t m_pad00[0x28];
    DisplayOwner* m_displayOwner;
    uint8_t m_pad2C[0xA8];
    uint32_t m_control;

    void sub_00517d50(void* sender, int eventType);
};

void ControlPanel::sub_00517d50(void* sender, int eventType) {
    if (eventType == 1) {
        if (sender == &m_control) {
            m_displayOwner->GetDisplay()->SetTextById(0x1fc14);
        } else {
            LocalizedStr tmp("");
            m_displayOwner->GetDisplay()->SetText(tmp);
        }
    }
}
