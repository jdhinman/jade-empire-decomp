// Function: je_crt_00526970
// Address:  0x00526970 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:39:06.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526970
/*
 * Notes:
 * Constructs a GUI border/frame style descriptor from three texture resource names (`CResRef`), alignment/style/width/priority integers, and an RGB tint color.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI styling/border subsystem (`CGuiBorderDescriptor::CGuiBorderDescriptor`). Default-constructs its color vector and three embedded 16-byte `CResRef` texture references, assigns the three resource names, and populates bitfield flags and scalar style attributes.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiBorderDescriptor*` (0x58 bytes):
 *   - `+0x00`: `int m_nStyleId`
 *   - `+0x04`: `int m_nPriority`
 *   - `+0x08`: `int m_nLayer` (`0`)
 *   - `+0x0c`: `int m_nBorderWidth`
 *   - `+0x10..+0x18`: `SGuiColor3 m_vColor`
 *   - `+0x1c`: packed bitfield word (bits 0–1 `m_nAlignMode`, bit 2 cleared, bits 3–4 cleared, bits 5–6 set to `1`)
 *   - `+0x20`, `+0x30`, `+0x40`: three 16-byte `CResRef` members (`m_resCorner`, `m_resEdge`, `m_resFill`)
 *   - `+0x50`, `+0x54`: zero-initialized reserved integers.
 * - Eight parameters (`ret 0x20`): `szCorner`, `szEdge`, `szFill`, `nAlignMode`, `nStyleId`, `nBorderWidth`, `vColor`, `nPriority`.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs `m_vColor` (zeroed) and the three `CResRef` members (`0x654d20`).
 * 2. Assigns each `CResRef` from its string argument via `CResRef::operator=(const char*)` (`0x655020`).
 * 3. Writes `m_nStyleId`, bitfields (`m_nAlignMode`, cleared bits 2–4, set bits 5–6), `m_nBorderWidth`, `m_vColor`, `m_nPriority`, and zeroes `+0x08`, `+0x50`, `+0x54`. Returns `this`.
 * 
 * Edge Cases & Invariants:
 * - Straight-line constructor with zero branches; `m_nAlignMode` is masked to 2 bits (`& 3`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a single 16-byte stack temporary (`sub esp, 0x10`) reused across all three `CResRef::operator=` return values, and interleaving `m_nBorderWidth` between `m_nAlignMode` and `m_bUnused2 = 0` matches the exact `eax/edx/ecx` register assignment and dual `[esi+0x1c]` bitfield updates.
 */

struct SGuiColor3 {
    float r;
    float g;
    float b;

    SGuiColor3() : r(0.0f), g(0.0f), b(0.0f) {}
};

class CResRefStub {
public:
    unsigned int m_aWords[4];

    CResRefStub();
    CResRefStub operator=(const char* szName);
};

class CGuiBorderDescriptor {
public:
    int m_nStyleId;
    int m_nPriority;
    int m_nLayer;
    int m_nBorderWidth;
    SGuiColor3 m_vColor;
    unsigned int m_nAlignMode : 2;
    unsigned int m_bUnused2 : 1;
    unsigned int m_bUnused3 : 1;
    unsigned int m_bUnused4 : 1;
    unsigned int m_bEnableFill : 1;
    unsigned int m_bEnableEdge : 1;
    CResRefStub m_resCorner;
    CResRefStub m_resEdge;
    CResRefStub m_resFill;
    int m_nReserved50;
    int m_nReserved54;

    CGuiBorderDescriptor(
        const char* szCorner,
        const char* szEdge,
        const char* szFill,
        unsigned int nAlignMode,
        int nStyleId,
        int nBorderWidth,
        const SGuiColor3& vColor,
        int nPriority);
};

CGuiBorderDescriptor::CGuiBorderDescriptor(
    const char* szCorner,
    const char* szEdge,
    const char* szFill,
    unsigned int nAlignMode,
    int nStyleId,
    int nBorderWidth,
    const SGuiColor3& vColor,
    int nPriority)
    : m_vColor(), m_resCorner(), m_resEdge(), m_resFill() {
    m_resCorner = szCorner;
    m_resEdge = szEdge;
    m_resFill = szFill;
    m_nStyleId = nStyleId;
    m_nAlignMode = nAlignMode;
    m_nBorderWidth = nBorderWidth;
    m_bUnused2 = 0;
    m_vColor = vColor;
    m_nReserved50 = 0;
    m_nLayer = 0;
    m_nPriority = nPriority;
    m_nReserved54 = 0;
    m_bUnused3 = 0;
    m_bUnused4 = 0;
    m_bEnableFill = 1;
    m_bEnableEdge = 1;
}
