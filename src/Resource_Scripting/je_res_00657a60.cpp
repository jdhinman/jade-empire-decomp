// Function: je_res_00657a60
// Address:  0x00657a60 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:18:08.076Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657a60
/*
 * Notes:
 * CExoResourceLoader::LoadResourceSync (0x00657a60, Resource_Scripting.cpp) is a convenience wrapper around the 6-parameter resource loading routine at 0x00656d00, supplying default synchronous-load flags for callers that only pass a resource identifier.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CExoResourceLoader* (ECX); takes a single stack parameter pName (const char* / resource key, ret 0x4) and propagates the int return value from 0x00656d00 in EAX. Called from gameplay initialization at 0x00409010.
 * 
 * Algorithm and Side Effects:
 * 1. Reads pName from [esp+0x4] into EAX while preserving this in ECX.
 * 2. Pushes the five fixed default arguments in right-to-left order: bSync = 1, nLength = 0, nOffset = 0, nFlags = 0, nPriority = 1, followed by pName.
 * 3. Invokes LoadResourceInternal (0x00656d00) on the same this pointer and returns its status code.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits a frameless 9-instruction thunk (23 bytes) using compact 2-byte push imm8 encodings for all five constant parameters and a direct __thiscall call followed by ret 0x4.
 */

#include "je_common.h"

class CExoResourceLoader {
public:
    int LoadResourceInternal(const char* pName, int nPriority, int nFlags, int nOffset, int nLength, int bSync);
    int LoadResourceSync(const char* pName);
};

int CExoResourceLoader::LoadResourceSync(const char* pName) {
    return LoadResourceInternal(pName, 1, 0, 0, 0, 1);
}
