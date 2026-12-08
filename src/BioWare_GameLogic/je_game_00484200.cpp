// Function: je_game_00484200
// Address:  0x00484200 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:13:27.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484200
/*
 * Notes:
 * sub_00484200 is an Aurora/Odyssey-style NWScript VM command handler (CNWSVirtualMachineCommands::ExecuteCommand*, __thiscall with 'this' unused, two dword args: command id and parameter count, ret 8). It caches the virtual machine pointer (app manager +0x9c) and pops an object id via StackPopObject (je_crt_00694ca0), returning -100 (stack underflow) on failure. It resolves the id through the server app (app manager +0xa0) with GetGameObject (je_game_00461950, id passed by const reference to a temp), then checks vtable slot 10 (+0x28) for a creature-type cast. If the cast succeeds it reads the int at creature+0x4e8, otherwise it uses -1 (the script-side 'invalid' sentinel). The value is pushed back with StackPushInteger (je_crt_00694940); the handler returns 0 on success or -99 (stack overflow) if the push fails. This is the engine side of a script getter of the form int GetXxx(object oCreature), returning -1 for non-creatures; offset 0x4e8 on the creature class is the field to rename once identified. Compiler notes: the VM pointer must be a local, and the server app must be read via an inline accessor, to reproduce MSVC 7.1's register colouring.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

typedef unsigned long OBJECT_ID;

enum
{
    VM_ERROR_STACK_OVERFLOW  = -99,
    VM_ERROR_STACK_UNDERFLOW = -100
};

struct CVirtualMachine
{
    int StackPopObject(OBJECT_ID* pOid);
    int StackPushInteger(int nValue);
};

struct CNWSCreature
{
    char m_aData[0x4e8];
    int  m_nCreatureValue;
};

struct CGameObject
{
    PAD10(a)
    virtual CNWSCreature* AsNWSCreature();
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
    int ExecuteCommandGetCreatureValue(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetCreatureValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    OBJECT_ID oidCreature;
    if (!pVM->StackPopObject(&oidCreature)) {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    int nValue = -1;
    CGameObject* pObject = GetServerExoApp()->GetGameObject(oidCreature);
    if (pObject != 0 && pObject->AsNWSCreature() != 0) {
        nValue = pObject->AsNWSCreature()->m_nCreatureValue;
    }

    if (!pVM->StackPushInteger(nValue)) {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
