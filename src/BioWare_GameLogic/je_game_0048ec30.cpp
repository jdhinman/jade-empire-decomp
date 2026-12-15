// Function: je_game_0048ec30
// Address:  0x0048ec30 (364 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:24:10.017Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ec30
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandLocation implements the NWScript Location(object oArea, vector vPosition, float fOrientation) virtual machine command, constructing a CScriptLocation engine structure and pushing it onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - (nCommandId, nParameters): unused __thiscall VM command arguments (ret 0x8).
 * - g_pAppManager (+0x9c m_pVirtualMachine): StackPopObject, StackPopVector, StackPopFloat, and StackPushEngineStructure(2, &loc) (engine structure type 2 = Location).
 * - CScriptLocation (28 B): +0x00 m_vPosition (CVector), +0x0c m_vOrientation (CVector), +0x18 m_oidArea (unsigned int); constructed by CScriptLocation() and destroyed by ~CScriptLocation() under SEH state 0.
 * 
 * Algorithm & Return Codes:
 * 1. Default-initializes vPosition to (0, 0, 0) and constructs CScriptLocation loc.
 * 2. Pops oidArea, vPosition, and fOrientation via a combined logical-OR check; returns -100 (0xffffff9c, VM stack underflow) on any failure.
 * 3. Assigns loc.m_oidArea = oidArea and loc.m_vPosition = vPosition.
 * 4. Converts fOrientation from degrees to radians (* pi/180), computes vOrient = (cos(rad), sin(rad), 0.0f) via x87 fsin/fcos intrinsics, and stores VectorNormalize(vOrient) into loc.m_vOrientation.
 * 5. Pushes &loc via StackPushEngineStructure(2, &loc); returns -99 (0xffffff9d, VM stack overflow) on failure or 0 on success.
 * 
 * Codegen: Assigning m_oidArea before m_vPosition and using a combined || guard matches the exact instruction scheduling and tail-placed -100 epilogue.
 */

#include <math.h>

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

CVector VectorNormalize(const CVector& vIn);

struct CScriptLocation {
    CVector m_vPosition;
    CVector m_vOrientation;
    unsigned int m_oidArea;

    CScriptLocation();
    ~CScriptLocation();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutObjectId);
    int StackPopVector(CVector* pOutVector);
    int StackPopFloat(float* pOutFloat);
    int StackPushEngineStructure(int nStructureType, void* pStructure);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandLocation(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandLocation(int nCommandId, int nParameters) {
    unsigned int oidArea;
    float fOrientation;
    CVector vPosition;
    CScriptLocation loc;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidArea) ||
        !pVM->StackPopVector(&vPosition) ||
        !pVM->StackPopFloat(&fOrientation)) {
        return -100;
    }

    loc.m_oidArea = oidArea;
    loc.m_vPosition = vPosition;

    double fRadians = fOrientation * 0.017453292519943295;
    CVector vOrient((float)cos(fRadians), (float)sin(fRadians), 0.0f);
    loc.m_vOrientation = VectorNormalize(vOrient);

    if (!pVM->StackPushEngineStructure(2, &loc)) {
        return -99;
    }
    return 0;
}
