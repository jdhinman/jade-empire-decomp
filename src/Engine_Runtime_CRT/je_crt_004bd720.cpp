// Function: je_crt_004bd720
// Address:  0x004bd720 (438 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:02:52.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bd720
/*
 * Notes:
 * CGameCreature::ActivateCombatStyle(int nStyleId) (Engine_Runtime_CRT.cpp, VA 0x004bd720, 438 bytes, 140 instructions) activates a learned combat style for the active player creature, notifies the HUD and hostile area creatures, and updates the combat controller's tracked-target state. Calling convention: __thiscall with CGameCreature* this in ECX (saved to ESI), one 32-bit stack argument nStyleId ([esp+0x18] after prologue pushes, cleaned via ret 0x4), returning 1 on success or 0 on failure in EAX. Struct layouts and callees: CGameCreature holds m_oidSelf (CObjectID, 4B) at +0x08, m_aStyles (CExoArrayList<SStyleEntry*>: count +0x464, alloc +0x468, data +0x46c with bounds assert at exobase.h line 0x72b via je_res_006531f0), m_bHasTrackedTarget at +0x588, embedded CTargetTracker at +0x58c (GetTrackedObject -> je_game_0046f240), and CCombatController* m_pCombatController at +0x620 (m_bNeedsUpdate at +0xe0; NotifyStyleSwitch -> je_game_00436a60, RefreshState -> je_ui_00438a00, OnStyleSwitchFailed -> je_crt_0043dd90). Virtual dispatch: CGameCreature::IsActivePlayer() at vtable +0x28; CHudInterface::OnStyleChanged(int, int) at vtable +0x6c (retrieved via g_pAppManager->m_pGuiManager (+0xb4)->m_pHud (+0x6c)). Area enumeration uses g_pAppManager->m_pObjectArray (+0xa0)->GetCurrentArea() (je_game_004246d0), decodes the area index from m_oidArea (+0x08) via high/low bitmask/shift globals, and scans type-2 area objects via GetAreaObjectByIndex (je_game_004bc760), marking m_pCombatController->m_bNeedsUpdate = 1 whenever another creature satisfies IsHostileTo(). Edge cases: if the creature is not the active player or HUD is null, invokes OnStyleSwitchFailed(m_oidSelf) and returns 0; if nStyleId is missing from m_aStyles, the second m_aStyles[nIndex] access triggers the exobase.h:0x72b bounds assert. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Using CAppManager::GetGuiManager() (with direct ->m_pHud) and GetObjectArray() aligns the eax/ecx register phase across both the HUD null check and shr eax,cl without hoisting g_pAppManager early; inline CCombatController::SetNeedsUpdate(1) aligns the scratch register phase at +0x620; and routing GetTrackedObject() through inline CTargetTracker::GetCurrentTarget() emits `mov eax, esp; push eax` for the 4-byte non-POD CObjectID hidden sret pointer instead of `push esp`.
 */

#include "je_common.h"

struct CAssertHandler {
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssertHandler;
};

extern CDebugSystem* g_pDebugSystem;

extern uint32_t g_dwHighObjectMask;
extern uint32_t g_dwHighIndexMask;
extern uint32_t g_dwHighIndexShift;
extern uint32_t g_dwLowIndexMask;
extern uint32_t g_dwLowIndexShift;

struct CObjectID {
    uint32_t m_nId;

    CObjectID() {}
    CObjectID(const CObjectID& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
};

static inline uint32_t ExtractAreaIndex(uint32_t nId) {
    uint32_t nShift;
    if (nId & g_dwHighObjectMask) {
        nId &= g_dwHighIndexMask;
        nShift = g_dwHighIndexShift;
    } else {
        nId &= g_dwLowIndexMask;
        nShift = g_dwLowIndexShift;
    }
    return nId >> nShift;
}

struct SStyleEntry {
    int m_nStyleId;
};

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pAssertHandler->AssertFailed(
                0x72b, "c:\backup\bioware\jadepc\commoninclude\exobase.h", NULL);
        }
        return m_pElements[nIndex];
    }
};

struct CHudInterface {
    virtual void VirtualSlot00() = 0; virtual void VirtualSlot01() = 0; virtual void VirtualSlot02() = 0; virtual void VirtualSlot03() = 0;
    virtual void VirtualSlot04() = 0; virtual void VirtualSlot05() = 0; virtual void VirtualSlot06() = 0; virtual void VirtualSlot07() = 0;
    virtual void VirtualSlot08() = 0; virtual void VirtualSlot09() = 0; virtual void VirtualSlot10() = 0; virtual void VirtualSlot11() = 0;
    virtual void VirtualSlot12() = 0; virtual void VirtualSlot13() = 0; virtual void VirtualSlot14() = 0; virtual void VirtualSlot15() = 0;
    virtual void VirtualSlot16() = 0; virtual void VirtualSlot17() = 0; virtual void VirtualSlot18() = 0; virtual void VirtualSlot19() = 0;
    virtual void VirtualSlot20() = 0; virtual void VirtualSlot21() = 0; virtual void VirtualSlot22() = 0; virtual void VirtualSlot23() = 0;
    virtual void VirtualSlot24() = 0; virtual void VirtualSlot25() = 0; virtual void VirtualSlot26() = 0;
    virtual void OnStyleChanged(int nStyleId, int bActive) = 0;
};

struct CGuiManager {
    unsigned char m_pad00[0x6c];
    CHudInterface* m_pHud;
};

struct CGameArea {
    unsigned char m_pad00[0x8];
    uint32_t m_oidArea;
};

class CGameCreature;

struct CGameObjectArray {
    CGameArea* GetCurrentArea();
    CGameCreature* GetAreaObjectByIndex(uint32_t nAreaIndex, int nType, int nSlot);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

struct CTargetTracker {
    CObjectID GetTrackedObject();
    CObjectID GetCurrentTarget() { return GetTrackedObject(); }
};

struct CCombatController {
    unsigned char m_pad00[0xe0];
    int m_bNeedsUpdate;

    inline void SetNeedsUpdate(int bValue) { m_bNeedsUpdate = bValue; }
    void NotifyStyleSwitch(CObjectID oidSelf, CObjectID oidTarget, int bFlag);
    void RefreshState();
    void OnStyleSwitchFailed(CObjectID oidSelf);
};

class CGameCreature {
public:
    virtual void VirtualSlot00() = 0; virtual void VirtualSlot01() = 0; virtual void VirtualSlot02() = 0; virtual void VirtualSlot03() = 0;
    virtual void VirtualSlot04() = 0; virtual void VirtualSlot05() = 0; virtual void VirtualSlot06() = 0; virtual void VirtualSlot07() = 0;
    virtual void VirtualSlot08() = 0; virtual void VirtualSlot09() = 0;
    virtual int IsActivePlayer() = 0;

    unsigned char m_pad04[0x4];
    CObjectID m_oidSelf;
    unsigned char m_pad0C[0x458];
    CExoArrayList<SStyleEntry*> m_aStyles;
    unsigned char m_pad470[0x118];
    int m_bHasTrackedTarget;
    CTargetTracker m_cTargetTracker;
    unsigned char m_pad590[0x90];
    CCombatController* m_pCombatController;

    int IsHostileTo(CGameCreature* pOther);
    int ActivateCombatStyle(int nStyleId);
};

int CGameCreature::ActivateCombatStyle(int nStyleId) {
    int nIndex = 0;
    if (m_aStyles.m_nCount > 0) {
        for (; nIndex < m_aStyles.m_nCount; nIndex++) {
            if (m_aStyles[nIndex]->m_nStyleId == nStyleId) {
                break;
            }
        }
    }

    if (IsActivePlayer() && g_pAppManager->GetGuiManager()->m_pHud != NULL) {
        CGameObjectArray* pArray = g_pAppManager->GetObjectArray();
        uint32_t nAreaIndex = ExtractAreaIndex(pArray->GetCurrentArea()->m_oidArea);
        int nSlot = 0;
        g_pAppManager->GetGuiManager()->m_pHud->OnStyleChanged(m_aStyles[nIndex]->m_nStyleId, 1);
        CGameCreature* pOther = pArray->GetAreaObjectByIndex(nAreaIndex, 2, 0);
        while (pOther != NULL) {
            if (pOther != this && IsHostileTo(pOther)) {
                m_pCombatController->SetNeedsUpdate(1);
            }
            nSlot++;
            pOther = pArray->GetAreaObjectByIndex(nAreaIndex, 2, nSlot);
        }

        if (m_bHasTrackedTarget != 0) {
            m_pCombatController->NotifyStyleSwitch(m_oidSelf, m_cTargetTracker.GetCurrentTarget(), 1);
            m_pCombatController->RefreshState();
        }
        return 1;
    }

    m_pCombatController->OnStyleSwitchFailed(m_oidSelf);
    return 0;
}
