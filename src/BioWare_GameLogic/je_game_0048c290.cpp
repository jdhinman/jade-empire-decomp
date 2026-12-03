// Function: je_game_0048c290
// Address:  0x0048c290 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:10:39.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048c290
/*
 * Notes:
 * CScriptCmds::ExecuteCommand (0x0048c290, 244 bytes) is an NWScript command handler (ret 0x8) that pops three floats and one integer from the virtual machine stack (g_pEngine->m_pVM at +0x9c): vPos.x, vPos.y, fVal, and nArg, returning -100 (0xffffff9c) if any stack pop fails. It default-initializes the 12-byte CVector3 vPos to (0, 0, 0), explicitly zeroes vPos.z again after popping, heap-allocates a 0x44-byte CAction constructed with action type 0x65, &vPos, fVal, and nArg (0x00455c20) under EH state 0, invokes pAction->Execute() (0x00455ce0), and returns 0. Modders scripting this command should note that the Z component of the target position is forced to 0.0f rather than popped from the script stack.
 */

typedef int int32_t;

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CVirtualMachine {
    int32_t StackPopFloat(float* pOut);
    int32_t StackPopInteger(int32_t* pOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
};

extern CEngine* g_pEngine;

struct CAction {
    int32_t m_data[0x44 / 4];

    CAction(int32_t nType, CVector3* pPos, float fVal, int32_t nArg);
    void Execute();
};

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CVector3 vPos;
    float fVal;
    int32_t nArg;
    if (!pVM->StackPopFloat(&vPos.x)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vPos.y)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fVal)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nArg)) {
        return -100;
    }
    vPos.z = 0.0f;
    CAction* pAction = new CAction(0x65, &vPos, fVal, nArg);
    pAction->Execute();
    return 0;
}
