// Function: je_crt_00526c80
// Address:  0x00526c80 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:08.783Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526c80
/*
 * Notes:
 * Purpose: Virtual destructor (sub_00526c80) for a derived polymorphic class that owns three heap-allocated polymorphic child objects and inherits from a polymorphic base class containing a UI subobject destroyed by je_ui_0052aab0.
 * 
 * Struct Layout & Offsets:
 * - +0x00: vftable pointer (set to derived vftable on entry, then restored to base vftable when inlined CBase::~CBase() executes).
 * - +0x04..+0x13: 16 bytes of base-class fields.
 * - +0x14: Embedded CUiSubObj member whose out-of-line destructor is je_ui_0052aab0.
 * - +0x18..+0xB3: 0x9C bytes of additional base/derived state.
 * - +0xB4, +0xB8, +0xBC: Three owned pointers (m_pObj0, m_pObj1, m_pObj2) to polymorphic objects whose vtable slot 0 is a virtual scalar deleting destructor.
 * 
 * ABI & Codegen Rationale: Compiled as a __thiscall virtual destructor under MSVC .NET 2003 (/O2 /Ob2 /EHsc). Because the derived destructor body performs virtual delete calls that may throw while the base subobject is live, the compiler emits an fs:0x0 SEH frame, saves `this` to [esp+0x8] for the unwind funclet, and sets EH state to 0. Each pointer is guarded by an explicit `if (ptr != 0)` so MSVC places both the virtual deleting destructor call (`push 1; call [vtable+0]`) and the null-out store inside the taken branch. After the body, EH state returns to -1 and the trivial inline base destructor is inlined, writing the base vftable and calling the +0x14 member destructor.
 * 
 * Edge Cases & Modding Notes: All three child slots are null-checked before deletion and cleared to null afterward, making teardown safe for partially initialized objects and preventing dangling pointers. Modders replacing or hooking objects stored at +0xB4..+0xBC must ensure vtable slot 0 implements the standard MSVC scalar deleting destructor (taking the deletion flags integer on the stack) and must not shift the +0x14 subobject offset.
 */

#include "je_common.h"

struct CManagedObj {
    virtual ~CManagedObj();
};

struct CUiSubObj {
    uint32_t m_data;
    ~CUiSubObj();
};

struct CBase {
    uint32_t m_pad0[4];
    CUiSubObj m_sub;
    uint8_t m_pad1[0x9C];

    virtual ~CBase() {}
};

class sub_00526c80 : public CBase {
public:
    CManagedObj* m_pObj0;
    CManagedObj* m_pObj1;
    CManagedObj* m_pObj2;

    virtual ~sub_00526c80();
};

sub_00526c80::~sub_00526c80() {
    if (m_pObj0 != 0) {
        delete m_pObj0;
        m_pObj0 = 0;
    }
    if (m_pObj1 != 0) {
        delete m_pObj1;
        m_pObj1 = 0;
    }
    if (m_pObj2 != 0) {
        delete m_pObj2;
        m_pObj2 = 0;
    }
}
