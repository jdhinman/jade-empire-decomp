// Function: je_res_00657a00
// Address:  0x00657a00 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:11.140Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657a00
/*
 * Notes:
 * Resource_Scripting.cpp __thiscall method (VA 0x00657a00, 84 bytes, ret 0x10) on CResourceScripting. It queries the resource state for nHandle via je_res_006555b0(nHandle). If the returned state is not 3, it forwards the request to je_res_00656d00(nHandle, 4, nFlag, 0, nArg2, nArg3) and returns its 32-bit status code. If the state equals 3 and nFlag is 0, it looks up the ResourceEntry via je_res_00655510(nHandle) and, when non-null, increments the 32-bit reference count at offset +0x8 (emitted as add DWORD PTR [eax+0x8], 0x1 under MSVC 2003 /G7 tuning) before returning 1. Defining a C++ class member function yields the implicit __thiscall ABI (this in ecx saved to esi, callee cleans 4 stack arguments). Writing the != 3 early return first preserves exact basic-block layout, branch polarity (je L23), and epilogue scheduling (mov eax, 1 between pop edi and pop esi). Edge cases: if state == 3 and nFlag != 0, or if je_res_00655510 returns NULL, no dereference occurs and the function safely returns 1.
 */

#include "je_common.h"

struct ResourceEntry {
    uint32_t m_nField00;
    uint32_t m_nField04;
    int32_t m_nRefCount;
};

class CResourceScripting {
public:
    int32_t GetResourceState(uint32_t nHandle);
    ResourceEntry *FindResourceEntry(uint32_t nHandle);
    int32_t ExecuteCommand(uint32_t nHandle, int32_t nOpcode, uint32_t nArg1, uint32_t nZero, uint32_t nArg2, uint32_t nArg3);

    int32_t sub_00657a00(uint32_t nHandle, uint32_t nFlag, uint32_t nArg2, uint32_t nArg3);
};

int32_t CResourceScripting::sub_00657a00(uint32_t nHandle, uint32_t nFlag, uint32_t nArg2, uint32_t nArg3) {
    if (GetResourceState(nHandle) != 3) {
        return ExecuteCommand(nHandle, 4, nFlag, 0, nArg2, nArg3);
    }
    if (nFlag == 0) {
        ResourceEntry *pEntry = FindResourceEntry(nHandle);
        if (pEntry != 0) {
            ++pEntry->m_nRefCount;
        }
    }
    return 1;
}
