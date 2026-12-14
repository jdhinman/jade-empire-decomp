// Function: je_render_005ab1b0
// Address:  0x005ab1b0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:10:21.995Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab1b0
/*
 * Notes:
 * BioWare Aurora D3D9 renderer dynamic array destructor (Aurora_Renderer_D3D9.cpp, VA 0x005ab1b0, 38 bytes): `CAuroraIndexEntryList::~CAuroraIndexEntryList()`, a `__thiscall` destructor for a `CExoArrayList`-style container holding heap-allocated 12-byte (`0x0c`) elements with a non-trivial destructor.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraIndexEntryList`.
 * - `CAuroraIndexEntry* m_pElements` (`this+0x00`): nullable pointer to a `new[]`-allocated array of `0x0c`-byte `CAuroraIndexEntry` objects, preceded by MSVC's 4-byte array-count cookie at `[m_pElements - 4]`.
 * 
 * Algorithm & Side Effects:
 * - If `m_pElements` is null, returns immediately with no side effects.
 * - Otherwise loads the element count cookie from `[m_pElements - 4]`, runs `~CAuroraIndexEntry()` (VA 0x005a1a50) across all elements via CRT `__ehvec_dtor` (VA 0x006b2816), and frees the underlying allocation at `m_pElements - 4` via `operator delete` (VA 0x006b2306).
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Shrink-wraps `push esi` / `pop esi` inside the non-null branch, preserving `lea esi, [eax-4]` across `__ehvec_dtor(eax, 0x0c, count, &~CAuroraIndexEntry)` before calling `operator delete(esi)` and cleaning the single stack argument (`add esp, 4`).
 */

struct CAuroraIndexEntry {
    unsigned char m_data[0x0c];
    ~CAuroraIndexEntry();
};

class CAuroraIndexEntryList {
public:
    CAuroraIndexEntry* m_pElements;

    ~CAuroraIndexEntryList();
};

CAuroraIndexEntryList::~CAuroraIndexEntryList() {
    if (m_pElements != 0) {
        delete[] m_pElements;
    }
}
