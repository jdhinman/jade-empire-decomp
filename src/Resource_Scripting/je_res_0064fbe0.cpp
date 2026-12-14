// Function: je_res_0064fbe0
// Address:  0x0064fbe0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:00:15.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fbe0
/*
 * Notes:
 * CResourceStreamState::ResetReadState (0x0064fbe0, 17 B) in Resource_Scripting.cpp clears three contiguous 32-bit resource tracking fields on the object and returns 1 (success).
 * 
 * Parameters & Layout:
 * - this (ecx): CResourceStreamState instance with m_nReadOffset (+0x28), m_nReadLength (+0x2c), and m_nReadFlags (+0x30).
 * 
 * Behavior & Invariants:
 * 1. Sets m_nReadOffset (+0x28), m_nReadLength (+0x2c), and m_nReadFlags (+0x30) to 0.
 * 2. Unconditionally returns 1 (true) in eax to indicate successful reset/initialization to the caller.
 * 3. Leaves all preceding fields (+0x00..+0x27) untouched.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 zeroes eax once via xor eax,eax, stores it across the three sequential dword offsets [ecx+0x28..0x30], and loads mov eax,1 before ret with no stack frame or saved registers.
 */

struct CResourceStreamState {
    unsigned char m_pad00[0x28];
    unsigned int m_nReadOffset;
    unsigned int m_nReadLength;
    unsigned int m_nReadFlags;

    int ResetReadState();
};

int CResourceStreamState::ResetReadState() {
    m_nReadOffset = 0;
    m_nReadLength = 0;
    m_nReadFlags = 0;
    return 1;
}
