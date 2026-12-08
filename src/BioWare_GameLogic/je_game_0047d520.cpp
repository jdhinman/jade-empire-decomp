// Function: je_game_0047d520
// Address:  0x0047d520 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:18:57.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d520
/*
 * Notes:
 * sub_0047d520 is an Aurora-style NWScript VM command handler (__thiscall, two dword args: command id and parameter count, ret 8, 'this' unused). Unlike most handlers it does not bail out early when a pop fails. It pops an object id (StackPopObject je_crt_00694ca0, default OBJECT_INVALID 0xFFFFFFFF) and an int (StackPopInteger je_crt_006948f0, default 0), and records -100 (stack underflow) as the return code if either fails, but still runs the body with whatever defaults remain. If the id is not OBJECT_INVALID, it resolves the object via the server app's GetGameObject (je_game_00461950), casts through vtable slot 10 (+0x28, the creature cast also seen in sub_00484200), and adds the int to the creature field at +0x83c (a running counter or accumulator). It returns the recorded code: 0, or -100 if any pop failed. This is the engine side of a script action of the form AdjustXxx(object oCreature, int nDelta); +0x83c on the creature class is an additive counter (e.g. a reputation, alignment or XP-like accumulator) and can be found by tracing other users of that offset. Compiler notes: the second argument's local must be declared between the two pops so that MSVC 7.1 emits its zero store after the first pop.
 */

#define PAD1(a) virtual void Pad##a();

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

struct CNWSCreature
{
    char m_aData[0x83c];
    int  m_nScriptCounter;
};

struct CGameObject
{
    PAD1(a0) PAD1(a1) PAD1(a2) PAD1(a3) PAD1(a4) PAD1(a5) PAD1(a6) PAD1(a7) PAD1(a8) PAD1(a9)
    virtual CNWSCreature* AsNWSCreature();
};

struct CNWSVirtualMachineCommands
{
    int ExecuteCommandAdjustCreatureCounter(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandAdjustCreatureCounter(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidCreature = OBJECT_INVALID;
    if (!GetVirtualMachine()->StackPopObject(&oidCreature)) {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }

    int nAmount = 0;
    if (!GetVirtualMachine()->StackPopInteger(&nAmount)) {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }

    if (oidCreature != OBJECT_INVALID) {
        CGameObject* pObject = GetServerExoApp()->GetGameObject(oidCreature);
        if (pObject != 0 && pObject->AsNWSCreature() != 0) {
            pObject->AsNWSCreature()->m_nScriptCounter += nAmount;
        }
    }
    return nResult;
}
