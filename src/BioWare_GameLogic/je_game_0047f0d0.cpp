// Function: je_game_0047f0d0
// Address:  0x0047f0d0 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:12:58.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f0d0
/*
 * Notes:
 * sub_0047f0d0 is an Aurora/Odyssey-style NWScript VM command handler (CNWSVirtualMachineCommands::ExecuteCommand*, __thiscall, two dword args: command id and parameter count, ret 8, 'this' unused). It pops one object id from the script stack via the VM (global app manager +0x9c, je_crt_00694ca0 = StackPopObject) and returns -100 (stack underflow) if that fails. It then resolves the id via the server app (app manager +0xa0, je_game_00461950 = GetGameObject, taking the id by const reference to a temp) and casts the object through vtable slot 51 (+0xcc; an As<Type>() cast that is called twice, once to test and once to use). On the cast object it calls slot 3 (+0x0c) with 0xff to fetch a sub-object (likely an action-queue or controller lookup by channel/index, 0xff = all/default). If that returns non-null, it calls the sub-object's slot 36 (+0x90) with (0, 0, 0, 3), which looks like a reset/clear with mode 3. It always returns 0, so the script command pushes nothing. Modders: this is the engine side of a script function such as ClearAllActions/ResetX(object); hooking vtable slot 36 of the sub-object class intercepts it. Compiler notes: MSVC 7.1 /O2 needs the VM pointer cached in a local and the server app read through an inline accessor to reproduce the original register colouring.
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

struct CActionQueue
{
    PAD10(a) PAD10(b) PAD10(c)
    PAD1(d0) PAD1(d1) PAD1(d2) PAD1(d3) PAD1(d4) PAD1(d5)
    virtual void Reset(int nArg0, int nArg1, int nArg2, int nMode);
};

struct CActionOwner
{
    PAD1(a0) PAD1(a1) PAD1(a2)
    virtual CActionQueue* GetActionQueue(int nChannel);
};

struct CGameObject
{
    PAD10(a) PAD10(b) PAD10(c) PAD10(d) PAD10(e)
    PAD1(f0)
    virtual CActionOwner* AsActionOwner();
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
    int ExecuteCommandResetActions(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandResetActions(int nCommandId, int nParameters)
{
    OBJECT_ID oidObject;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidObject)) {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    CGameObject* pObject = GetServerExoApp()->GetGameObject(oidObject);
    if (pObject != 0 && pObject->AsActionOwner() != 0) {
        CActionQueue* pQueue = pObject->AsActionOwner()->GetActionQueue(0xff);
        if (pQueue != 0) {
            pQueue->Reset(0, 0, 0, 3);
        }
    }
    return 0;
}
