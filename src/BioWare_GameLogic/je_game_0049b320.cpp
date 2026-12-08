// Function: je_game_0049b320
// Address:  0x0049b320 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:19:14.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b320
/*
 * Notes:
 * sub_0049b320 is an Aurora-style NWScript VM command handler (__thiscall, two dword args: command id and parameter count, ret 8, 'this' unused). It pops an object id (StackPopObject je_crt_00694ca0, default OBJECT_INVALID) and an int (StackPopInteger je_crt_006948f0, default 0), and returns -100 (stack underflow) if either fails. Otherwise it resolves the object through the server app's GetGameObject (je_game_00461950) with no type cast, so it applies to any game object. If the int is non-zero it sets bit 0x2 of the generic object flags word at +0x4 (right after the vtable pointer); if zero it clears that bit. It always returns 0 on success and pushes nothing. This is the engine side of a script action SetXxx(object o, int bOn) that toggles a base-object state bit; candidates include plot/immortal/useable/hidden flags. Searching for other code that tests 'test [reg+4],2' on game objects will identify which flag it is. Compiler notes: MSVC 7.1 keeps zero in esi only when the source uses a single-exit nResult with two definitions; early 'return 0;' statements let c2 propagate the constant and produce test/xor instead.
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

#define OBJECT_FLAG_SCRIPT_TOGGLE 0x2

struct CGameObject
{
    PAD1(a0)
    unsigned int m_nObjectFlags;
};

struct CNWSVirtualMachineCommands
{
    int ExecuteCommandSetObjectFlag(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetObjectFlag(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidObject = OBJECT_INVALID;
    int bEnable = 0;

    if (!GetVirtualMachine()->StackPopObject(&oidObject) ||
        !GetVirtualMachine()->StackPopInteger(&bEnable)) {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    } else {
        CGameObject* pObject = GetServerExoApp()->GetGameObject(oidObject);
        if (pObject != 0) {
            if (bEnable) {
                pObject->m_nObjectFlags |= OBJECT_FLAG_SCRIPT_TOGGLE;
            } else {
                pObject->m_nObjectFlags &= ~OBJECT_FLAG_SCRIPT_TOGGLE;
            }
        }
    }
    return nResult;
}
