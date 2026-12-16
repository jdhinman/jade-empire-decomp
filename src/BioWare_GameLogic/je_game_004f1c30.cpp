// Function: je_game_004f1c30
// Address:  0x004f1c30 (1105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:26:08.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f1c30
/*
 * Notes:
 * BioWare_GameLogic.cpp — CPlayerCreature::SetCurrentlySelectedHenchman(uint8_t nHenchman, uint8_t nMode, uint32_t oidLocation, CObjectId oidTrigger, int32_t bDeactivatePrev) (VA 0x004f1c30, 1105 bytes, 327 instructions). Manages switching, activating, or clearing the player's currently active companion (henchman) and combat mode, syncing HUD panel 0x21 (CPanelCurrentSelectedHenchman) and spawning/despawning the companion entity.
 * 
 * Calling convention & ABI: __thiscall with `this` (CPlayerCreature*) in ECX (saved in ESI), 5 stack arguments cleaned via `ret 0x14`, 0x3c-byte local frame with C++ EH frame (`fs:0x0`) guarding stack-allocated CExoLocString and CExoString temporaries.
 * 
 * Struct layouts & callees: CPlayerCreature stores `m_oidSelf` at +0x08, `m_vPosition` at +0x44, `m_vOrientation` at +0x50, a 13-entry CHenchmanSlot array (stride 0x8c = 140 bytes, computed via `idx*7*5*4`) starting at +0xa28 (within each slot: `m_bModeAvailable[4]` at +0x0c, `m_nModeStates[19]` at +0x10, `m_nLockStrRef` at +0x5c, `m_nCurrentMode` at +0x60), `m_nSelectedHenchman` at +0x1144, and `m_bHenchmanLocked` at +0x1170. Virtual slot +0xc4 is `GetGender() -> uint8_t`. Callees include `GetHenchmanObject` (0x004e8220), `CCreature::DisplayFloatingText` (0x0044d030), `DeactivateHenchman` (0x004f1140), `ActivateHenchman` (0x004eef00), `CGuiManager::GetPanel`/`CreatePanel` (0x0055d9f0/0x005653b0), `CPanelCurrentSelectedHenchman::SetCurrentSelectedHenchman` (0x00549760), `CGameObjectArray::GetGameObject` (0x00461950), `CGameObject_AIState::ClearActions` (0x004daa30), and `CCreature::SetOrientation` (0x004b6730).
 * 
 * Behavior & invariants: (1) If `m_bHenchmanLocked != 0`, displays the slot's lock floating text (`m_nLockStrRef`) via `DisplayFloatingText` on the active henchman and returns without switching. (2) If `nHenchman < 13`, verifies mode state and availability flags, updates `m_nCurrentMode`/`m_nSelectedHenchman`, exits early if unchanged, optionally deactivates the previous henchman, ensures HUD panel 0x21 exists and updates it, then spawns the new henchman at `oidLocation`'s transform (if valid and in a valid area) or the player's own transform. (3) If `nHenchman >= 13` (e.g. 0xff clear), optionally deactivates the active henchman, repositions it to `oidLocation` after clearing AI actions, updates panel 0x21, and sets `m_nSelectedHenchman = 0xff`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: Declaring vtable slot +0xc4 `GetGender()` with its true `uint8_t` return type and matching `uint8_t nGender` parameter on `DisplayFloatingText` (rather than `uint32_t`) resolves the exact VC7.1 `c2` list-scheduler ordering after `call dword ptr [edx+0xc4]`, hoisting `mov ecx, ebp` immediately before the four remaining argument pushes (`push eax / push edi / lea eax,[esp+0x3c] / push eax`) for a 327/327 (100%) instruction match. `CObjectId` also requires a non-trivial copy constructor/assignment operator so `ActivateHenchman`'s by-value `CObjectId` argument emits the self-assignment guard.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId(const CObjectId& other) {
        *this = other;
    }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

struct CExoStringLocal {
    uint32_t m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;
    CExoStringLocal();
    CExoStringLocal(const char* szText);
    ~CExoStringLocal();
    void Assign(const char* szText);
};

struct CExoLocString : CExoStringLocal {
    int32_t m_nStrRef;
    int32_t m_nFlags;
    CExoLocString() : CExoStringLocal(), m_nStrRef(-1), m_nFlags(1) {}
};

struct CGameObject_AIState {
    void ClearActions();
};

struct CCreature {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void SetPosition(const Vector3& vPos, int32_t bUpdateArea);
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual CGameObject_AIState* GetAIState();

    void DisplayFloatingText(const CExoLocString& sText, uint32_t nObjectId, uint8_t nGender, const CExoStringLocal& sSound, int32_t nParam5, const CObjectId& oidTrigger, int32_t bParam7, int32_t bParam8, int32_t bParam9, int32_t bParam10, int32_t bParam11);
    void SetOrientation(const Vector3& vOri);
};

struct CWorldObject {
    uint8_t m_pad04[0x60];
    Vector3 m_vPosition;
    Vector3 m_vOrientation;

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual CWorldObject* AsWorldObject();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual int32_t IsInValidArea();
};

struct CGameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual CWorldObject* AsWorldObject();
};

struct CGameObjectArray {
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

struct CPanelCurrentSelectedHenchman {
    void SetCurrentSelectedHenchman(uint8_t nHenchman, uint8_t nMode);
};

struct CGuiManager {
    CPanelCurrentSelectedHenchman* GetPanel(int32_t nPanelId);
    int32_t CreatePanel(int32_t nPanelId, int32_t bModal);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

struct CHenchmanSlot {
    uint8_t m_pad00[0x0c];
    uint8_t m_bModeAvailable[4];
    uint32_t m_nModeStates[19];
    int32_t m_nLockStrRef;
    uint8_t m_nCurrentMode;
    uint8_t m_pad61[0x2b];
};

extern CAppManager* g_pAppManager;
extern uint32_t g_oidInvalid;
extern const char g_szEmptyText[];
extern const char g_szEmptySound[];

struct CPlayerCreature {
    uint32_t m_nField04;
    uint32_t m_oidSelf;
    uint8_t m_pad0C[0x38];
    Vector3 m_vPosition;
    Vector3 m_vOrientation;
    uint8_t m_pad5C[0x9cc];
    CHenchmanSlot m_aHenchmen[13];
    uint8_t m_nSelectedHenchman;
    uint8_t m_pad1145[0x2b];
    int32_t m_bHenchmanLocked;

    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual uint8_t GetGender();

    uint32_t GetObjectId() const { return m_oidSelf; }
    CCreature* GetHenchmanObject(int32_t nHenchman);
    void DeactivateHenchman(int32_t nHenchman);
    void ActivateHenchman(int32_t nHenchman, int32_t nMode, const Vector3& vPos, const Vector3& vOri, int32_t bParam5, CObjectId oidTrigger, int32_t bParam7, int32_t bParam8);

    void SetCurrentlySelectedHenchman(uint8_t nHenchman, uint8_t nMode, uint32_t oidLocation, CObjectId oidTrigger, int32_t bDeactivatePrev);
};

void CPlayerCreature::SetCurrentlySelectedHenchman(uint8_t nHenchman, uint8_t nMode, uint32_t oidLocation, CObjectId oidTrigger, int32_t bDeactivatePrev) {
    if (m_bHenchmanLocked != 0) {
        CCreature* pActiveHenchman = GetHenchmanObject(m_nSelectedHenchman);
        if (pActiveHenchman != 0) {
            CExoLocString sLocText;
            sLocText.m_nStrRef = m_aHenchmen[m_nSelectedHenchman].m_nLockStrRef;
            sLocText.Assign(g_szEmptyText);
            sLocText.m_nFlags = 0;
            CExoStringLocal sSound(g_szEmptySound);
            uint32_t oidSelf = m_oidSelf;
            pActiveHenchman->DisplayFloatingText(sLocText, oidSelf, GetGender(), sSound, 0, oidTrigger, 1, 1, 1, 1, 0);
        }
        return;
    }

    if (nHenchman < 13) {
        if (m_aHenchmen[nHenchman].m_nModeStates[nMode] == 0) {
            return;
        }
        if (m_aHenchmen[nHenchman].m_bModeAvailable[nMode] == 0) {
            return;
        }
        int32_t nPrevHenchman = m_nSelectedHenchman;
        CCreature* pPrevHenchman = GetHenchmanObject(nPrevHenchman);
        int32_t nPrevMode = (pPrevHenchman != 0) ? m_aHenchmen[m_nSelectedHenchman].m_nCurrentMode : 0;
        m_aHenchmen[nHenchman].m_nCurrentMode = nMode;
        m_nSelectedHenchman = nHenchman;
        if (nPrevHenchman == nHenchman && nPrevMode == nMode) {
            return;
        }
        if (bDeactivatePrev != 0 && pPrevHenchman != 0) {
            DeactivateHenchman(nPrevHenchman);
        }
        if (g_pAppManager->GetGuiManager()->GetPanel(0x21) == 0) {
            g_pAppManager->GetGuiManager()->CreatePanel(0x21, 0);
        }
        CPanelCurrentSelectedHenchman* pPanel = g_pAppManager->GetGuiManager()->GetPanel(0x21);
        pPanel->SetCurrentSelectedHenchman(m_nSelectedHenchman, nMode);

        CWorldObject* pTarget = 0;
        if (oidLocation != g_oidInvalid && (pTarget = g_pAppManager->GetObjectArray()->GetGameObject(oidLocation)->AsWorldObject()) != 0 && pTarget->IsInValidArea() != 0) {
            CWorldObject* pSpawnRef = g_pAppManager->GetObjectArray()->GetGameObject(oidLocation)->AsWorldObject();
            Vector3 vPos = pSpawnRef->m_vPosition;
            Vector3 vOri = pSpawnRef->m_vOrientation;
            ActivateHenchman(m_nSelectedHenchman, nMode, vPos, vOri, 0, oidTrigger, 1, 1);
        } else {
            Vector3 vPos = m_vPosition;
            Vector3 vOri = m_vOrientation;
            ActivateHenchman(m_nSelectedHenchman, nMode, vPos, vOri, 0, oidTrigger, 1, 1);
        }
        return;
    }

    CCreature* pCurHenchman = GetHenchmanObject(m_nSelectedHenchman);
    if (bDeactivatePrev != 0 && pCurHenchman != 0) {
        DeactivateHenchman(m_nSelectedHenchman);
    }
    if (oidLocation != g_oidInvalid) {
        CWorldObject* pTarget = g_pAppManager->GetObjectArray()->GetGameObject(oidLocation)->AsWorldObject();
        if (pTarget != 0 && pCurHenchman != 0) {
            pCurHenchman->GetAIState()->ClearActions();
            pCurHenchman->SetPosition(pTarget->m_vPosition, 0);
            pCurHenchman->SetOrientation(pTarget->m_vOrientation);
        }
    }
    if (g_pAppManager->GetGuiManager()->GetPanel(0x21) == 0) {
        g_pAppManager->GetGuiManager()->CreatePanel(0x21, 0);
    }
    g_pAppManager->GetGuiManager()->GetPanel(0x21)->SetCurrentSelectedHenchman(nHenchman, nMode);
    m_nSelectedHenchman = 0xff;
}
