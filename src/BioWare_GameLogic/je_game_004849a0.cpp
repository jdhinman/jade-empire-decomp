// Function: je_game_004849a0
// Address:  0x004849a0 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:18:14.104Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004849a0
/*
 * Notes:
 * sub_004849a0 is an Aurora-style NWScript VM command handler (__thiscall, two dword args: command id and parameter count, ret 8, 'this' unused). It caches the VM (app manager +0x9c) and pops an object id (StackPopObject, je_crt_00694ca0), returning -100 on underflow. It resolves the object through the server app (+0xa0, GetGameObject je_game_00461950) and casts through vtable slot 9 (+0x24, a creature cast, called twice). It then follows the creature's stats/attributes pointer at +0x1b8 and reads the float at +0x54 from that block. If the object is not a creature, the result defaults to 45.0f, which hints at an angle- or distance-like quantity, such as a facing or perception cone in degrees or a default range. The value is pushed as a float via StackPushFloat (je_crt_006949c0); the handler returns 0, or -99 on push failure. Note that the stats pointer is dereferenced without a null check, unlike the setter sibling sub_0049aa20, which checks +0x1b8 before writing to it. Modders: this is the read side of a script function float GetXxx(object oCreature); the 45.0 default is useful for recognising it in compiled scripts.
 */

#define PAD1(a) virtual void Pad##a();

typedef unsigned long OBJECT_ID;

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
    char  m_aData[0x54];
    float m_fScriptValue;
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
    int ExecuteCommandGetCreatureFloat(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetCreatureFloat(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = GetVirtualMachine();
    OBJECT_ID oidCreature;
    float fValue = 45.0f;

    if (!pVM->StackPopObject(&oidCreature)) {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    CGameObject* pObject = GetServerExoApp()->GetGameObject(oidCreature);
    if (pObject != 0 && pObject->AsNWSCreature() != 0) {
        fValue = pObject->AsNWSCreature()->m_pStats->m_fScriptValue;
    }

    return pVM->StackPushFloat(fValue) ? 0 : VM_ERROR_STACK_OVERFLOW;
}
