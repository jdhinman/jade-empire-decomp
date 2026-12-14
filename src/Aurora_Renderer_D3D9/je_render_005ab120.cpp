// Function: je_render_005ab120
// Address:  0x005ab120 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:10:18.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab120
/*
 * Notes:
 * BioWare Aurora D3D9 renderer dynamic array destructor (Aurora_Renderer_D3D9.cpp, VA 0x005ab120, 38 bytes): `CAuroraMeshEntryList::~CAuroraMeshEntryList()`, a `__thiscall` destructor for a `CExoArrayList`-style container holding heap-allocated 32-byte (`0x20`) elements with a non-trivial destructor.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraMeshEntryList`.
 * - `CAuroraMeshEntry* m_pElements` (`this+0x00`): nullable pointer to a `new[]`-allocated array of `0x20`-byte `CAuroraMeshEntry` objects; the 4-byte element-count cookie sits immediately before the array at `[m_pElements - 4]`.
 * 
 * Algorithm & Side Effects:
 * - Checks if `m_pElements` is non-null; if null, returns immediately with no side effects.
 * - Otherwise reads the array element count from `[m_pElements - 4]`, runs `~CAuroraMeshEntry()` (VA 0x0059ce80) in reverse order across all elements via CRT `__ehvec_dtor` (VA 0x006b2816), and frees the base allocation at `m_pElements - 4` via `operator delete` (VA 0x006b2306).
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Shrink-wraps `push esi` / `pop esi` inside the non-null branch so `esi` holds the base allocation pointer (`lea esi, [eax-4]`) across `__ehvec_dtor(eax, 0x20, count, &~CAuroraMeshEntry)` before passing `esi` to `operator delete`.
 */

struct CAuroraMeshEntry {
    unsigned char m_data[0x20];
    ~CAuroraMeshEntry();
};

class CAuroraMeshEntryList {
public:
    CAuroraMeshEntry* m_pElements;

    ~CAuroraMeshEntryList();
};

CAuroraMeshEntryList::~CAuroraMeshEntryList() {
    if (m_pElements != 0) {
        delete[] m_pElements;
    }
}
