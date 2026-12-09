// Function: je_game_00482fa0
// Address:  0x00482fa0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:37:21.141Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482fa0
/*
 * Notes:
 * Role / Subsystem:
 * `CNWVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations` is an NWScript virtual machine command handler that pops two script location engine structures (type 2), computes the Euclidean distance between their 3D positions, frees both temporary script structures, and pushes the resulting float back onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CNWVirtualMachineCommands`.
 * - `nCommandId` (`[esp+0x4]`), `nParameters` (`[esp+0x8]`): standard NWScript command handler arguments (`ret 0x8`), unused in this handler.
 * - Global `g_pAppManager` (`0x0076C924`): provides `CVirtualMachine* m_pVirtualMachine` at `+0x9C`.
 * - `CScriptLocation`: begins with `CVector3 m_vPosition` (`+0x0` x, `+0x4` y, `+0x8` z) and has a non-virtual destructor (`0x005E5400`) invoked before `operator delete` (`0x006B2306`).
 * - VM helpers: `StackPopEngineStructure(2, void**)` (`0x00694BD0`), `StackPushFloat(float)` (`0x006949C0`), and `VectorMagnitude(const CVector3&)` (`0x005C09A0`).
 * 
 * Algorithm & Edge Cases:
 * Pops `pLoc1` and `pLoc2` in order; on first pop failure returns `-100` (`0xFFFFFF9C`), and on second pop failure deletes `pLoc1` before returning `-100`. Computes `fDist = VectorMagnitude(pLoc1->m_vPosition - pLoc2->m_vPosition)`, deletes both location objects, and pushes `fDist`, returning `0` on success or `-99` (`0xFFFFFF9D`) on stack overflow.
 * 
 * Compiler Codegen:
 * Using `CVector3(fx, fy, fz)` inside `operator-` triggers MSVC 7.1 right-to-left argument evaluation (`fld z; fsub z; fld y; fsub y; fld x; fsub x; fstp x; fstp y; fstp z`) with RVO directly into the 12-byte stack slot inside the 0x18-byte frame, while `if (!StackPushFloat(fDist)) return -99; return 0;` lowers to branchless `neg/sbb/and 0x63/add -99`, matching all 80 instructions cleanly.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CScriptLocation {
    CVector3 m_vPosition;
    ~CScriptLocation();
};

extern float VectorMagnitude(const CVector3& vVec);

struct CVirtualMachine {
    int32_t StackPopEngineStructure(int32_t nStructType, void** ppStructure);
    int32_t StackPushFloat(float fValue);
};

struct CAppManager {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandGetDistanceBetweenLocations(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CScriptLocation* pLoc1;
    CScriptLocation* pLoc2;

    if (!pVM->StackPopEngineStructure(2, (void**)&pLoc1)) {
        return -100;
    }
    if (!pVM->StackPopEngineStructure(2, (void**)&pLoc2)) {
        delete pLoc1;
        return -100;
    }

    float fDist = VectorMagnitude(pLoc1->m_vPosition - pLoc2->m_vPosition);

    delete pLoc1;
    delete pLoc2;

    if (!pVM->StackPushFloat(fDist)) {
        return -99;
    }
    return 0;
}
