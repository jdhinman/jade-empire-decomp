// Function: je_res_006579e0
// Address:  0x006579e0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:47.416Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006579e0
/*
 * Notes:
 * Subsystem & Role:
 * Resource/2DA reader convenience wrapper CResManager::ReadLocalizedField in Resource_Scripting.cpp. Forwards a struct pointer and output buffer pointer to the core 6-argument reader ReadFieldInternal (0x00656D00) with fixed type 3, subtype 0, flags 0, and required flag 1.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResManager* instance preserved into the inner call.
 * - pStruct ([esp+0x04]): void* source structure handle.
 * - pOut ([esp+0x08]): void* destination buffer pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes constant arguments (1, 0, pOut, 0, 3, pStruct) in right-to-left order.
 * 2. Invokes ReadFieldInternal on this and returns its integer status code (ret 0x8).
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 __thiscall forwarding wrapper with zero stack delta.
 */

class CResManager {
public:
    int ReadFieldInternal(void* pStruct, int nType, int nSubType, void* pOut, int nFlags, int bRequired);
    int ReadLocalizedField(void* pStruct, void* pOut);
};

int CResManager::ReadLocalizedField(void* pStruct, void* pOut) {
    return ReadFieldInternal(pStruct, 3, 0, pOut, 0, 1);
}
