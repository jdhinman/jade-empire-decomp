// Function: je_game_00494ce0
// Address:  0x00494ce0 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:55:38.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494ce0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandSetObjectPosition implements an NWScript command that pops an object ID and a 3D vector from the virtual machine stack, updates the target game object's position via a virtual call, and pushes a boolean success integer back onto the VM stack.
 * 
 * Subsystem & Parameters:
 * - Part of the NWScript VM command implementer subsystem (CVirtualMachineCmdImplementer, __thiscall, takes int nCommandId and int nParameters, cleans 8 bytes via ret 0x8).
 * - Returns 0 on normal completion or -100 (0xFFFFFF9C) on VM stack pop failure.
 * 
 * Key Struct Layout & Offsets:
 * - Global g_pAppManager (+0x9C -> CVirtualMachine*, +0xA0 -> CClientExoApp*).
 * - CGameObject vtable slot +0x58 (22nd virtual method) accepts (const CVector* pPos, int bImmediate).
 * 
 * Algorithm & Side Effects:
 * - Initializes a local CVector to (0, 0, 0) and pops an object ID (StackPopObject) and vector (StackPopVector) from g_pAppManager->m_pVirtualMachine. If either pop fails, returns -100.
 * - Resolves the game object via g_pAppManager->GetClientExoApp()->GetGameObject(CGameObjectId(nObjectId)).
 * - If the object is null, pushes 0 via StackPushInteger and returns 0.
 * - Otherwise invokes pObject->SetPosition(&vPos, 1), pushes 1 via StackPushInteger, and returns 0.
 * 
 * Compiler Codegen Notes:
 * - Combining the two StackPop checks with || places the shared -100 error return at the function tail.
 * - Accessing CClientExoApp through an inline getter GetClientExoApp() and constructing CGameObjectId(nObjectId) as a const-reference temporary reproduces the exact stack copy at [esp+0x8] and ecx/edx allocation order under MSVC 7.1 (/O2).
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CGameObjectId {
    unsigned int m_nId;
    CGameObjectId(unsigned int nId) : m_nId(nId) {}
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void SetPosition(const CVector* pPos, int bImmediate);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPopVector(CVector* pVector);
    int StackPushInteger(int nValue);
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(const CGameObjectId& id);
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandSetObjectPosition(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetObjectPosition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nObjectId;
    CVector vPos;
    if (!pVM->StackPopObject(&nObjectId) || !pVM->StackPopVector(&vPos))
    {
        return -100;
    }

    CGameObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(CGameObjectId(nObjectId));
    if (pObject == 0)
    {
        pVM->StackPushInteger(0);
        return 0;
    }

    pObject->SetPosition(&vPos, 1);
    pVM->StackPushInteger(1);
    return 0;
}
