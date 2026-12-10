// Function: je_game_0048bb70
// Address:  0x0048bb70 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:03:54.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048bb70
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetWorldVector is an Aurora NWScript command handler taking (nCommandId, nNumParams) that pops a 3-float SVector3 parameter from the virtual machine stack and forwards it by value to the global cdecl helper ApplyWorldVector. It initializes a local 12-byte SVector3 to (0.0f, 0.0f, 0.0f) on the stack, retrieves g_pAppManager->GetVirtualMachine() (+0x9c), and calls StackPopVector(&vTarget). If the pop fails, it returns the standard script VM stack-underflow error code -100 (0xffffff9c). On success, it copies the three 32-bit components into a 12-byte outgoing argument frame via sub esp, 0xc, invokes ApplyWorldVector, cleans the stack with add esp, 0xc, and returns 0.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

void ApplyWorldVector(SVector3 vTarget);

struct CVirtualMachine {
    int StackPopVector(SVector3* pOutVec);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteSetWorldVector(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetWorldVector(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    SVector3 vTarget;
    if (!pVM->StackPopVector(&vTarget)) {
        return -100;
    }
    ApplyWorldVector(vTarget);
    return 0;
}
