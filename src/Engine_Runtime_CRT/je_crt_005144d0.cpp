// Function: je_crt_005144d0
// Address:  0x005144d0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:39:00.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005144d0
/*
 * Notes:
 * CGameVisualController::SyncActiveVisualParameters synchronizes four active visual effect parameters from the client's current visual state object onto the controller's visual target in the Jade Empire runtime layer.
 * 
 * First, it dereferences the global application manager pointer g_pAppManager to obtain m_pClientExoApp (offset +0xA0) and calls GetActiveVisualState() to retrieve the active CActiveVisualState instance. Next, it allocates four local integer/scalar slots on the stack (nVal0..nVal3) and passes their addresses to CActiveVisualState::GetParameters(&nVal0, &nVal1, &nVal2, &nVal3). It then forwards pState->m_nType (offset +0x190) along with the four populated parameter values into m_pTarget->ApplyParameters(...) via virtual call at vtable offset +0x3C on the target pointer stored at offset +0xA94 of CGameVisualController. Finally, it invokes pState->EndUpdate() to finalize the state transaction.
 * 
 * Under MSVC 7.1 /O2, keeping this in edi and pState in esi with four sequential stack locals matches all 37 instructions, exact stack frame size (sub esp, 0x10), and descending address-push order with zero stack delta.
 */

class CVisualTarget {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38();
    virtual void ApplyParameters(int nType, int nVal0, int nVal1, int nVal2, int nVal3);
};

class CActiveVisualState {
public:
    int m_nPad0[100];
    int m_nType;

    void GetParameters(int* pVal0, int* pVal1, int* pVal2, int* pVal3);
    void EndUpdate();
};

class CClientExoApp {
public:
    CActiveVisualState* GetActiveVisualState();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CGameVisualController {
public:
    int m_nPad0[677];
    CVisualTarget* m_pTarget;

    void SyncActiveVisualParameters();
};

void CGameVisualController::SyncActiveVisualParameters() {
    CActiveVisualState* pState = g_pAppManager->m_pClientExoApp->GetActiveVisualState();
    int nVal0;
    int nVal1;
    int nVal2;
    int nVal3;
    pState->GetParameters(&nVal0, &nVal1, &nVal2, &nVal3);
    m_pTarget->ApplyParameters(pState->m_nType, nVal0, nVal1, nVal2, nVal3);
    pState->EndUpdate();
}
