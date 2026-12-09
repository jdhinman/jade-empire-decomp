// Function: je_game_00494920
// Address:  0x00494920 (218 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:41:55.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494920
/*
 * Notes:
 * CNWScriptCommandHandler::ExecuteSetAnimState handles an NWScript command that updates a placeable object's visual animation state in the BioWare Aurora game logic subsystem (ret 0x8, 0xc-byte local stack frame).
 * 
 * It fetches the script virtual machine from g_pGameApp->m_pScriptVM (+0x9c), initializes nValue = 0, and pops an object ID via StackPopObject(&nObjId) followed by an integer via StackPopInteger(&nValue). If either pop fails, it returns the standard NWScript stack-underflow error code -100 (0xffffff9c) via an inline early-return epilogue.
 * 
 * Otherwise, it wraps nObjId in an SObjectId temporary and looks up the entity through g_pGameApp->GetWorld()->GetObjectById() (m_pWorld at +0xa0). If the object exists, casts successfully via virtual AsPlaceable() (vtable slot 6, offset +0x18), and has a non-null CVisualController pointer at CPlaceableObject+0x358, it reads the previous m_nAnimState (+0x338) into nOldValue, writes nValue into m_nAnimState, and—if the value changed and nValue >= 0—calls m_pVisual->UpdateAnimState(-1.0f). Under MSVC 7.1 (/O2), splitting the two StackPop checks keeps the -100 epilogue inline, using CGameApp::GetWorld() aligns the ecx/edx scratch phase on GetObjectById, and binding pPlace before UpdateAnimState(-1.0f) prevents push -1.0f from hoisting ahead of AsPlaceable(), matching all 69 instructions identically.
 */

struct SObjectId {
    int m_nId;
    SObjectId() {}
    SObjectId(int nId) : m_nId(nId) {}
};

class CVirtualMachine {
public:
    int StackPopObject(int* pObjId);
    int StackPopInteger(int* pValue);
};

class CVisualController {
public:
    unsigned char m_pad00[0x338];
    int m_nAnimState;

    void UpdateAnimState(float fParam);
};

struct CPlaceableObject {
    unsigned char m_pad00[0x358];
    CVisualController* m_pVisual;
};

class CGameObject {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual CPlaceableObject* AsPlaceable();
};

class CGameWorld {
public:
    CGameObject* GetObjectById(const SObjectId& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pScriptVM;
    CGameWorld* m_pWorld;
    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CNWScriptCommandHandler {
public:
    int ExecuteSetAnimState(int nCommandId, int nNumParams);
};

int CNWScriptCommandHandler::ExecuteSetAnimState(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pScriptVM;
    int nValue = 0;
    int nObjId;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId));
    if (pObj && pObj->AsPlaceable() && pObj->AsPlaceable()->m_pVisual) {
        int nOldValue = pObj->AsPlaceable()->m_pVisual->m_nAnimState;
        pObj->AsPlaceable()->m_pVisual->m_nAnimState = nValue;
        if (nOldValue != nValue && nValue >= 0) {
            CPlaceableObject* pPlace = pObj->AsPlaceable();
            pPlace->m_pVisual->UpdateAnimState(-1.0f);
        }
    }

    return 0;
}
