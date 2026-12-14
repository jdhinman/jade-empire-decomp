// Function: je_game_004970a0
// Address:  0x004970a0 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:41:03.731Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004970a0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetProjectileTarget implements an Aurora NWScript virtual machine command handler that sets a 3D target vector on a projectile/emitter game object. Using the __thiscall convention with two unused stack arguments (nCommandId and nParameters, ret 0x8), it default-initializes a local Vector vPos to (0.0f, 0.0f, 0.0f) and fetches the global CVirtualMachine pointer from g_pAppManager->m_pVirtualMachine (+0x9C).
 * 
 * It pops a target object ID via StackPopObject(&oidTarget) and a 3D vector via StackPopVector(&vPos); if either pop fails, the handler immediately returns VM error code -100 (0xFFFFFF9C). Otherwise, it wraps oidTarget into a CObjectId and resolves the object through g_pAppManager->m_pServerExoApp->GetGameObjectById (+0xA0). If the object is non-null and its virtual cast at vtable offset +0x34 (AsProjectileObject) returns non-null, it calls SetTargetPosition(vPos) on the resulting object before returning 0.
 * 
 * Under MSVC 7.1 /O2, splitting the two StackPop checks into separate if statements keeps the -100 return epilogue inline, and caching CServerExoApp* after constructing CObjectId(oidTarget) aligns the ecx/edx scratch registers across all 49 instructions.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CProjectileObject {
public:
    void SetTargetPosition(const Vector& vPos);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual CProjectileObject* AsProjectileObject();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutId);
    int StackPopVector(Vector* pOutVec);
};

class CServerExoApp {
public:
    CGameObject* GetGameObjectById(const CObjectId& oid);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandSetProjectileTarget(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetProjectileTarget(int nCommandId, int nParameters) {
    Vector vPos;
    unsigned int oidTarget;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopVector(&vPos)) {
        return -100;
    }

    CObjectId oidLookup(oidTarget);
    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pApp->GetGameObjectById(oidLookup);
    if (pObj && pObj->AsProjectileObject()) {
        pObj->AsProjectileObject()->SetTargetPosition(vPos);
    }

    return 0;
}
