// Function: je_game_0049aa20
// Address:  0x0049aa20 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:19:15.417Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049aa20
/*
 * Notes:
 * sub_0049aa20 is an Aurora-style NWScript VM command handler (__thiscall, two dword args: command id and parameter count, ret 8, 'this' unused). It pops an object id (StackPopObject je_crt_00694ca0, default OBJECT_INVALID) and an int (StackPopInteger je_crt_006948f0, default 0), and returns -100 (stack underflow) if either fails. It resolves the object through the server app's GetGameObject (je_game_00461950) and casts via vtable slot 9 (+0x24, the creature cast also used by the float getter sub_004849a0). If the creature's stats/attributes pointer at +0x1b8 is non-null, it writes the int to offset +0x8 of that block. It returns 0 and pushes nothing. This is the engine side of a script action SetXxx(object oCreature, int nValue) on a creature sub-structure. The same +0x1b8 block holds a float at +0x54 (read by sub_004849a0, default 45.0), so it is likely a combat/AI or movement parameter block rather than core stats. Compiler notes: the single-exit nResult form is what makes MSVC 7.1 keep zero in edi and emit cmp-against-register for the null checks.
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

struct CCreatureStats
{
    char m_aData[0x8];
    int  m_nScriptValue;
};

struct CNWSCreature
{
    char            m_aData[0x1b8];
    CCreatureStats* m_pStats;
};

struct CGameObject
{
    PAD1(a0) PAD1(a1) PAD1(a2) PAD1(a3) PAD1(a4) PAD1(a5) PAD1(a6) PAD1(a7) PAD1(a8)
    virtual CNWSCreature* AsNWSCreature();
};

struct CNWSVirtualMachineCommands
{
    int ExecuteCommandSetCreatureStatValue(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetCreatureStatValue(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidCreature = OBJECT_INVALID;
    int nValue = 0;

    if (!GetVirtualMachine()->StackPopObject(&oidCreature) ||
        !GetVirtualMachine()->StackPopInteger(&nValue)) {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    } else {
        CGameObject* pObject = GetServerExoApp()->GetGameObject(oidCreature);
        if (pObject != 0 && pObject->AsNWSCreature() != 0 &&
            pObject->AsNWSCreature()->m_pStats != 0) {
            pObject->AsNWSCreature()->m_pStats->m_nScriptValue = nValue;
        }
    }
    return nResult;
}
