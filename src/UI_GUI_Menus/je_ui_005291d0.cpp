// Function: je_ui_005291d0
// Address:  0x005291d0 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:19:44.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005291d0
/*
 * Notes:
 * CGuiTextElement::SetFont updates a GUI text element's font resource reference and propagates the new font name to its underlying Aurora font render mesh.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiTextElement`, containing an embedded 16-byte `CFontResRef` (`m_cFontResRef`) at `+0x10` and a `CGuiTextNode*` (`m_pTextNode`) at `+0x34`.
 * - Stack argument (`ret 0x4`): `const CFontResRef& rFont`.
 * - `CGuiTextNode` stores `m_nHeight` at `+0xc`, `m_nWidth` at `+0x10`, and `CAuroraFontMesh* m_pFontMesh` at `+0x58`.
 * - `CAuroraFontMesh` exposes virtual `SetFontName(const char*)` at vtable `+0x48` (slot 18) and `SetHighlightColor(int)` at vtable `+0x50` (slot 20).
 * 
 * Algorithm & Side Effects:
 * - Compares `rFont` against `"fnt_console"`; if equal, assigns `"fnt_console"` to `m_cFontResRef`, otherwise copies `rFont` into `m_cFontResRef`.
 * - If `m_pTextNode`, `m_pTextNode->m_pFontMesh`, and `m_cFontResRef.IsValid()` are all non-zero, extracts the null-terminated font name into a 17-byte stack buffer (`char szFontName[17]`) via `GetResRefStr` and calls `m_pFontMesh->SetFontName(szFontName)`.
 * - Re-reads `m_pTextNode` and, if its `m_pFontMesh`, `m_nWidth`, and `m_nHeight` are all non-zero, calls `m_pFontMesh->SetHighlightColor(-1)`.
 * 
 * Compiler Codegen:
 * - `CFontResRef::operator=` returns by value (16-byte hidden temp), and the 17-byte `szFontName` buffer triggers `/GS` stack cookie protection (`sub esp, 0x18`), overlapping the temporary stack slot cleanly.
 */

#include "je_common.h"

class CFontResRef {
public:
    char m_resRef[16];

    int operator==(const char* sName) const;
    CFontResRef operator=(const char* sName);
    CFontResRef operator=(const CFontResRef& rhs);
    int IsValid() const;
    void GetResRefStr(char* pOutBuf) const;
};

class CAuroraFontMesh {
public:
    virtual ~CAuroraFontMesh();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void SetVisible();
    virtual void SetPosition();
    virtual void SetRotation();
    virtual void SetScale();
    virtual void SetAlpha();
    virtual void SetText();
    virtual void GetText();
    virtual void SetAlignment();
    virtual void SetBounds();
    virtual void SetWrapping();
    virtual void SetLineSpacing();
    virtual void SetShadow();
    virtual void SetOutline();
    virtual void SetFontName(const char* sFontName);
    virtual void GetFontName();
    virtual void SetHighlightColor(int nColor);
};

class CGuiTextNode {
public:
    unsigned char m_padA[0xc];
    int m_nHeight;
    int m_nWidth;
    unsigned char m_padB[0x44];
    CAuroraFontMesh* m_pFontMesh;
};

class CGuiTextElement {
public:
    void SetFont(const CFontResRef& rFont);

    unsigned char m_padA[0x10];
    CFontResRef m_cFontResRef;
    unsigned char m_padB[0x14];
    CGuiTextNode* m_pTextNode;
};

void CGuiTextElement::SetFont(const CFontResRef& rFont) {
    if (rFont == "fnt_console") {
        m_cFontResRef = "fnt_console";
    } else {
        m_cFontResRef = rFont;
    }

    if (m_pTextNode != 0 && m_pTextNode->m_pFontMesh != 0 && m_cFontResRef.IsValid()) {
        char szFontName[17];
        m_cFontResRef.GetResRefStr(szFontName);
        m_pTextNode->m_pFontMesh->SetFontName(szFontName);

        CGuiTextNode* pNode = m_pTextNode;
        if (pNode->m_pFontMesh != 0 && pNode->m_nWidth != 0 && pNode->m_nHeight != 0) {
            pNode->m_pFontMesh->SetHighlightColor(-1);
        }
    }
}
