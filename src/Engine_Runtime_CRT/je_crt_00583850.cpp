// Function: je_crt_00583850
// Address:  0x00583850 (593 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:00:21.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583850
/*
 * Notes:
 * Purpose: Destructor for a large polymorphic UI screen/panel class (0x400c bytes total, inheriting from a 0xd8-byte BasePanel). At entry it sets up MSVC /EHsc SEH unwinding (initial state 0x1a = 26 constructed subobjects above the base class) and restores its own vtable pointer at +0x00.
 * 
 * Body teardown order:
 * 1. Owned virtual object at +0x4008 (`m_pOwned`): if non-null, invokes its virtual deleting destructor (vtable slot 0 with flag 1).
 * 2. Host controller cleanup via BasePanel field `+0x28` (`m_pHost`): calls virtual slot 0 (`GetController()`), checks controller field `+0x64` (`m_pSubManager`), and if non-null invokes `GetController()->m_pSubManager->Cleanup()` (`je_crt_0055cc10`). Because `GetController()` is re-evaluated inside the `if` body, mods overriding vtable slot 0 should keep it idempotent.
 * 3. Global registry deregistration via BasePanel flag `+0xd4` (`m_nRegistered`): if non-zero, checks `g_pApp->m_pRegistry->HasEntry(0x6a)` (`je_crt_0055d9f0`, registry pointer at global `+0xb4`) and, if present, calls `RemoveEntry(0x6a)` (`je_crt_005613a0`).
 * 
 * Member subobject layout & unwinding (reverse order, EH states 0x19 down to 0x00, then base at -1):
 * - `+0x3ff4` (0x14 B): 1x `WidgetE` (`je_crt_00457d60`, state 0x19).
 * - `+0x3fec` (0x08 B): 1x `InlineBuf` whose inlined destructor checks pointer `[this+0x3fec]` and passes non-null pointers to `__cdecl` deallocator `je_crt_006b2306` (state 0x18). Using C++ linkage for the deallocator preserves the MSVC `/EHsc` state transition byte write prior to the null-check jump.
 * - `+0x3444..+0x3df4`: 6x `WidgetC` (0x1f0 B each, `je_game_00513df0`, states 0x17..0x12).
 * - `+0x2f30` (0x514 B): 1x `WidgetD` (`je_ui_00525960`, state 0x11).
 * - `+0x1bd0..+0x2d40`: 10x `WidgetC` (0x1f0 B each, `je_game_00513df0`, states 0x10..0x07).
 * - `+0x0bec..+0x1684`: 3x `WidgetB` (0x54c B each, `je_crt_00523870`, states 0x06..0x04).
 * - `+0x00d8..+0x0924`: 4x `WidgetA` (0x2c4 B each, states 0x03..0x00), with 4 bytes of POD/padding at `+0x0be8` and 8 bytes at `+0x3fe4`.
 * - `+0x0000` (0xd8 B): `BasePanel::~BasePanel()` after setting EH state to -1.
 * 
 * ABI & Edge Cases: Standard `__thiscall` (`this` in `ecx`, 0 stack args, `esp` cleaned by `add esp, 0x10` + `ret`). Null guards protect `+0x4008`, `+0x64`, and `+0x3fec`, whereas `m_pHost` (`+0x28`), `GetController()`, and `g_pApp->m_pRegistry` (when `+0xd4 != 0`) are assumed non-null.
 */

#include "je_common.h"

void __cdecl FreeBuffer(void* ptr);

struct OwnedObject {
    virtual ~OwnedObject();
};

struct SubManager64 {
    void Cleanup();
};

struct ControllerObj {
    uint8_t pad[0x64];
    SubManager64* m_pSubManager;
};

struct HostObj {
    virtual ControllerObj* GetController();
};

struct RegistryObj {
    int HasEntry(int id);
    void RemoveEntry(int id);
};

struct GlobalApp {
    uint8_t pad[0xb4];
    RegistryObj* m_pRegistry;
};

extern GlobalApp* g_pApp;

struct WidgetA {
    uint8_t data[0x2c4];
    ~WidgetA();
};

struct WidgetB {
    uint8_t data[0x54c];
    ~WidgetB();
};

struct WidgetC {
    uint8_t data[0x1f0];
    ~WidgetC();
};

struct WidgetD {
    uint8_t data[0x514];
    ~WidgetD();
};

struct InlineBuf {
    void* m_pData;
    uint32_t m_nSize;
    ~InlineBuf() {
        if (m_pData != 0) {
            FreeBuffer(m_pData);
        }
    }
};

struct WidgetE {
    uint8_t data[0x14];
    ~WidgetE();
};

struct BasePanel {
    virtual ~BasePanel();
    uint8_t pad04[0x24];
    HostObj* m_pHost;
    uint8_t pad2c[0xa8];
    int m_nRegistered;
};

struct sub_00583850 : public BasePanel {
    WidgetA m_a0;
    WidgetA m_a1;
    WidgetA m_a2;
    WidgetA m_a3;
    uint32_t m_padBe8;
    WidgetB m_b0;
    WidgetB m_b1;
    WidgetB m_b2;
    WidgetC m_c0;
    WidgetC m_c1;
    WidgetC m_c2;
    WidgetC m_c3;
    WidgetC m_c4;
    WidgetC m_c5;
    WidgetC m_c6;
    WidgetC m_c7;
    WidgetC m_c8;
    WidgetC m_c9;
    WidgetD m_d0;
    WidgetC m_c10;
    WidgetC m_c11;
    WidgetC m_c12;
    WidgetC m_c13;
    WidgetC m_c14;
    WidgetC m_c15;
    uint32_t m_pad3fe4;
    uint32_t m_pad3fe8;
    InlineBuf m_buf;
    WidgetE m_e0;
    OwnedObject* m_pOwned;

    virtual ~sub_00583850();
};

sub_00583850::~sub_00583850() {
    if (m_pOwned != 0) {
        delete m_pOwned;
    }
    if (m_pHost->GetController()->m_pSubManager != 0) {
        m_pHost->GetController()->m_pSubManager->Cleanup();
    }
    if (m_nRegistered != 0 && g_pApp->m_pRegistry->HasEntry(0x6a)) {
        g_pApp->m_pRegistry->RemoveEntry(0x6a);
    }
}
