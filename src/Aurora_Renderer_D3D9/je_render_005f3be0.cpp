// Function: je_render_005f3be0
// Address:  0x005f3be0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:11:27.423Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3be0
/*
 * Notes:
 * BioWare Aurora D3D9 renderer dynamic array destructor (Aurora_Renderer_D3D9.cpp, VA 0x005f3be0, 38 bytes): `CAuroraShaderEntryList::~CAuroraShaderEntryList()`, a `__thiscall` destructor for a `CExoArrayList`-style container holding heap-allocated 24-byte (`0x18`) elements with a non-trivial destructor.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraShaderEntryList`.
 * - `CAuroraShaderEntry* m_pElements` (`this+0x00`): nullable pointer to a `new[]`-allocated array of `0x18`-byte `CAuroraShaderEntry` objects, preceded by MSVC's 4-byte array-count cookie at `[m_pElements - 4]`.
 * 
 * Algorithm & Side Effects:
 * - If `m_pElements` is null, returns immediately with no side effects.
 * - Otherwise reads the element count cookie from `[m_pElements - 4]`, runs `~CAuroraShaderEntry()` (VA 0x005e5400) in reverse order across all elements via CRT `__ehvec_dtor` (VA 0x006b2816), and frees the underlying heap allocation at `m_pElements - 4` via `operator delete` (VA 0x006b2306).
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Shrink-wraps `push esi` / `pop esi` inside the non-null branch, saving `lea esi, [eax-4]` across `__ehvec_dtor(eax, 0x18, count, &~CAuroraShaderEntry)` before forwarding `esi` to `operator delete` and cleaning the single stack argument (`add esp, 4`).
 */

struct CAuroraShaderEntry {
    unsigned char m_data[0x18];
    ~CAuroraShaderEntry();
};

class CAuroraShaderEntryList {
public:
    CAuroraShaderEntry* m_pElements;

    ~CAuroraShaderEntryList();
};

CAuroraShaderEntryList::~CAuroraShaderEntryList() {
    if (m_pElements != 0) {
        delete[] m_pElements;
    }
}
