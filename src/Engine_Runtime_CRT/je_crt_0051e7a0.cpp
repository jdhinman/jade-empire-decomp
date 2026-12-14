// Function: je_crt_0051e7a0
// Address:  0x0051e7a0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:19.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e7a0
/*
 * Notes:
 * Subsystem & Role:
 * Virtual bounds/extent setter (`CGuiObject::SetExtent`, from `cgui.cpp`, referenced across GUI control vtables `0x006f6a6c..0x006f7d78`) in `Engine_Runtime_CRT.cpp` that copies a 16-byte `SGuiExtent` rectangle struct into `this->m_Extent` at offset `+0x04`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, single `const SGuiExtent&` pointer at `[esp+0x4]`, callee-cleaned via `ret 0x4`):
 * - `this + 0x04..+0x13` (`m_Extent`): 16-byte `SGuiExtent` (`m_nLeft`, `m_nTop`, `m_nWidth`, `m_nHeight`).
 * - `rExtent` (`[esp+0x4]`): pointer to source 16-byte `SGuiExtent`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `rExtent` into `EAX` and advances `ECX` by `4` to point at `&this->m_Extent`.
 * 2. Copies all four 32-bit fields sequentially (`+0x0`, `+0x4`, `+0x8`, `+0xc`) from `[eax]` into `[ecx]`.
 * 3. Returns and cleans the 4-byte stack argument (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, trivial 16-byte struct assignment (`m_Extent = rExtent;`) emits `add ecx, 0x4` followed by four scalar `mov` pairs, matching all 11 instructions (32 bytes) with zero stack delta.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiObject {
public:
    void* m_pVtable;
    SGuiExtent m_Extent;

    void SetExtent(const SGuiExtent& rExtent);
};

void CGuiObject::SetExtent(const SGuiExtent& rExtent) {
    m_Extent = rExtent;
}
