// Function: je_game_00666830
// Address:  0x00666830 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:06:26.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666830
/*
 * Notes:
 * CGameBufferOwner::~CGameBufferOwner is a compact __thiscall destructor (BioWare Aurora game logic subsystem, VA 0x00666830, 11 bytes) that releases a heap-allocated byte/data buffer owned at member offset +0x54.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to the owning object containing an owned heap pointer m_pData at byte offset +0x54.
 * - No stack parameters; void return.
 * 
 * Algorithm & Side Effects:
 * Loads the pointer stored at [this + 0x54] into EAX, pushes it onto the stack, and invokes CRT operator delete (0x006b2306, which jumps directly to free at 0x006b450d). Because operator delete / free safely ignores NULL pointers, no explicit null check is emitted. The member field itself is not zeroed because the object is undergoing destruction.
 * 
 * Edge Cases & Compiler Codegen:
 * Under MSVC 7.1 /O2, cleaning up the single 4-byte __cdecl argument after `call operator delete` is encoded as a 1-byte `pop ecx` instruction rather than the 3-byte `add esp, 4`, yielding an exact 5-instruction / 11-byte sequence (`mov eax, [ecx+0x54]; push eax; call rel32; pop ecx; ret`) with zero stack frame overhead.
 */

class CGameBufferOwner {
public:
    unsigned char m_pad00[0x54];
    unsigned char* m_pData;

    ~CGameBufferOwner();
};

CGameBufferOwner::~CGameBufferOwner() {
    delete[] m_pData;
}
