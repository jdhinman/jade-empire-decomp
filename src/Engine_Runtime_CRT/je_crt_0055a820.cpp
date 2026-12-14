// Function: je_crt_0055a820
// Address:  0x0055a820 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:49.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055a820
/*
 * Notes:
 * CGuiArrayOwner::~CGuiArrayOwner (0x0055a820, 15 B) is a destructor (or release method) for a container holding a heap-allocated buffer pointer at offset +0x08, freeing the buffer via operator delete (0x006b2306) if non-null.
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiArrayOwner instance (typical CExoArrayList layout with m_nCount at +0x00, m_nAlloc at +0x04, and m_pBuffer at +0x08).
 * - No stack parameters; returns void.
 * 
 * Behavior & Invariants:
 * 1. Loads m_pBuffer from [ecx+0x08] and checks for null.
 * 2. If non-null, passes m_pBuffer to operator delete (0x006b2306) and cleans the 4-byte __cdecl argument via pop ecx.
 * 3. Does not zero m_pBuffer because the object is being destroyed.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 7-instruction __thiscall destructor (mov eax,[ecx+8]; test eax,eax; je; push eax; call; pop ecx; ret) in 15 bytes.
 */

struct CGuiArrayOwner {
    unsigned char m_pad00[0x08];
    void* m_pBuffer;

    ~CGuiArrayOwner();
};

CGuiArrayOwner::~CGuiArrayOwner() {
    if (m_pBuffer != 0) {
        delete m_pBuffer;
    }
}
