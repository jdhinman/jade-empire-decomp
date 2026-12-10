// Function: je_crt_004becb0
// Address:  0x004becb0 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:19:24.463Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004becb0
/*
 * Notes:
 * Subsystem: Combat Controller State Reset (`CCombatController::FinishAttackSlot`, Engine_Runtime_CRT.cpp).
 * Role: Ends an active combat interaction state (`m_nCombatState > 0 || m_nCombatState == -10`) by resetting `m_nCombatState` to `0`, dismissing GUI screen `0x59` (`89`) if the GUI manager is active, setting bit 7 (`0x80`) on the slot entry at `m_aSlots[nSlot]`, and clearing `m_nActiveTimer`.
 * 
 * Parameters & Key Struct Offsets (`CCombatController*` in `ecx`, `ret 0x4`):
 * - `+0x464..+0x46c`: `CCombatSlotArray m_aSlots` (`+0x464` = `m_nNum`, `+0x46c` = `m_pElements`, bounds-checked via `exobase.h` line `0x72b`).
 * - `+0x62c`: `int m_nActiveTimer` (cleared to `0`).
 * - `+0x630`: `int m_nCombatState` (guarded on `> 0` or `== -10`, then cleared to `0`).
 * - `nSlot` (`int`, `[esp+0x4]`): index into `m_aSlots` whose entry receives `m_nFlags |= 0x80` (`+0x03`).
 * - Global `g_pGameEngine` (`0x76c924`): `+0xb4` = `CGuiManager*` (`CloseScreen(0x59)` at `0x5613a0`).
 * 
 * Algorithm & Modding Hooks:
 * Guards execution on `m_nCombatState > 0 || m_nCombatState == -10`. Resets `m_nCombatState = 0`, dismisses screen `0x59` when `g_pGameEngine->m_pGuiManager != 0`, marks `m_aSlots[nSlot]->m_nFlags |= 0x80` with standard `CExoArrayList::operator[]` bounds assertion (`0x6531f0`), and zeroes `m_nActiveTimer`.
 */

struct CAssertHandler {
    void AssertFail(int nLine, const char* sFile, int nFlag);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;

class CGuiManager {
public:
    void CloseScreen(int nScreenId);
};

class CGameEngine {
public:
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;       // +0xb4
};

extern CGameEngine* g_pGameEngine;

struct CCombatSlotEntry {
    unsigned char m_pad00[0x3];
    unsigned char m_nFlags;           // +0x03
};

class CCombatSlotArray {
public:
    int m_nNum;                       // +0x00
    int m_nAlloc;                     // +0x04
    CCombatSlotEntry** m_pElements;   // +0x08

    __forceinline CCombatSlotEntry*& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pApp->m_pAssert->AssertFail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CCombatController {
public:
    unsigned char m_pad00[0x464];
    CCombatSlotArray m_aSlots;        // +0x464..+0x46c
    unsigned char m_pad470[0x1bc];
    int m_nActiveTimer;               // +0x62c
    int m_nCombatState;               // +0x630

    void FinishAttackSlot(int nSlot);
};

void CCombatController::FinishAttackSlot(int nSlot) {
    if (m_nCombatState > 0 || m_nCombatState == -10) {
        m_nCombatState = 0;
        if (g_pGameEngine->m_pGuiManager != 0) {
            g_pGameEngine->m_pGuiManager->CloseScreen(0x59);
        }
        m_aSlots[nSlot]->m_nFlags |= 0x80;
        m_nActiveTimer = 0;
    }
}
