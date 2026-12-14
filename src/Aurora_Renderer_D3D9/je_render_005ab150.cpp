// Function: je_render_005ab150
// Address:  0x005ab150 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:10:19.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab150
/*
 * Notes:
 * BioWare Aurora D3D9 renderer dynamic array destructor (Aurora_Renderer_D3D9.cpp, VA 0x005ab150, 38 bytes): `CAuroraTextureEntryList::~CAuroraTextureEntryList()`, a `__thiscall` destructor for a `CExoArrayList`-style container holding heap-allocated 28-byte (`0x1c`) elements with a non-trivial destructor.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraTextureEntryList`.
 * - `CAuroraTextureEntry* m_pElements` (`this+0x00`): nullable pointer to a `new[]`-allocated array of `0x1c`-byte `CAuroraTextureEntry` objects, preceded by MSVC's 4-byte array-count cookie at `[m_pElements - 4]`.
 * 
 * Algorithm & Side Effects:
 * - If `m_pElements` is null, returns immediately without modifying state.
 * - Otherwise reads the element count cookie at `[m_pElements - 4]`, invokes `~CAuroraTextureEntry()` (VA 0x0059cf40) for every element via CRT `__ehvec_dtor` (VA 0x006b2816), and releases the raw heap block starting at `m_pElements - 4` through `operator delete` (VA 0x006b2306).
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Shrink-wraps `push esi` / `pop esi` inside the non-null path, saving `lea esi, [eax-4]` across the `__ehvec_dtor(eax, 0x1c, count, &~CAuroraTextureEntry)` call and forwarding `esi` directly to `operator delete`.
 */

struct CAuroraTextureEntry {
    unsigned char m_data[0x1c];
    ~CAuroraTextureEntry();
};

class CAuroraTextureEntryList {
public:
    CAuroraTextureEntry* m_pElements;

    ~CAuroraTextureEntryList();
};

CAuroraTextureEntryList::~CAuroraTextureEntryList() {
    if (m_pElements != 0) {
        delete[] m_pElements;
    }
}
