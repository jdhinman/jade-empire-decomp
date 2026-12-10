// Function: je_crt_00513280
// Address:  0x00513280 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:44:04.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00513280
/*
 * Notes:
 * CTargetIndicator::UpdateTarget resolves the controlled creature and the tracked target object, refreshes the target's state if valid, and toggles the UI indicator visible when the target differs from the controlled creature or hidden otherwise.
 * 
 * Parameters: None (__thiscall, void return with ret 0).
 * 
 * Key globals and fields: g_pAppManager->m_pClientExoApp (+0xA0) provides GetControlledCreature() and GetGameObject(CObjectId*). CTargetIndicator stores m_oidTarget at +0x3C. CGameObject stores its 32-bit object ID at +0x8 and exposes RefreshState() at vtable +0x18.
 * 
 * Algorithm: Fetches pControlled = GetControlledCreature(); returns immediately if null. Copies m_oidTarget to a stack slot and calls GetGameObject(&oid). If pTarget is non-null, records bDifferent = (pTarget->m_nObjectId != pControlled->m_nObjectId), invokes pTarget->RefreshState(), and calls ShowIndicator() and returns if bDifferent is non-zero. Otherwise falls through to HideIndicator().
 * 
 * Compiler codegen details: MSVC 7.1 reserves a 4-byte stack slot via push ecx for the CObjectId lookup temporary and shrink-wraps push edi / pop edi around the bDifferent comparison and virtual call.
 */

struct CObjectId {
    unsigned int m_nId;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void RefreshState();

    int m_nPad0;
    int m_nObjectId;
};

class CClientExoApp {
public:
    CGameObject* GetControlledCreature();
    CGameObject* GetGameObject(CObjectId* pObjId);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CTargetIndicator {
public:
    int m_nPad0[15];
    CObjectId m_oidTarget;

    void HideIndicator();
    void ShowIndicator();
    void UpdateTarget();
};

void CTargetIndicator::UpdateTarget() {
    CGameObject* pControlled = g_pAppManager->GetClientExoApp()->GetControlledCreature();
    if (!pControlled) {
        return;
    }
    CObjectId oid = m_oidTarget;
    CGameObject* pTarget = g_pAppManager->GetClientExoApp()->GetGameObject(&oid);
    if (pTarget) {
        int bDifferent = 0;
        if (pTarget->m_nObjectId != pControlled->m_nObjectId) {
            bDifferent = 1;
        }
        pTarget->RefreshState();
        if (bDifferent) {
            ShowIndicator();
            return;
        }
    }
    HideIndicator();
}
