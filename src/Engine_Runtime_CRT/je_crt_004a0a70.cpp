// Function: je_crt_004a0a70
// Address:  0x004a0a70 (612 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:34:05.740Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a0a70
/*
 * Notes:
 * Role & Subsystem:
 * NWScript VM command handler (`CNWVirtualMachineCommands::ExecuteCommandAddCombatStyle`) in `Engine_Runtime_CRT.cpp`. Grants a combat style to a creature, queues a new-style HUD alert, and optionally assigns it to a quick-select slot.
 * 
 * Parameters & Key Offsets:
 * - `int nCommandId` (unused), `int nParameters` (3..5 script args).
 * - Pops from `g_pApp->m_pVirtualMachine` (`+0x9c`): `oidCreature`, `nStyleId`, `nLevel`, optional `nQuickSlot` (`nParameters > 3`, default 0), and optional `bNotify` (`nParameters > 4`, default 1, normalized to 0/1). Pop errors set return code `-100`.
 * - Resolves `oidCreature` via `g_pApp->m_pObjectArray` (`+0xa0`), calls `AddCombatStyle(nStyleId, nLevel)`, and queries `AsCreature()` (vtable `+0x28`).
 * - `CCreature` fields: `m_nQuickSlots[10]` (`+0x810`, `-1` = empty) and `m_newStyleQueue` (`+0x11e8`). Uses `g_pApp->m_pRules` (`+0xac`), `m_pGuiManager->m_pHudPanel` (`+0xb4 -> +0x6c`, vtable `+0x68`), and `g_bSuppressStyleNotify` (0x0076c590).
 * 
 * Algorithm & Codegen:
 * When `oidCreature != -1`, `pObj != NULL`, and `nStyleId >= 0`, adds the style and queues notification if `!g_bSuppressStyleNotify && bNotify && !IsHiddenStyle(nStyleId)`. If `nQuickSlot != 0`, picks a fallback slot (first empty in 0..3 if `nQuickSlot == 1`, else `nQuickSlot - 2`), scans 11 wrapped slots `(i + nStartSlot) % 10`, writes `nStyleId`, and refreshes the HUD. Inline `GetVirtualMachine()`/`GetObjectArray()` getters plus `bool bFound` align MSVC 7.1 `/G7` scratch registers and dead-param spill `[esp+0x34]` for an exact 182/182 match.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOutOid);
    int StackPopInteger(int* pOutInt);
};

struct CStyleList {
    void AddStyle(int nStyleId);
};

struct CCreature {
    unsigned char m_pad00[0x810];
    int m_nQuickSlots[10]; // +0x810..0x837
    unsigned char m_pad838[0x9b0];
    CStyleList m_newStyleQueue; // +0x11e8
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual CCreature* AsCreature() = 0; // +0x28

    void AddCombatStyle(int nStyleId, int nLevel);
};

struct CGameObjectArray {
    CGameObject* GetGameObject(unsigned int* pOid);
};

struct CRulesManager {
    int IsHiddenStyle(int nStyleId);
};

struct CGuiHudPanel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void RefreshQuickSlots(int bForce) = 0; // +0x68
};

struct CGuiManager {
    unsigned char m_pad00[0x6c];
    CGuiHudPanel* m_pHudPanel; // +0x6c
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CGameObjectArray* m_pObjectArray;   // +0xa0
    unsigned char m_padA4[0x08];
    CRulesManager* m_pRules;            // +0xac
    unsigned char m_padB0[0x04];
    CGuiManager* m_pGuiManager;         // +0xb4

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pApp;
extern int g_bSuppressStyleNotify;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandAddCombatStyle(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandAddCombatStyle(int nCommandId, int nParameters) {
    int nResult = 0;
    unsigned int oidCreature = 0xFFFFFFFF;
    if (!g_pApp->GetVirtualMachine()->StackPopObject(&oidCreature)) {
        nResult = -100;
    }

    int nStyleId = -1;
    if (!g_pApp->GetVirtualMachine()->StackPopInteger(&nStyleId)) {
        nResult = -100;
    }

    int nLevel = 1;
    if (!g_pApp->GetVirtualMachine()->StackPopInteger(&nLevel)) {
        nResult = -100;
    }

    int nQuickSlot = 0;
    if (nParameters > 3) {
        if (!g_pApp->GetVirtualMachine()->StackPopInteger(&nQuickSlot)) {
            nResult = -100;
        }
    }

    int bNotify = 1;
    if (nParameters > 4) {
        if (!g_pApp->GetVirtualMachine()->StackPopInteger(&bNotify)) {
            nResult = -100;
        }
        bNotify = (bNotify != 0);
    }

    if (oidCreature != 0xFFFFFFFF) {
        unsigned int oidCopy = oidCreature;
        CGameObject* pObj = g_pApp->GetObjectArray()->GetGameObject(&oidCopy);
        if (pObj != 0 && nStyleId >= 0) {
            pObj->AddCombatStyle(nStyleId, nLevel);
            if (pObj->AsCreature() != 0) {
                if (g_bSuppressStyleNotify == 0 && bNotify != 0) {
                    if (g_pApp->m_pRules->IsHiddenStyle(nStyleId) == 0) {
                        CCreature* pCreature = pObj->AsCreature();
                        pCreature->m_newStyleQueue.AddStyle(nStyleId);
                    }
                }

                if (nQuickSlot != 0) {
                    int nFallbackSlot = 0;
                    if (nQuickSlot == 1) {
                        if (pObj->AsCreature()->m_nQuickSlots[0] == -1) {
                            nFallbackSlot = 0;
                        } else if (pObj->AsCreature()->m_nQuickSlots[1] == -1) {
                            nFallbackSlot = 1;
                        } else if (pObj->AsCreature()->m_nQuickSlots[2] == -1) {
                            nFallbackSlot = 2;
                        } else if (pObj->AsCreature()->m_nQuickSlots[3] == -1) {
                            nFallbackSlot = 3;
                        }
                    } else {
                        nFallbackSlot = nQuickSlot - 2;
                    }

                    int nStartSlot = 0;
                    if (nQuickSlot != 1) {
                        nStartSlot = nQuickSlot - 2;
                    }
                    int nChosenSlot = nFallbackSlot;
                    bool bFound = false;
                    for (int i = 0; i <= 10; i++) {
                        int nSlot = (i + nStartSlot) % 10;
                        if (pObj->AsCreature()->m_nQuickSlots[nSlot] == -1) {
                            nChosenSlot = nSlot;
                            bFound = true;
                            break;
                        }
                    }
                    if (!bFound) {
                        nChosenSlot = nFallbackSlot;
                    }

                    pObj->AsCreature()->m_nQuickSlots[nChosenSlot] = nStyleId;

                    CGuiHudPanel* pHud = g_pApp->m_pGuiManager->m_pHudPanel;
                    if (pHud != 0) {
                        pHud->RefreshQuickSlots(1);
                    }
                }
            }
        }
    }

    return nResult;
}
