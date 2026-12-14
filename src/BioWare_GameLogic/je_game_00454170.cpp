// Function: je_game_00454170
// Address:  0x00454170 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:24.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00454170
/*
 * Notes:
 * Subsystem & Role:
 * Heap buffer release helper CPathBuffer::ReleaseData in BioWare_GameLogic.cpp. Checks whether the owned buffer pointer at offset +0x04 is non-null; if present, frees it via CRT operator delete (0x006B2306) and clears m_pBuffer to NULL.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPathBuffer* with void* m_pBuffer at +0x04.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and tests m_pBuffer (+0x04) for NULL.
 * 2. If non-null, calls operator delete(m_pBuffer), cleans 4 bytes (add esp, 4), and sets m_pBuffer = NULL.
 * 
 * Compiler Codegen Notes:
 * Matches all 11 instructions of the MSVC 7.1 /O2 guarded delete-and-null helper cleanly with zero stack delta.
 */

class CPathBuffer {
public:
    unsigned char m_pad00[0x4];
    void* m_pBuffer;

    void ReleaseData();
};

void CPathBuffer::ReleaseData() {
    if (m_pBuffer != 0) {
        delete m_pBuffer;
        m_pBuffer = 0;
    }
}
