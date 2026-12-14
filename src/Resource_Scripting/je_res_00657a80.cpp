// Function: je_res_00657a80
// Address:  0x00657a80 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:18:53.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657a80
/*
 * Notes:
 * CExoResourceLoader::LoadResourceHighPriority (0x00657a80, Resource_Scripting.cpp) is the sibling convenience wrapper to 0x00657a60, forwarding a resource identifier to the 6-argument loader at 0x00656d00 with priority/mode parameter set to 2.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CExoResourceLoader* (ECX); takes a single stack parameter pName (const char* / resource key, ret 0x4) and returns the int status code from 0x00656d00 in EAX.
 * 
 * Algorithm and Side Effects:
 * 1. Loads pName from [esp+0x4] into EAX while preserving the this pointer in ECX.
 * 2. Pushes the five fixed arguments in right-to-left order: bSync = 1, nLength = 0, nOffset = 0, nFlags = 0, nPriority = 2, followed by pName.
 * 3. Invokes LoadResourceInternal (0x00656d00) and returns its result directly.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits a frameless 9-instruction thunk (23 bytes) using 2-byte push imm8 encodings for all five constant parameters and a direct __thiscall call followed by ret 0x4.
 */

#include "je_common.h"

class CExoResourceLoader {
public:
    int LoadResourceInternal(const char* pName, int nPriority, int nFlags, int nOffset, int nLength, int bSync);
    int LoadResourceHighPriority(const char* pName);
};

int CExoResourceLoader::LoadResourceHighPriority(const char* pName) {
    return LoadResourceInternal(pName, 2, 0, 0, 0, 1);
}
