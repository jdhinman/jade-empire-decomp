// Function: je_game_0048dbd0
// Address:  0x0048dbd0 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:29:08.237Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048dbd0
/*
 * Notes:
 * NWScript virtual machine command handler that spawns or triggers a positional world/camera/effect event (type ID 0x67, sister to je_game_0048be50 which uses type ID 0x64). It initializes a 3D CVector vPos to (0, 0, 0) and pops four floats (vPos.x, vPos.y, vPos.z, fArg4) plus one integer (nArg5) from g_pEngine->m_pVM (+0x9c), returning VM error -100 on any stack underflow. On success it allocates a 0x44-byte controller object (CObj44) with EH-guarded new, passes (0x67, vPos, fArg4, nArg5) to its constructor, executes Run(), and returns 0.
 */

typedef int int32_t;

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CVirtualMachine {
    int32_t StackPopFloat(float* pfOut);
    int32_t StackPopInteger(int32_t* pnOut);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
};

extern CEngine* g_pEngine;

struct CObj44 {
    char m_pad[0x44];

    CObj44(int32_t nId, const CVector& vPos, float fArg4, int32_t nArg5);
    void Run();
};

struct CServer {
    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CServer::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CVector vPos;
    float fArg4;
    int32_t nArg5;
    if (!pVM->StackPopFloat(&vPos.x)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vPos.y)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vPos.z)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fArg4)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nArg5)) {
        return -100;
    }
    CObj44* pObj = new CObj44(0x67, vPos, fArg4, nArg5);
    pObj->Run();
    return 0;
}
