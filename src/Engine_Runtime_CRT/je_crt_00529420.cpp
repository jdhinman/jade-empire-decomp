// Function: je_crt_00529420
// Address:  0x00529420 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:16:23.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529420
/*
 * Notes:
 * CGuiTextBlock::BindElement attaches a `CGuiElement` to a text block, lazily constructing the element's `CRenderText` instance if absent, synchronizing font, text, alignment, and bounds properties, and preserving the prior dirty-state value.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CGuiTextBlock*` with layout:
 *   - `+0x00`: `CTextString m_sText` (`CStr()` method)
 *   - `+0x0C`: `int m_nDirtyState`
 *   - `+0x10`: `CFontResRef m_FontResRef` (16-byte ResRef with `GetResRefStr(char*)`)
 *   - `+0x20`: `CTextBounds m_Bounds` (16-byte layout rect)
 *   - `+0x30`: `uint32_t m_nAlignmentFlags` (low 6 bits `0x3F`)
 *   - `+0x34`: `CGuiElement* m_pElement` (holds `CRenderText* m_pRenderText` at `+0x58`, virtual `SetBounds` at vtable `+0x08`)
 * - `pElement` (stack arg 1, `ret 0x4`): GUI element to bind (may be null).
 * 
 * Algorithm and Side Effects:
 * 1. Stores `m_pElement = pElement`; if null, returns immediately.
 * 2. If `pElement->m_pRenderText == 0`, extracts `m_FontResRef` into a 17-byte stack string `szFont[17]` and creates `m_pElement->m_pRenderText = CreateRenderText(m_sText.CStr(), szFont, &m_Bounds)`.
 * 3. Saves `nSavedState = m_nDirtyState`, invokes `ApplyFont(&m_FontResRef)`, `ApplyText(&m_sText)`, and `ApplyAlignment(m_nAlignmentFlags & 0x3F)`.
 * 4. If `m_pElement != 0 && m_pElement->m_pRenderText != 0`, invokes `m_pElement->m_pRenderText->SetBounds(&m_Bounds)`.
 * 5. Restores `m_nDirtyState = nSavedState`.
 * 
 * Compiler Notes:
 * Declaring `char szFont[17]` activates MSVC 7.1 `/GS` stack cookie protection with an exact `0x18`-byte frame (20-byte aligned char buffer plus 4-byte cookie at `[esp+0x14]`) and `__security_check_cookie` in the epilogue.
 */

#include "je_common.h"

struct CTextString {
    char* m_sText;
    uint32_t m_nLength;

    const char* CStr();
};

struct CFontResRef {
    char m_szName[16];

    void GetResRefStr(char* szOut);
};

struct CTextBounds {
    uint32_t m_nData[4];
};

struct CRenderText {
    virtual void V00();
    virtual void V01();
    virtual void SetBounds(const CTextBounds* pBounds); // +0x08 (slot 2)
};

extern CRenderText* CreateRenderText(const char* szText, const char* szFont, const CTextBounds* pBounds);

struct CGuiElement {
    uint8_t m_pad00[0x58];
    CRenderText* m_pRenderText;
};

struct CGuiTextBlock {
    CTextString m_sText;         // +0x00 (8 bytes)
    uint8_t m_pad08[0x04];
    int m_nDirtyState;           // +0x0C
    CFontResRef m_FontResRef;    // +0x10 (16 bytes)
    CTextBounds m_Bounds;        // +0x20 (16 bytes)
    uint32_t m_nAlignmentFlags;  // +0x30
    CGuiElement* m_pElement;     // +0x34

    void ApplyFont(const CFontResRef* pFont);
    void ApplyText(const CTextString* pText);
    void ApplyAlignment(uint32_t nAlign);
    void BindElement(CGuiElement* pElement);
};

void CGuiTextBlock::BindElement(CGuiElement* pElement) {
    m_pElement = pElement;
    if (pElement != 0) {
        if (pElement->m_pRenderText == 0) {
            char szFont[17];
            m_FontResRef.GetResRefStr(szFont);
            m_pElement->m_pRenderText = CreateRenderText(m_sText.CStr(), szFont, &m_Bounds);
        }

        int nSavedState = m_nDirtyState;
        ApplyFont(&m_FontResRef);
        ApplyText(&m_sText);
        ApplyAlignment(m_nAlignmentFlags & 0x3F);

        if (m_pElement != 0 && m_pElement->m_pRenderText != 0) {
            m_pElement->m_pRenderText->SetBounds(&m_Bounds);
        }

        m_nDirtyState = nSavedState;
    }
}
