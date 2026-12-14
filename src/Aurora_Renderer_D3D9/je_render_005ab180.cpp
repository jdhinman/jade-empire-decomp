// Function: je_render_005ab180
// Address:  0x005ab180 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:10:20.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab180
/*
 * Notes:
 * BioWare Aurora D3D9 renderer dynamic array destructor (Aurora_Renderer_D3D9.cpp, VA 0x005ab180, 38 bytes): `CAuroraMaterialEntryList::~CAuroraMaterialEntryList()`, a `__thiscall` destructor for a `CExoArrayList`-style container holding heap-allocated 52-byte (`0x34`) elements with a non-trivial destructor.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraMaterialEntryList`.
 * - `CAuroraMaterialEntry* m_pElements` (`this+0x00`): nullable pointer to a `new[]`-allocated array of `0x34`-byte `CAuroraMaterialEntry` objects, preceded by MSVC's 4-byte array-count cookie at `[m_pElements - 4]`.
 * 
 * Algorithm & Side Effects:
 * - If `m_pElements` is null, returns immediately with no side effects.
 * - Otherwise reads the element count cookie from `[m_pElements - 4]`, destroys each element in reverse order via CRT `__ehvec_dtor` (VA 0x006b2816) using `~CAuroraMaterialEntry()` (VA 0x006293c0), and frees the base heap block at `m_pElements - 4` via `operator delete` (VA 0x006b2306).
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Emits the standard MSVC 7.1 `delete[]` sequence with shrink-wrapped `esi` (`lea esi, [eax-4]`), pushing the element destructor, count, element stride `0x34`, and array base pointer to `__ehvec_dtor` before calling `operator delete(esi)`.
 */

struct CAuroraMaterialEntry {
    unsigned char m_data[0x34];
    ~CAuroraMaterialEntry();
};

class CAuroraMaterialEntryList {
public:
    CAuroraMaterialEntry* m_pElements;

    ~CAuroraMaterialEntryList();
};

CAuroraMaterialEntryList::~CAuroraMaterialEntryList() {
    if (m_pElements != 0) {
        delete[] m_pElements;
    }
}
