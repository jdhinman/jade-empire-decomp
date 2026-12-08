// Function: je_game_00493b20
// Address:  0x00493b20 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:13:52.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493b20
/*
 * Notes:
 * sub_00493b20 is an Aurora/Odyssey-style NWScript VM command handler (CNWSVirtualMachineCommands::ExecuteCommand*, __thiscall, two dword args: command id and parameter count, ret 8). It pops a target object id from the script stack (VM at app manager +0x9c, je_crt_00694ca0 = StackPopObject) and returns -100 (stack underflow) on failure. It resolves the object that is running the script (this+0x8, m_oidObjectRunScript) via the server app's GetGameObject (je_game_00461950), then casts it through vtable slot 31 (+0x7c), called twice (test, then use). If the cast object has a controller pointer at +0x74, the target is handed to the controller's setter (je_game_0044e2a0, __thiscall with one OBJECT_ID arg). Otherwise the id is written directly to the object's field at +0x98. It always returns 0 and pushes nothing. This is the engine side of a script action such as SetTarget/SetAttackTarget(object oTarget) applied to OBJECT_SELF; hooking je_game_0044e2a0 or watching +0x98 captures target changes from scripts. Compiler notes: MSVC 7.1 needs the popped id copied into a block-scoped local inside the pObject null check to keep it in edi with the original frame layout.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

typedef unsigned long OBJECT_ID;

enum
{
    VM_ERROR_STACK_UNDERFLOW = -100
};

struct CVirtualMachine
{
    int StackPopObject(OBJECT_ID* pOid);
};

struct CTargetController
{
    void SetTarget(OBJECT_ID oidTarget);
};

struct CNWSActor
{
    char               m_aData[0x74];
    CTargetController* m_pTargetController;
    char               m_aData2[0x98 - 0x78];
    OBJECT_ID          m_oidTarget;
};

struct CGameObject
{
    PAD10(a) PAD10(b) PAD10(c)
    PAD1(d0)
    virtual CNWSActor* AsNWSActor();
};

struct CServerExoApp
{
    CGameObject* GetGameObject(const unsigned int& nId);
};

struct CAppManager
{
    char             m_aData[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp*   m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

inline CServerExoApp* GetServerExoApp() { return g_pAppManager->m_pServerExoApp; }

struct CNWSVirtualMachineCommands
{
    char      m_aData[0x8];
    OBJECT_ID m_oidObjectRunScript;

    int ExecuteCommandSetTarget(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetTarget(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget)) {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    CGameObject* pObject = GetServerExoApp()->GetGameObject(m_oidObjectRunScript);
    if (pObject != 0) {
        OBJECT_ID oidNewTarget = oidTarget;
        if (pObject->AsNWSActor() != 0) {
        CNWSActor* pActor = pObject->AsNWSActor();
        if (pActor->m_pTargetController != 0) {
            pActor->m_pTargetController->SetTarget(oidNewTarget);
        } else {
            pActor->m_oidTarget = oidNewTarget;
        }
        }
    }
    return 0;
}
