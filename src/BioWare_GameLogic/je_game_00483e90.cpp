// Function: je_game_00483e90
// Address:  0x00483e90 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:18:13.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483e90
/*
 * Notes:
 * sub_00483e90 is an Aurora-style NWScript VM command handler (CNWSVirtualMachineCommands::ExecuteCommand*, __thiscall with 'this' unused, two dword args: command id and parameter count, ret 8). It caches the VM (app manager +0x9c) and pops an object id via StackPopObject (je_crt_00694ca0), returning -100 (stack underflow) on failure; the id starts as OBJECT_INVALID (0xFFFFFFFF). It resolves the object via the server app (app manager +0xa0) with GetGameObject (je_game_00461950) and casts through vtable slot 15 (+0x3c), called twice: once to test, once to use. On success it calls the non-virtual getter je_game_0047a450 (__thiscall, no args, returns int) on the cast object; otherwise the result is 0. The value is pushed with StackPushInteger (je_crt_00694940), and the handler returns 0, or -99 (stack overflow) if the push fails. This is the engine side of a script function shaped int GetXxx(object o), returning 0 for invalid or wrong-type objects. Identifying je_game_0047a450 names the script function. Compiler notes: the VM pointer must be a local and the server app read via an inline accessor to reproduce MSVC 7.1's register colouring; the result variable is held in edi.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

typedef unsigned long OBJECT_ID;
#define OBJECT_INVALID ((OBJECT_ID)0xFFFFFFFF)

enum
{
    VM_ERROR_STACK_OVERFLOW  = -99,
    VM_ERROR_STACK_UNDERFLOW = -100
};

struct CVirtualMachine
{
    int StackPopObject(OBJECT_ID* pOid);
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
    int StackPushFloat(float fValue);
};

struct CGameObject;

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

inline CVirtualMachine* GetVirtualMachine() { return g_pAppManager->m_pVirtualMachine; }
inline CServerExoApp*   GetServerExoApp()   { return g_pAppManager->m_pServerExoApp; }

struct CNWSObject
{
    int GetScriptValue();
};

struct CGameObject
{
    PAD10(a)
    PAD1(b0) PAD1(b1) PAD1(b2) PAD1(b3) PAD1(b4)
    virtual CNWSObject* AsNWSObject();
};

struct CNWSVirtualMachineCommands
{
    int ExecuteCommandGetObjectValue(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetObjectValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = GetVirtualMachine();
    OBJECT_ID oidObject = OBJECT_INVALID;
    int nValue = 0;

    if (!pVM->StackPopObject(&oidObject)) {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    CGameObject* pObject = GetServerExoApp()->GetGameObject(oidObject);
    if (pObject != 0 && pObject->AsNWSObject() != 0) {
        nValue = pObject->AsNWSObject()->GetScriptValue();
    }

    return pVM->StackPushInteger(nValue) ? 0 : VM_ERROR_STACK_OVERFLOW;
}
