// Function: je_crt_004cf250
// Address:  0x004cf250 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:42:37.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cf250
/*
 * Notes:
 * OnCastAnimationEvent is a `__cdecl` animation event callback that listens for `"Cast"` events on a `CCreatureObject`, resolves the active combat style, move, and cast effect ID, and triggers `ExecuteCastEffect` with the creature's current target and cast power.
 * 
 * Parameters and Data Structures:
 * - `nEventParam` (stack arg 1): unused event context parameter.
 * - `szEventName` (stack arg 2, `[esp+0x14]` after saving `ebx/ebp/esi`): null-terminated animation event name compared against `"Cast"`.
 * - `pCreature` (stack arg 3, `[esp+0x1C]` after also saving `edi`): `CCreatureObject*` with:
 *   - vtable `+0x11C` (slot 71): `GetActiveStyle()`
 *   - vtable `+0x13C` (slot 79): `GetStats()` returning `CActorStats*` (`m_nCastPower` at `+0xB4`)
 *   - `+0x358`: `CCombatController* m_pCombatController`
 *   - `+0x58C`: embedded `CTargetTracker m_TargetTracker`
 * - `g_pClientApp`: global singleton holding `CStyleRules* m_pStyleRules` at `+0xAC`.
 * 
 * Algorithm and Side Effects:
 * 1. Compares `strcmp(szEventName, "Cast") == 0` (inlined via `repz cmpsb` over 5 bytes) and checks `pCreature != 0`.
 * 2. Emits diagnostic overlay message `"Cast Event Fired"` (`channel=6, priority=5, duration=1.0f`).
 * 3. Queries `nStyleID = pCreature->GetActiveStyle()` and `nMoveID = pCreature->m_pCombatController->GetCurrentMove()`. If `nMoveID == -1`, returns.
 * 4. Resolves `nEffectID = g_pClientApp->m_pStyleRules->GetCastEffect(nMoveID, nStyleID)`. If `nEffectID > 0`, reads `nPower = pCreature->GetStats()->m_nCastPower` and invokes `pCreature->ExecuteCastEffect(nEffectID, pCreature->m_TargetTracker.GetCurrentTarget(), nStyleID, nMoveID, nPower)`.
 * 
 * Compiler Notes:
 * Routing `GetTarget()` through inline `GetCurrentTarget()` returning non-POD `CObjectID` by value prevents shrink-wrapping of `ebx`/`ebp` and makes MSVC 7.1 `/O2` emit `mov eax, esp; push eax` for the hidden sret destination instead of `push esp`.
 */

#include "je_common.h"
#include <string.h>

extern void PrintOverlayMessage(const char* szText, int nChannel, int nPriority, float fDuration);

struct CObjectID {
    uint32_t m_nID;
    CObjectID() : m_nID(0xFFFFFFFF) {}
    CObjectID(const CObjectID& rhs) : m_nID(rhs.m_nID) {}
};

struct CTargetTracker {
    CObjectID GetTarget();
    CObjectID GetCurrentTarget() { return GetTarget(); }
};

struct CCombatController {
    int GetCurrentMove();
};

struct CStyleRules {
    int GetCastEffect(int nMoveID, int nStyleID);
};

struct CClientApp {
    uint8_t m_pad00[0xAC];
    CStyleRules* m_pStyleRules;
};

extern CClientApp* g_pClientApp;

struct CActorStats {
    uint8_t m_pad00[0xB4];
    int m_nCastPower;
};

struct CCreatureObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70();
    virtual int GetActiveStyle(); // +0x11C (slot 71)
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78();
    virtual CActorStats* GetStats(); // +0x13C (slot 79)

    uint8_t m_pad04[0x354];
    CCombatController* m_pCombatController; // +0x358
    uint8_t m_pad35C[0x230];
    CTargetTracker m_TargetTracker;         // +0x58C

    void ExecuteCastEffect(int nEffectID, CObjectID targetID, int nStyleID, int nMoveID, int nPower);
};

void OnCastAnimationEvent(int nEventParam, const char* szEventName, CCreatureObject* pCreature) {
    if (strcmp(szEventName, "Cast") == 0 && pCreature != 0) {
        PrintOverlayMessage("Cast Event Fired", 6, 5, 1.0f);
        int nStyleID = pCreature->GetActiveStyle();
        int nMoveID = pCreature->m_pCombatController->GetCurrentMove();
        if (nMoveID != -1) {
            int nEffectID = g_pClientApp->m_pStyleRules->GetCastEffect(nMoveID, nStyleID);
            if (nEffectID > 0) {
                int nPower = pCreature->GetStats()->m_nCastPower;
                pCreature->ExecuteCastEffect(
                    nEffectID,
                    pCreature->m_TargetTracker.GetCurrentTarget(),
                    nStyleID,
                    nMoveID,
                    nPower);
            }
        }
    }
}
