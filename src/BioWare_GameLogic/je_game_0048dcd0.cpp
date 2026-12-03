// Function: je_game_0048dcd0
// Address:  0x0048dcd0 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:55:52.486Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048dcd0
/*
 * Notes:
 * This NWScript command handler dispatches a type 0x68 (104) script-driven engine event (such as a camera, map, or spatial effect command). It retrieves CVirtualMachine* from g_pEngine->GetVM() (+0x9c), zero-initializes a 3D Vector vPos (leaving vPos.z = 0.0f), and pops vPos.x, vPos.y, a float parameter fVal, and an int32_t parameter nVal via StackPopFloat and StackPopInt. If any pop fails, it returns VM error -100 (0xffffff9c). Otherwise it heap-allocates a 0x44-byte CEvent via operator new, constructs it with event type 0x68, vPos, fVal, and nVal under EH protection, invokes pEvt->Execute(), and returns 0.
 */

typedef int int32_t;

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CEvent {
    char m_pad[0x44];

    CEvent(int32_t nType, const Vector& vPos, float fVal, int32_t nVal);
    void Execute();
};

struct CVirtualMachine {
    int32_t StackPopFloat(float* pOut);
    int32_t StackPopInt(int32_t* pOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;

    CVirtualMachine* GetVM() { return m_pVM; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->GetVM();
    Vector vPos;
    float fVal;
    int32_t nVal;
    if (!pVM->StackPopFloat(&vPos.x)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vPos.y)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fVal)) {
        return -100;
    }
    if (!pVM->StackPopInt(&nVal)) {
        return -100;
    }
    CEvent* pEvt = new CEvent(0x68, vPos, fVal, nVal);
    pEvt->Execute();
    return 0;
}
