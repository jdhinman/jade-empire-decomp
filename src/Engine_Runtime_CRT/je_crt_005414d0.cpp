// Function: je_crt_005414d0
// Address:  0x005414d0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:32:25.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005414d0
/*
 * Notes:
 * Role / Subsystem:
 * `CGuiHudQuickBar::GetQuickSlot` resolves a HUD quick-slot widget (`CGuiQuickSlot`, 0x1F0 bytes each) by integer slot index for the PC keyboard/mouse hotbar or the 4-way gamepad HUD layout. It is called by HUD style/slot refresh routines such as 0x00541BA0.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CGuiHudQuickBar`.
 * - `nSlotIndex` (`[esp+0x4]`): zero-based quick-slot index.
 * - Global `g_bUseGamepadHud` (`0x0076CBE8`): 32-bit UI mode flag selecting between the dynamic PC array (`0`) and fixed 4-slot gamepad widgets (non-zero).
 * - Global `g_pExoBase` (`0x0076C588`): engine base singleton whose `+0x8` pointer (`m_pDebug`) exposes `CExoDebug::Assert` (`0x006531F0`).
 * - `this + 0x4B4`: `CExoArrayList<CGuiQuickSlot> m_aQuickSlots` (`+0x4B4`: `m_nNumElements`, `+0x4B8`: `m_nArraySize`, `+0x4BC`: `m_pElements`).
 * - `this + 0xE7C`, `+0x106C`, `+0x125C`, `+0x144C`: four inline 0x1F0-byte `CGuiQuickSlot` members (`m_slot0..m_slot3`) for gamepad mode.
 * 
 * Algorithm & Edge Cases:
 * When `g_bUseGamepadHud == 0`, indexes `m_aQuickSlots[nSlotIndex]` with the standard `CExoArrayList::operator[]` bounds check (`nIndex < 0 || nIndex >= m_nNumElements`), triggering `CExoDebug::Assert(0x72B, "../commoninclude\\exobase.h", 0)` on out-of-range access before computing `m_pElements + nSlotIndex * 0x1F0`. When `g_bUseGamepadHud != 0`, initializes `pSlot = 0` and dispatches `nSlotIndex` through a 4-entry dense jump table at `0x00541558` returning `&m_slot0` through `&m_slot3`, or `NULL` for any index outside `0..3`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /G7` tests `g_bUseGamepadHud` directly in memory (`cmp DWORD PTR ds:<addr>, 0`), strength-reduces the 0x1F0 element stride (`496 = 31 * 16`) to `shl eax, 5; sub eax, edi; shl eax, 4`, and because `pSlot` is zero-initialized before the `switch` with `break;` arms, hoists `xor eax, eax` ahead of `cmp ecx, 3; ja` while tail-duplicating `pop esi; ret 4` across cases 0..2.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern uint32_t g_bUseGamepadHud;

struct CGuiQuickSlot {
    uint8_t m_pad00[0x1F0];
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiHudQuickBar {
    uint8_t m_pad00[0x4B4];
    CExoArrayList<CGuiQuickSlot> m_aQuickSlots;
    uint8_t m_pad4C0[0x9BC];
    CGuiQuickSlot m_slot0;
    CGuiQuickSlot m_slot1;
    CGuiQuickSlot m_slot2;
    CGuiQuickSlot m_slot3;

    CGuiQuickSlot* GetQuickSlot(int32_t nSlotIndex);
};

CGuiQuickSlot* CGuiHudQuickBar::GetQuickSlot(int32_t nSlotIndex) {
    if (!g_bUseGamepadHud) {
        return &m_aQuickSlots[nSlotIndex];
    }

    CGuiQuickSlot* pSlot = 0;
    switch (nSlotIndex) {
    case 0:
        pSlot = &m_slot0;
        break;
    case 1:
        pSlot = &m_slot1;
        break;
    case 2:
        pSlot = &m_slot2;
        break;
    case 3:
        pSlot = &m_slot3;
        break;
    }
    return pSlot;
}
