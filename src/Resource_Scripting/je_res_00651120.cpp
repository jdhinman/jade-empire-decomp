// Function: je_res_00651120
// Address:  0x00651120 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:50.923Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651120
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine GFF accessor CResGFF::GetTopLevelStruct in Resource_Scripting.cpp. Initializes the caller-supplied CResStruct handle to refer to the root GFF structure (index 0), returning 1 on success or 0 if pStruct is NULL.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResGFF* resource instance (unused; root struct is always index 0).
 * - pStruct ([esp+0x04]): CResStruct* output handle whose m_nStructIndex (+0x00) is set to 0.
 * 
 * Algorithm & Side Effects:
 * 1. Loads pStruct into EAX and tests for NULL; if NULL, returns 0 immediately (EAX is already 0!).
 * 2. Sets pStruct->m_nStructIndex = 0 and returns 1 (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 recognizes that EAX is already zero on the NULL branch, eliminating xor eax, eax and emitting ret 0x4 directly across all 7 instructions.
 */

struct CResStruct {
    uint32_t m_nStructIndex;
};

class CResGFF {
public:
    int GetTopLevelStruct(CResStruct* pStruct);
};

int CResGFF::GetTopLevelStruct(CResStruct* pStruct) {
    if (pStruct == 0) {
        return 0;
    }
    pStruct->m_nStructIndex = 0;
    return 1;
}
