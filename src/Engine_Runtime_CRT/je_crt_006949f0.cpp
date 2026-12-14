// Function: je_crt_006949f0
// Address:  0x006949f0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:28:50.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006949f0
/*
 * Notes:
 * Pops a 3D vector (three consecutive NWScript float values in Z, Y, X stack order) from the Aurora NWScript virtual machine stack in CVirtualMachine::StackPopVector.
 * 
 * Parameters & Struct Layout:
 * - this (CVirtualMachine* in ECX): embeds CVirtualMachineStack m_cStack at offset +0x190.
 * - CVirtualMachineStack: int m_nStackPointer (+0x0), int m_nBasePointer (+0x4), int m_nTotalSize (+0x8), char* m_pchStackTypes (+0xc), int* m_pStackNodes (+0x10).
 * - pVector (Vector3*): output pointer receiving z (+0x8), y (+0x4), and x (+0x0).
 * 
 * Algorithm & Side Effects:
 * - Calls CVirtualMachine::StackPopFloat(&fTemp) three times in sequence.
 * - Each pop verifies m_nStackPointer > 0 and m_pchStackTypes[nTop] == 4 (float type tag), reads the float from m_pStackNodes[nTop], and calls CVirtualMachineStack::ModifyStackPointer(nTop).
 * - Stores the first popped float into pVector->z, the second into pVector->y, and the third into pVector->x. If any pop fails (returns != 1), stops immediately and returns the failure code (0).
 * 
 * Compiler Codegen:
 * - Because CVirtualMachine::StackPopFloat is defined in the same translation unit, MSVC 7.1 (/O2 /Ob2) automatically inlines the first StackPopFloat call (for Z) while leaving the subsequent two calls (for Y and X) as direct calls to StackPopFloat.
 */

#include "je_common.h"

struct CVirtualMachineStack {
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    char* m_pchStackTypes;
    int* m_pStackNodes;

    void ModifyStackPointer(int nNewSP);
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x190];
    CVirtualMachineStack m_cStack;

    int StackPopFloat(float* pFloat);
    int StackPopVector(Vector3* pVector);
};

int CVirtualMachine::StackPopFloat(float* pFloat) {
    if (m_cStack.m_nStackPointer <= 0) {
        return 0;
    }
    int nTop = m_cStack.m_nStackPointer - 1;
    if (m_cStack.m_pchStackTypes[nTop] != 4) {
        return 0;
    }
    *pFloat = *((float*)&m_cStack.m_pStackNodes[nTop]);
    m_cStack.ModifyStackPointer(nTop);
    return 1;
}

int CVirtualMachine::StackPopVector(Vector3* pVector) {
    float fTemp;
    int nRet = StackPopFloat(&fTemp);
    if (nRet == 1) {
        pVector->z = fTemp;
        nRet = StackPopFloat(&fTemp);
        if (nRet == 1) {
            pVector->y = fTemp;
            nRet = StackPopFloat(&fTemp);
            if (nRet == 1) {
                pVector->x = fTemp;
            }
        }
    }
    return nRet;
}
