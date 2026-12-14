// Function: je_game_00666800
// Address:  0x00666800 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:59.525Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666800
/*
 * Notes:
 * CSoundChannelB::~CSoundChannelB is a destructor in the audio/sound engine that releases the heap-allocated buffer pointer stored at offset +0x47c.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CSoundChannelB object being destroyed.
 * - this+0x47c (m_pBuffer): pointer to a dynamically allocated buffer freed via scalar operator delete (0x6b2306).
 * 
 * Algorithm and side effects:
 * Loads m_pBuffer from [ecx+0x47c] into eax, pushes it onto the stack, calls operator delete, cleans up the 4-byte stack argument via pop ecx, and returns. Safe when m_pBuffer is NULL.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to five instructions (mov eax,[ecx+0x47c]; push eax; call operator delete; pop ecx; ret), totaling 14 bytes.
 */

struct CSoundChannelB {
    unsigned char m_pad00[0x47c];
    char* m_pBuffer;

    ~CSoundChannelB();
};

CSoundChannelB::~CSoundChannelB() {
    delete m_pBuffer;
}
