// Function: je_game_0044d130
// Address:  0x0044d130 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:24:20.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044d130
/*
 * Notes:
 * Member function CTriggerGroup::RemoveMember(unsigned int nObjectId) in the gameplay AI/encounter trigger-group subsystem (0x0044d130, 205 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Detaches a creature/object identified by nObjectId from this trigger group and updates its alert/ownership state.
 * 1. Resolves nObjectId via g_pGameApp->m_pObjectManager->GetObject(SObjectId(nObjectId)) (g_pGameApp at 0x0076c924 -> +0xA0 -> 0x00461950); returns if not found.
 * 2. Reads the object's current group ID from GetAiController() (virtual slot 31, vtable offset 0x7C -> m_nGroupId at +0x78, defaulting to -1 if no AI controller) and returns if it does not match this->m_nGroupId (offset 0x44).
 * 3. If an AI controller is present, clears its group assignment via SetGroupId(-1) (0x004da1d0).
 * 4. If this->m_bIsActive (offset 0x60) is non-zero and bit 0x08 of pObj->m_nFlags (offset 0x04) is clear: calls GetCreatureComponent()->SetAlertTimer(-1, 4.0f, 0) (virtual slot 6, vtable offset 0x18 -> 0x004b7820) when non-null, calls pObj->SetTriggerOwner(-1) (0x0044cf10), and when this->m_nActiveOwnerId (offset 0x2C) != -1 and pObj->m_sTag (CExoString at offset 0x20) equals "j00h_wflower" (Wild Flower), calls GetCreatureComponent()->ClearSpecialState(0, 0, 0) (0x004b8550).
 * 
 * Compiler Codegen Notes:
 * Passing a temporary SObjectId(nObjectId) into an inline GetObject(const SObjectId&) forwarding to LookupObjectById(const SObjectId&) reproduces the exact L0-L9 prologue register allocation (mov eax, [esp+4] / mov ecx, g_pGameApp / lea edx, [esp+0xc] / mov [esp+0xc], eax / mov ecx, [ecx+0xa0] / push edx) and aligns the eax/edx vtable-load alternation across all 7 virtual calls.
 */

class CExoString {
public:
    char* m_pText;
    unsigned int m_nLength;

    int operator==(const char* szOther);
};

class CCreatureComponent {
public:
    void SetAlertTimer(int nParam1, float fDuration, int nParam3);
    void ClearSpecialState(int nParam1, int nParam2, int nParam3);
};

class CAiController {
public:
    unsigned char m_pad00[0x78];
    int m_nGroupId;

    void SetGroupId(int nGroupId);
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual CCreatureComponent* GetCreatureComponent();
    virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CAiController* GetAiController();

    unsigned int m_nFlags;
    unsigned char m_pad08[0x18];
    CExoString m_sTag;

    void SetTriggerOwner(int nOwnerId);
};

struct SObjectId {
    unsigned int m_nVal;
    SObjectId(unsigned int nVal) : m_nVal(nVal) {}
};

class CObjectManager {
public:
    CGameObject* LookupObjectById(const SObjectId& rId);
    CGameObject* GetObject(const SObjectId& rId) { return LookupObjectById(rId); }
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CObjectManager* m_pObjectManager;
};

extern CGameApp* g_pGameApp;

class CTriggerGroup {
public:
    unsigned char m_pad00[0x2c];
    int m_nActiveOwnerId;
    unsigned char m_pad30[0x14];
    int m_nGroupId;
    unsigned char m_pad48[0x18];
    int m_bIsActive;

    void RemoveMember(unsigned int nObjectId);
};

void CTriggerGroup::RemoveMember(unsigned int nObjectId) {
    CGameObject* pObj = g_pGameApp->m_pObjectManager->GetObject(SObjectId(nObjectId));
    if (!pObj) {
        return;
    }

    int nObjGroup = pObj->GetAiController() ? pObj->GetAiController()->m_nGroupId : -1;
    if (nObjGroup != m_nGroupId) {
        return;
    }

    if (pObj->GetAiController()) {
        pObj->GetAiController()->SetGroupId(-1);
    }

    if (m_bIsActive && !(pObj->m_nFlags & 8)) {
        if (pObj->GetCreatureComponent()) {
            pObj->GetCreatureComponent()->SetAlertTimer(-1, 4.0f, 0);
        }
        pObj->SetTriggerOwner(-1);
        if (m_nActiveOwnerId != -1 && (pObj->m_sTag == "j00h_wflower")) {
            pObj->GetCreatureComponent()->ClearSpecialState(0, 0, 0);
        }
    }
}
