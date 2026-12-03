// Function: je_ui_00437680
// Address:  0x00437680 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:45.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437680
/*
 * Notes:
 * Purpose: CMenuWidget::sub_00437680 (je_ui_00437680, UI_GUI_Menus.cpp) validates whether a menu widget passes a five-stage active/state check and returns 1 on success or 0 on failure.
 * 
 * Struct & Global Offsets:
 * - CMenuWidget (this in ECX): +0x0c CMenuOwner* m_pOwner (owner controller with vtable and sub-object), +0x30 float m_fTimer (must be strictly > 0.0f), +0xc4 int m_nState (must be non-zero).
 * - CMenuOwner: vtable slot 71 (+0x11c) virtual int GetValue(), +0x358 CMenuSubObj* m_pSubObj (provides __thiscall je_crt_00440a50 returning a 32-bit ID, with -1 / 0xFFFFFFFF meaning invalid).
 * - CGameApp (via global pointer g_pGameApp): +0xac CGameManager* m_pManager (provides __thiscall je_game_00423cc0(int id, int val)).
 * 
 * ABI & MSVC 2003 Codegen Rationale:
 * - Declaring `int result = 0;` at function entry causes cl.exe 13.10 (/O2) to allocate EBX as a constant zero register (`xor ebx, ebx`), compare `[esi+0xc4]` against EBX, shrink-wrap `push edi` to after the outer guard, and emit distinct epilogues (`mov eax, 1` on success; `mov eax, ebx` with and without `pop edi` on failure).
 * - Using `m_fTimer > 0.0f` generates `fcomp DWORD PTR` + `fnstsw ax` + `test ah, 0x41; jne` (rejecting <= 0.0f and NaN), whereas `<= 0.0f` would emit `jnp`.
 * - Binding `CGameManager* pMgr = g_pGameApp->m_pManager;` before the call keeps `val` live in EAX so `g_pGameApp` loads via ECX before pushing arguments.
 * - Storing `float f = je_ui_00437650();` in a local before calling `__stdcall je_ui_00437620(f)` reserves the 4-byte stack slot via prologue `push ecx` and emits `fstp [esp+0xc]; mov edx, [esp+0xc]; push edx` with callee stack cleanup.
 * 
 * Edge Cases:
 * - Returns 0 immediately without dereferencing `m_pOwner` when `m_nState == 0` or `m_fTimer <= 0.0f` (including NaN).
 * - Both `je_crt_00440a50()` and `m_pOwner->GetValue()` execute before checking `id != -1`, preserving side effects even when `id == -1`.
 * - `je_ui_00437650()` and `je_ui_00437620(f)` are skipped if `id == -1` or `je_game_00423cc0(id, val)` returns 0.
 */

#include "je_common.h"

struct CMenuSubObj {
    int je_crt_00440a50();
};

struct CMenuOwner {
    virtual void vpad_00() = 0;
    virtual void vpad_01() = 0;
    virtual void vpad_02() = 0;
    virtual void vpad_03() = 0;
    virtual void vpad_04() = 0;
    virtual void vpad_05() = 0;
    virtual void vpad_06() = 0;
    virtual void vpad_07() = 0;
    virtual void vpad_08() = 0;
    virtual void vpad_09() = 0;
    virtual void vpad_10() = 0;
    virtual void vpad_11() = 0;
    virtual void vpad_12() = 0;
    virtual void vpad_13() = 0;
    virtual void vpad_14() = 0;
    virtual void vpad_15() = 0;
    virtual void vpad_16() = 0;
    virtual void vpad_17() = 0;
    virtual void vpad_18() = 0;
    virtual void vpad_19() = 0;
    virtual void vpad_20() = 0;
    virtual void vpad_21() = 0;
    virtual void vpad_22() = 0;
    virtual void vpad_23() = 0;
    virtual void vpad_24() = 0;
    virtual void vpad_25() = 0;
    virtual void vpad_26() = 0;
    virtual void vpad_27() = 0;
    virtual void vpad_28() = 0;
    virtual void vpad_29() = 0;
    virtual void vpad_30() = 0;
    virtual void vpad_31() = 0;
    virtual void vpad_32() = 0;
    virtual void vpad_33() = 0;
    virtual void vpad_34() = 0;
    virtual void vpad_35() = 0;
    virtual void vpad_36() = 0;
    virtual void vpad_37() = 0;
    virtual void vpad_38() = 0;
    virtual void vpad_39() = 0;
    virtual void vpad_40() = 0;
    virtual void vpad_41() = 0;
    virtual void vpad_42() = 0;
    virtual void vpad_43() = 0;
    virtual void vpad_44() = 0;
    virtual void vpad_45() = 0;
    virtual void vpad_46() = 0;
    virtual void vpad_47() = 0;
    virtual void vpad_48() = 0;
    virtual void vpad_49() = 0;
    virtual void vpad_50() = 0;
    virtual void vpad_51() = 0;
    virtual void vpad_52() = 0;
    virtual void vpad_53() = 0;
    virtual void vpad_54() = 0;
    virtual void vpad_55() = 0;
    virtual void vpad_56() = 0;
    virtual void vpad_57() = 0;
    virtual void vpad_58() = 0;
    virtual void vpad_59() = 0;
    virtual void vpad_60() = 0;
    virtual void vpad_61() = 0;
    virtual void vpad_62() = 0;
    virtual void vpad_63() = 0;
    virtual void vpad_64() = 0;
    virtual void vpad_65() = 0;
    virtual void vpad_66() = 0;
    virtual void vpad_67() = 0;
    virtual void vpad_68() = 0;
    virtual void vpad_69() = 0;
    virtual void vpad_70() = 0;
    virtual int GetValue() = 0;

    uint8_t m_pad04[0x354];
    CMenuSubObj* m_pSubObj;
};

struct CGameManager {
    int je_game_00423cc0(int id, int val);
};

struct CGameApp {
    uint8_t m_pad00[0xac];
    CGameManager* m_pManager;
};

extern CGameApp* g_pGameApp;
extern int __stdcall je_ui_00437620(float val);

struct CMenuWidget {
    uint8_t m_pad00[0xc];
    CMenuOwner* m_pOwner;
    uint8_t m_pad10[0x20];
    float m_fTimer;
    uint8_t m_pad34[0x90];
    int m_nState;

    float je_ui_00437650();
    int sub_00437680();
};

int CMenuWidget::sub_00437680() {
    int result = 0;
    if (m_nState && m_fTimer > 0.0f) {
        int id = m_pOwner->m_pSubObj->je_crt_00440a50();
        int val = m_pOwner->GetValue();
        if (id != -1) {
            CGameManager* pMgr = g_pGameApp->m_pManager;
            if (pMgr->je_game_00423cc0(id, val)) {
                float f = je_ui_00437650();
                if (je_ui_00437620(f)) {
                    result = 1;
                }
            }
        }
    }
    return result;
}
