// Function: je_game_00497df0
// Address:  0x00497df0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:48:47.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497df0
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / Vector Math (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandVectorMagnitude(int nCommandId, int nNumParams) implements the NWScript VectorMagnitude(vector vVector) built-in function, popping a 3D vector from the VM stack and pushing its Euclidean length.
 * 
 * Parameters & Key Struct Offsets:
 * - g_pAppManager (0x76c924): CAppManager*; offset +0x9c holds CVirtualMachine*.
 * - CVirtualMachine: StackPopVector(Vector3*) (0x6949f0), StackPushFloat(float) (0x6949c0).
 * - Vector3_Length(const Vector3*) (0x5c09a0): __cdecl math helper returning sqrt(x*x + y*y + z*z) in x87 ST(0).
 * - nCommandId, nNumParams: standard NWScript command dispatch arguments (unused, cleaned via ret 8).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a local Vector3 vVec = (0, 0, 0) on the stack and pops the vector argument via pVM->StackPopVector(&vVec).
 * 2. If StackPopVector fails (returns 0), returns VM error code -100 (0xffffff9c).
 * 3. Computes fLen = Vector3_Length(&vVec) and pushes fLen onto the VM stack via pVM->StackPushFloat(fLen).
 * 4. Returns 0 on push success or -99 (0xffffff9d, stack overflow) on failure.
 * 
 * Edge Cases & Modding Notes:
 * - Standard NWScript math intrinsic; returns 0.0f for zero vectors and propagates -100/-99 VM stack error codes consistently with other NWScript command handlers.
 * - Compiler codegen: MSVC 7.1 lowers `if (!pVM->StackPushFloat(fLen)) return -99; return 0;` to branchless `neg eax; sbb eax,eax; and eax,0x63; add eax,0xffffff9d`, matching all 33 instructions verbatim.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

extern "C" float __cdecl Vector3_Length(const Vector3* v);

class CVirtualMachine {
public:
    int StackPopVector(Vector3* pOutVec);
    int StackPushFloat(float fVal);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandVectorMagnitude(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandVectorMagnitude(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    Vector3 vVec;
    if (!pVM->StackPopVector(&vVec)) {
        return -100;
    }

    float fLen = Vector3_Length(&vVec);
    if (!pVM->StackPushFloat(fLen)) {
        return -99;
    }
    return 0;
}
