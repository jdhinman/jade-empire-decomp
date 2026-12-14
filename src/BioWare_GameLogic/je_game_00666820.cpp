// Function: je_game_00666820
// Address:  0x00666820 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:54:01.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666820
/*
 * Notes:
 * CSoundChannelD::~CSoundChannelD is a destructor in the audio/sound engine that releases the heap-allocated buffer pointer stored at offset +0x16c.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CSoundChannelD object being destroyed.
 * - this+0x16c (m_pBuffer): pointer to a dynamically allocated buffer freed via scalar operator delete (0x6b2306).
 * 
 * Algorithm and side effects:
 * Loads m_pBuffer from [ecx+0x16c] into eax, pushes it onto the stack, calls operator delete, cleans up the 4-byte stack argument via pop ecx, and returns. Safe when m_pBuffer is NULL.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to five instructions (mov eax,[ecx+0x16c]; push eax; call operator delete; pop ecx; ret), totaling 14 bytes.
 */

struct CSoundChannelD {
    unsigned char m_pad00[0x16c];
    char* m_pBuffer;

    ~CSoundChannelD();
};

CSoundChannelD::~CSoundChannelD() {
    delete m_pBuffer;
}
