// Function: je_crt_00478e80
// Address:  0x00478e80 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:15:07.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478e80
/*
 * Notes:
 * BioWare Aurora Engine container destructor (Engine_Runtime_CRT.cpp, VA 0x00478e80, 39 bytes): `CRenderSpanOwner::~CRenderSpanOwner()`, a `__thiscall` destructor that releases a `new[]`-allocated array of 12-byte (`0x0c`) non-trivial elements stored at offset `+0x08`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CRenderSpanOwner`.
 * - `CRenderSpanEntry* m_pEntries` (`this+0x08`): nullable pointer to a `new[]`-allocated array of `0x0c`-byte `CRenderSpanEntry` objects, preceded by MSVC's 4-byte array-count cookie at `[m_pEntries - 4]`.
 * 
 * Algorithm & Side Effects:
 * - Checks whether `m_pEntries` is non-null; if null, returns immediately with no side effects.
 * - Otherwise reads the element count from `[m_pEntries - 4]`, runs `~CRenderSpanEntry()` (VA 0x005a1a50) in reverse order across all elements via CRT `__ehvec_dtor` (VA 0x006b2816), and frees the base allocation at `m_pEntries - 4` via `operator delete` (VA 0x006b2306).
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Loads `m_pEntries` from `[ecx+0x8]`, tests for null, and shrink-wraps `push esi` / `pop esi` inside the non-null branch (`lea esi, [eax-4]`) so `esi` survives `__ehvec_dtor(eax, 0x0c, count, &~CRenderSpanEntry)` before calling `operator delete(esi)`.
 */

struct CRenderSpanEntry {
    unsigned char m_data[0x0c];
    ~CRenderSpanEntry();
};

class CRenderSpanOwner {
public:
    unsigned char m_pad00[0x08];
    CRenderSpanEntry* m_pEntries;

    ~CRenderSpanOwner();
};

CRenderSpanOwner::~CRenderSpanOwner() {
    if (m_pEntries != 0) {
        delete[] m_pEntries;
    }
}
