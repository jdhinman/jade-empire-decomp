// Function: je_crt_006df790
// Address:  0x006df790 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:40:22.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df790
/*
 * Notes:
 * Role & Subsystem:
 * Static/global array initializer (InitializeDefaultResRefs) in the BioWare Aurora engine runtime startup subsystem (Engine_Runtime_CRT.cpp). Iterates over a fixed global array of 8 CResRef entries located at 0x76c9f8 (128 bytes total, stride 0x10) and initializes each element by calling CResRef::CResRef (0x654d20).
 * 
 * Parameters & Struct Context:
 * - No parameters (free function operating on global static array g_aDefaultResRefs[8] at 0x76c9f8).
 * - CGameResRef (CResRef): 16-byte (0x10) Aurora resource reference string structure whose default constructor / reset method at 0x654d20 clears its 16-byte buffer.
 * 
 * Algorithm & Side Effects:
 * Walks 8 consecutive 16-byte CResRef slots starting at 0x76c9f8, passing each element's address in ECX to 0x654d20 until all 8 entries have been initialized. Typically invoked once during CRT dynamic initialization (.CRT$XCU) before main/WinMain.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /G7) loads the base address into ESI and countdown 8 into EDI, aligns the loop head with 4-byte lea esp,[esp+0x0], calls 0x654d20 with ECX = ESI, advances ESI by 0x10 (sizeof(CResRef)), and decrements EDI via sub edi,1 / jne until zero.
 */

class CGameResRef {
public:
    char m_resRef[16];

    void Reset();
};

extern CGameResRef g_aDefaultResRefs[8];

void InitializeDefaultResRefs() {
    CGameResRef* p = g_aDefaultResRefs;
    int nCount = 8;
    do {
        p->Reset();
        ++p;
    } while (--nCount != 0);
}
