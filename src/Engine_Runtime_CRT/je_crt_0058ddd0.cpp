// Function: je_crt_0058ddd0
// Address:  0x0058ddd0 (264 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:08:35.481Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058ddd0
/*
 * Notes:
 * CGuiListPanel::Render (VA 0x0058ddd0, 264 bytes) updates and renders a composite GUI list panel (__thiscall) containing a dynamic array of 0x1f0-byte child controls, a parallel visibility flag array, and embedded header/footer controls.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `edi`): `CGuiListPanel*`:
 *   - `+0x8a4`: `CExoArrayList<CGuiControl> m_aItems` (`+0x8a4`: `m_nCount`, `+0x8a8`: `m_nAllocated`, `+0x8ac`: `m_pElements`, stride `0x1f0`)
 *   - `+0x8b0`: `CExoArrayList<int32_t> m_aItemVisible` (`+0x8b0`: `m_nCount`, `+0x8b4`: `m_nAllocated`, `+0x8b8`: `m_pElements`)
 *   - `+0x16e8`: embedded `CGuiControl m_FooterControl` (0x1f0 bytes; its flag field at `+0x38` maps to `+0x1720`)
 *   - `+0x18d8`: `int32_t m_bShowFooter` (enables dirty-flagging and rendering `m_FooterControl`)
 *   - `+0x18dc`: embedded `CGuiControl m_HeaderControl` (always rendered after the item loop)
 * - `pRenderContext` (`[esp+0x4]`): renderer context pointer forwarded to each `CGuiControl::Render` virtual call (vtable `+0x2c`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `UpdateLayout()` (0x0058ce80) to synchronize panel item layout.
 * 2. Caches `nCount = m_aItems.m_nCount` and loops `i = 0 .. nCount - 1`. For each item where `m_aItemVisible[i]` is non-zero, marks `m_aItems[i]` dirty (`m_nFlags |= 2` at `+0x38`) and invokes its virtual `Render(pRenderContext)`. Each array access executes Aurora's `CExoArrayList::operator[]` bounds check, asserting via `g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0)` (0x006531f0) if out of range.
 * 3. Calls `Render(pRenderContext)` on `m_HeaderControl`, and if `m_bShowFooter` is non-zero, marks `m_FooterControl` dirty (`m_nFlags |= 2`) and calls its virtual `Render(pRenderContext)`.
 * 
 * Compiler Codegen Notes:
 * - Expressing `m_nFlags |= 2` through an inline `CGuiControl::SetDirty()` member helper causes MSVC 7.1 `/O2` to compute the element `this` pointer (`add eax, ebx` / `add ecx, ebx` instead of `lea`), align `this`/`i` in `edi`/`esi`, and order `or DWORD PTR [edi+0x1720], 2` before loading `m_FooterControl`'s vtable pointer, matching all 75 instructions.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiControl {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void Render(void* pRenderContext);

    uint8_t m_pad04[0x34];
    uint32_t m_nFlags;
    uint8_t m_pad3c[0x1b4];

    void SetDirty() { m_nFlags |= 2; }
};

struct CGuiListPanel {
    uint8_t m_pad00[0x8a4];
    CExoArrayList<CGuiControl> m_aItems;
    CExoArrayList<int32_t> m_aItemVisible;
    uint8_t m_pad8bc[0xe2c];
    CGuiControl m_FooterControl;
    int32_t m_bShowFooter;
    CGuiControl m_HeaderControl;

    void UpdateLayout();
    void Render(void* pRenderContext);
};

void CGuiListPanel::Render(void* pRenderContext) {
    UpdateLayout();
    int32_t i;
    int32_t nCount = m_aItems.m_nCount;
    for (i = 0; i < nCount; ++i) {
        if (m_aItemVisible[i]) {
            m_aItems[i].SetDirty();
            m_aItems[i].Render(pRenderContext);
        }
    }
    (&m_HeaderControl)->Render(pRenderContext);
    if (m_bShowFooter) {
        m_FooterControl.SetDirty();
        (&m_FooterControl)->Render(pRenderContext);
    }
}
