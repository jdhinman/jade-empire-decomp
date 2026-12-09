// Function: je_game_004929a0
// Address:  0x004929a0 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:11:35.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004929a0
/*
 * Notes:
 * CNWScriptCommandHandler::ExecuteSetObjectVector implements a NWScript engine command that pops an object ID and a 3D vector (three floats) from the script VM stack and applies the vector to a placeable object.
 * 
 * It zero-initializes a local CVector vVec and pops nObjId (StackPopObject) followed by vVec.x, vVec.y, and vVec.z (three StackPopFloat calls) from g_pGameApp->m_pScriptVM (+0x9c), returning VM error -100 (0xffffff9c) immediately if any pop fails. It resolves nObjId via g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId)). If the returned CGameObject is non-null and virtual slot 11 (AsPlaceable() at vtable +0x2c) returns a non-null CPlaceableObject*, it calls AsPlaceable() again, binds the pointer, and invokes SetTargetVector(vVec) passing the 12-byte CVector by value on the stack. Binding pPlaceable before calling SetTargetVector ensures MSVC 7.1 dispatches AsPlaceable() prior to copying vVec onto the outgoing stack frame. Always returns 0 on valid stack pops.
 */

struct CVector {
    float x, y, z;
};

struct SObjectId {
    int m_nId;
    SObjectId() {}
    SObjectId(int nId) : m_nId(nId) {}
};

class CVirtualMachine {
public:
    int StackPopObject(int* pObjId);
    int StackPopFloat(float* pValue);
};

class CPlaceableObject {
public:
    void SetTargetVector(CVector vVec);
};

class CGameObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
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
    int ExecuteSetObjectVector(int nCommandId, int nNumParams);
};

int CNWScriptCommandHandler::ExecuteSetObjectVector(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pScriptVM;
    int nObjId;
    CVector vVec;
    vVec.x = 0.0f;
    vVec.y = 0.0f;
    vVec.z = 0.0f;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vVec.x)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vVec.y)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vVec.z)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId));
    if (pObj && pObj->AsPlaceable()) {
        CPlaceableObject* pPlaceable = pObj->AsPlaceable();
        pPlaceable->SetTargetVector(vVec);
    }

    return 0;
}
