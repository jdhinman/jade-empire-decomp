// Function: je_game_00666840
// Address:  0x00666840 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:08:16.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00666840
/*
 * Notes:
 * CSoundStreamBuffer::ReleaseDataBuffer (0x00666840, 14 B) frees the heap-allocated data buffer owned by a game/stream object.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine runtime object cleanup routines. Provides a thin member wrapper around the CRT deallocator (`free` / `operator delete` at 0x006b2306) to release an owned heap buffer during teardown or reset.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): pointer to the owning object instance.
 * - `this + 0xa8` (`m_pDataBuffer`): `void*` pointer to the heap allocation to be freed.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pDataBuffer` from `[ecx + 0xa8]`.
 * 2. Calls the cdecl deallocator with the buffer pointer and cleans the 4-byte argument slot from the stack (`pop ecx`).
 * 3. Does not null out `m_pDataBuffer` after freeing; callers must either destroy the object immediately or reassign the pointer to avoid a dangling reference.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a compact 5-instruction `__thiscall` body using `pop ecx` for 4-byte `__cdecl` stack cleanup instead of `add esp, 4`, with no frame pointer or callee-saved register spills.
 */

extern "C" void FreeMemory(void* pBlock);

class CSoundStreamBuffer {
public:
    unsigned char m_pad00[0xa8];
    void* m_pDataBuffer;

    void ReleaseDataBuffer();
};

void CSoundStreamBuffer::ReleaseDataBuffer() {
    FreeMemory(m_pDataBuffer);
}
