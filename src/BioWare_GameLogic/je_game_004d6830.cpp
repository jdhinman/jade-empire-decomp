// Function: je_game_004d6830
// Address:  0x004d6830 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:50.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d6830
/*
 * Notes:
 * CGameBufferOwner::~CGameBufferOwner (0x004d6830, 15 B) in BioWare_GameLogic.cpp is a destructor that frees the heap-allocated buffer pointer stored at offset +0x10 via operator delete (0x006b2306) if non-null.
 * 
 * Parameters & Layout:
 * - this (ecx): CGameBufferOwner instance storing void* m_pBuffer at offset +0x10.
 * - No stack parameters; returns void.
 * 
 * Behavior & Invariants:
 * 1. Loads m_pBuffer from [ecx+0x10] and tests against null.
 * 2. If non-null, invokes operator delete (0x006b2306) on m_pBuffer and cleans the single __cdecl argument with pop ecx.
 * 3. Safe to call when m_pBuffer is already null; leaves fields unzeroed during teardown.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 7-instruction __thiscall destructor (mov eax,[ecx+0x10]; test eax,eax; je; push eax; call; pop ecx; ret) in 15 bytes.
 */

struct CGameBufferOwner {
    unsigned char m_pad00[0x10];
    void* m_pBuffer;

    ~CGameBufferOwner();
};

CGameBufferOwner::~CGameBufferOwner() {
    if (m_pBuffer != 0) {
        delete m_pBuffer;
    }
}
