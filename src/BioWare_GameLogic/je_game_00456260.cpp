// Function: je_game_00456260
// Address:  0x00456260 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:54:09.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00456260
/*
 * Notes:
 * Conditional GFF float serialization helper CResGFF::WriteFieldFLOATDefault in the BioWare Aurora Engine (BioWare_GameLogic / GFF serialization subsystem). Omits writing a GFF_FLOAT (type 8) field when its value equals the supplied default, reducing saved game and blueprint GFF file sizes.
 * 
 * Parameters & Calling Convention:
 * Uses __thiscall (CResGFF* this passed through untouched in ECX, callee cleans 16 bytes via ret 0x10):
 * - [esp+0x04]: CResStruct* pStruct - target GFF struct node.
 * - [esp+0x08]: float fValue - floating-point value to serialize.
 * - [esp+0x0c]: char* szFieldID - GFF field label string.
 * - [esp+0x10]: float fDefaultValue - default value that suppresses serialization.
 * Returns int (BOOL): 1 on skip or successful write, 0 if the underlying WriteFieldFLOAT call fails.
 * 
 * Algorithm & Edge Cases:
 * Compares fValue == fDefaultValue using x87 fucompp + fnstsw ax + test ah, 0x44 + jp. If equal (ordered and equal, so parity is even), immediately returns 1 without modifying the GFF structure. Otherwise forwards (pStruct, fValue, szFieldID) to CResGFF::WriteFieldFLOAT (0x00652710), preserving ECX as this. Because NaN sets the parity/unordered flag (C2=1), NaN values take the jp branch and are forwarded to WriteFieldFLOAT.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, the float argument is reloaded as a 32-bit GPR (mov edx, [esp+0x8]) and pushed directly rather than routed through the x87 stack, and ECX is never clobbered so it passes straight through to WriteFieldFLOAT.
 */

struct CResStruct;

class CResGFF {
public:
    int WriteFieldFLOAT(CResStruct* pStruct, float fValue, char* szFieldID);
    int WriteFieldFLOATDefault(CResStruct* pStruct, float fValue, char* szFieldID, float fDefaultValue);
};

int CResGFF::WriteFieldFLOATDefault(CResStruct* pStruct, float fValue, char* szFieldID, float fDefaultValue) {
    if (fValue == fDefaultValue) {
        return 1;
    }
    return WriteFieldFLOAT(pStruct, fValue, szFieldID);
}
