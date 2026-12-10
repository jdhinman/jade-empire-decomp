// Function: je_crt_004143b0
// Address:  0x004143b0 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:16:26.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004143b0
/*
 * Notes:
 * CHudController::SetHudState (VA 0x004143b0, 106 bytes, Engine_Runtime_CRT.cpp) resolves and applies a new HUD display state, mapping default state 0 dynamically based on whether an active target object is selected or which combat mode is active.
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CHudController` instance.
 * - `nState` (stack +0x04, EDX): Requested HUD state ID; `0` triggers automatic resolution.
 * - `bForce` (stack +0x08): Flag forwarded to `RefreshWidget` (0x4140e0) when the state changes.
 * - `m_pStateWidget` (+0xC4): Pointer to `CHudStateWidget` whose `m_nState` resides at +0x0C.
 * - `m_nCombatMode` (+0x108): Current combat/interaction mode integer (`0` -> state 9, `2` -> state 10).
 * - `g_pAppManager->m_oidSelected` (+0xEB88): Currently selected `CObjectId` compared against `g_oidInvalid` (0x75b394, `0xFFFFFFFF`).
 * 
 * Algorithm & Side Effects:
 * 1. If `nState == 0`, copies `g_pAppManager->m_oidSelected` via `CObjectId::operator=` (with self-assignment guard). If valid (`!= g_oidInvalid`), sets `nState = 1`; otherwise switches on `m_nCombatMode` (`0 -> 9`, `2 -> 10`).
 * 2. Compares `m_pStateWidget->m_nState` against resolved `nState`. If different, updates `m_pStateWidget->m_nState` and calls `RefreshWidget(bForce)`.
 * 
 * Modding & Codegen Notes:
 * Inlining `CObjectId::operator=` with `if (this != &rhs)` reproduces the exact address comparison against the reused parameter slot `[esp+0x4]`. Useful for HUD mods customizing combat-state transitions.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }

    bool operator!=(const CObjectId& rhs) const {
        return m_nId != rhs.m_nId;
    }
};

class CAppManager {
public:
    unsigned char m_pad00[0xEB88];
    CObjectId m_oidSelected;
};

struct CHudStateWidget {
    unsigned char m_pad00[0x0C];
    int m_nState;
};

extern CAppManager* g_pAppManager;
extern CObjectId g_oidInvalid;

class CHudController {
public:
    unsigned char m_pad00[0xC4];
    CHudStateWidget* m_pStateWidget;
    unsigned char m_padC8[0x40];
    int m_nCombatMode;

    void RefreshWidget(int bForce);
    void SetHudState(int nState, int bForce);
};

void CHudController::SetHudState(int nState, int bForce) {
    if (nState == 0) {
        CObjectId oid;
        oid = g_pAppManager->m_oidSelected;
        if (oid != g_oidInvalid) {
            nState = 1;
        } else {
            switch (m_nCombatMode) {
            case 0:
                nState = 9;
                break;
            case 2:
                nState = 10;
                break;
            }
        }
    }
    if (m_pStateWidget->m_nState != nState) {
        m_pStateWidget->m_nState = nState;
        RefreshWidget(bForce);
    }
}
