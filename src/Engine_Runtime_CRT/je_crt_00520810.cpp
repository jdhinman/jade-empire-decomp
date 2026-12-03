// Function: je_crt_00520810
// Address:  0x00520810 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:40.781Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520810
/*
 * Notes:
 * Virtual destructor (VA 0x00520810, 148 bytes, 42 instructions, __thiscall with `this` in ECX and 0 stack arguments) for a derived UI widget/control class. On entry it installs the derived vtable at `+0x00` and sets up an MSVC .NET 2003 `/EHsc` `fs:0x0` unwind frame at state `2` covering the three subobjects that require teardown. If the parent container pointer at `+0x28` (`m_pParent`) is non-null, it checks whether `m_pParent+0x14` points to `this`; if so, it notifies the parent via virtual slot `+0x20` (`OnChildDestroyed(this)`). It then reloads `this+0x28` (avoiding an extra callee-saved register and tolerating state changes across the virtual call) and clears `m_pParent+0x18` to null if that slot still references `this`. Teardown then proceeds in strict reverse C++ declaration order with matching EH state transitions: byte-store to state `1` before calling the non-inlined member destructor at `+0x54` (`je_ui_0052aab0`), byte-store to state `0` before running the inlined buffer destructor at `+0x34` (which null-checks `[this+0x34]` and releases it via `__cdecl` `operator delete` / `je_crt_006b2306`), and dword-store to `-1` before running the inlined base destructor (restoring the base vtable at `+0x00` and invoking the base member destructor at `+0x1C`, `je_render_005a1a50`). Edge cases: null `m_pParent` skips all parent dereferences, null `+0x34` skips deallocation, and if the parent virtual callback throws, SEH safely unwinds `+0x54`, `+0x34`, and the base class.
 */

#include "je_common.h"

struct UIBaseMember {
    uint32_t m_data;
    ~UIBaseMember();
};

struct UIBase {
    uint32_t m_pad04[6];
    UIBaseMember m_member1C;
    uint32_t m_pad20[2];
    virtual ~UIBase() {}
};

struct UIMember54 {
    uint32_t m_data;
    ~UIMember54();
};

struct UIOwnedBuffer {
    void *m_pData;
    ~UIOwnedBuffer() {
        if (m_pData != 0) {
            operator delete(m_pData);
        }
    }
};

struct sub_00520810;

struct UIParent {
    uint32_t m_pad04[4];
    sub_00520810 *m_pFocused;
    sub_00520810 *m_pHovered;
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void OnChildDestroyed(sub_00520810 *child);
};

struct sub_00520810 : public UIBase {
    UIParent *m_pParent;
    uint32_t m_pad2C[2];
    UIOwnedBuffer m_buffer34;
    uint32_t m_pad38[7];
    UIMember54 m_member54;
    virtual ~sub_00520810();
};

sub_00520810::~sub_00520810() {
    if (m_pParent != 0) {
        if (m_pParent->m_pFocused == this) {
            m_pParent->OnChildDestroyed(this);
        }
        if (m_pParent->m_pHovered == this) {
            m_pParent->m_pHovered = 0;
        }
    }
}
