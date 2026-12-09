// Function: je_crt_0056e8f0
// Address:  0x0056e8f0 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:08:33.625Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e8f0
/*
 * Notes:
 * Subsystem: GUI Framed Box / Drop-Shadow Layout (`CGuiFramedBox`, `CGuiSubWidget`, `CGuiExtent`).
 * 
 * Role: `CGuiFramedBox::ResizeBox(int nWidth, int nHeight)` (`__thiscall`, 2 stack parameters) resizes a framed GUI container to `(nWidth + 2, nHeight + 2)` to accommodate a 2-pixel drop shadow, positions its inner widget at `(0, 0, nWidth, nHeight)`, and offsets its drop-shadow widget to `(2, 2, nWidth, nHeight)`.
 * 
 * Parameters & Key Struct Offsets (`CGuiFramedBox`):
 * - `this` (`ecx`, preserved in `esi`): Framed box control.
 *   - vtable `+0x4`: `SetExtent(const CGuiExtent& ext)`.
 *   - `+0x04`: `CGuiExtent m_Extent` (16 bytes: `m_nLeft`, `m_nTop`, `m_nWidth`, `m_nHeight`).
 *   - `+0xd8`: `CGuiSubWidget m_InnerBox` (virtual `SetExtent` at vtable `+0x4`).
 *   - `+0x2c8`: `CGuiSubWidget m_ShadowBox` (virtual `SetExtent` at vtable `+0x4`).
 * - `nWidth` (`[esp+0x18]`), `nHeight` (`[esp+0x1c]`): Desired inner box dimensions.
 * 
 * Algorithm & Side Effects:
 * 1. Copies `ext = m_Extent` into a 16-byte stack local (`sub esp, 0x10`), sets `ext.m_nWidth = nWidth + 2` and `ext.m_nHeight = nHeight + 2`, and calls `this->SetExtent(ext)`.
 * 2. Sets `ext.m_nLeft = 0`, `ext.m_nTop = 0`, `ext.m_nWidth -= 2`, `ext.m_nHeight -= 2`, and calls `m_InnerBox.SetExtent(ext)`.
 * 3. Shifts `ext.m_nLeft += 2` and `ext.m_nTop += 2`, then calls `m_ShadowBox.SetExtent(ext)`.
 * 
 * Compiler Codegen Notes:
 * Branchless straight-line codegen: MSVC 7.1 `/O2` delays `push edi` until before `this->SetExtent`, caches constant `2` in `edi` (`mov edi, 2`) to reuse across all four `sub`/`add` updates to `ext`, and clears `m_nLeft`/`m_nTop` via `xor eax, eax`.
 */

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiSubWidget {
    virtual void vfn00();
    virtual void SetExtent(const CGuiExtent& ext);
    unsigned char m_pad04[0x1ec];
};

class CGuiFramedBox {
public:
    virtual void vfn00();
    virtual void SetExtent(const CGuiExtent& ext);

    CGuiExtent m_Extent;
    unsigned char m_pad14[0xc4];
    CGuiSubWidget m_InnerBox;
    CGuiSubWidget m_ShadowBox;

    void ResizeBox(int nWidth, int nHeight);
};

void CGuiFramedBox::ResizeBox(int nWidth, int nHeight) {
    CGuiExtent ext = m_Extent;
    ext.m_nWidth = nWidth + 2;
    ext.m_nHeight = nHeight + 2;
    SetExtent(ext);

    ext.m_nLeft = 0;
    ext.m_nTop = 0;
    ext.m_nWidth -= 2;
    ext.m_nHeight -= 2;
    m_InnerBox.SetExtent(ext);

    ext.m_nLeft += 2;
    ext.m_nTop += 2;
    m_ShadowBox.SetExtent(ext);
}
