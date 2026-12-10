// Function: je_crt_00532220
// Address:  0x00532220 (779 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:47:07.808Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532220
/*
 * Notes:
 * Role & Subsystem:
 * CGuiStyleSelectPanel::HighlightDirectionSlot (Engine_Runtime_CRT.cpp / UI subsystem) updates the Jade Empire martial-arts style quick-slot wheel UI when hovering or selecting one of the four directional D-pad slots (Up=2, Down=3, Left=0, Right=1), refreshing the highlighted style name, style-points pip texture, directional base graphic, and optionally previewing a newly chosen style into that slot.
 * 
 * Parameters & Key Struct Layout:
 * - __thiscall taking `this` (CGuiStyleSelectPanel*) in ECX, `int32_t nDirection` (+0x08), and `int32_t bUpdateSlot` (+0x0c).
 * - Four directional UI control groups (stride 0x1f0 per slot): base icons (`+0x03b4` Up, `+0x05a4` Down, `+0x0794` Right, `+0x0984` Left), name labels (`+0x0c3c`..`+0x120c`), highlight icons (`+0x2800`..`+0x2dd0`), plus wheel base texture (`+0x1334`), selected-style label (`+0x3278`), and style-points texture (`+0x33a0`).
 * - Pending-selection state: `int32_t m_nSelectedStyle` (`+0x3a74`), `uint32_t m_nSelectedStrRef` (`+0x3a78`), `CExoString m_sSelectedIcon` (`+0x3a7c`), `CExoString m_sSelectedHiIcon` (`+0x3a8c`), and `CStyleSlotInfo m_aSlots[4]` at `+0x3a9c` (stride 0x24 = 36 bytes: `m_nNameStrRef` +0x00, `m_nStylePoints` +0x10).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `bApply = (bUpdateSlot != 0 && m_nSelectedStyle >= 0)` and invokes `ResetHighlights()` to restore default slot visuals.
 * 2. Sets `m_lblSelectedStyle` to `m_aSlots[nDirection].m_nNameStrRef`, clamps `m_aSlots[nDirection].m_nStylePoints` to a minimum of 1, builds `CExoString("ui_spoints_") + CExoString(nPoints - 1)`, and assigns it to `m_imgPoints` via implicit `CResRef` conversion.
 * 3. Selects the directional wheel backdrop texture (`"ui_ex_cbaseu"`, `"ui_ex_cbased"`, `"ui_ex_cbasel"`, `"ui_ex_cbaser"`, or fallback `"ui_ex_cbase"`) according to `nDirection` (2/3/0/1/default), and when `bApply` is non-zero previews `m_sSelectedIcon`, `m_nSelectedStrRef`, and `m_sSelectedHiIcon` on the corresponding directional slot controls.
 * 4. Applies `sBaseTex` to `m_imgBase` and unwinds `sBaseTex` and `sPointsTex`.
 * 
 * Compiler Codegen:
 * - Straightforward `CExoString("ui_spoints_") + CExoString(nPoints - 1)` with implicit `const CExoString&` -> `const CResRef&` conversion on `SetTexture` produces all 6 SEH states (0, 1, 4, 3, 5, -1) and exact 0x40-byte stack slot sharing on the first compile.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    CExoString();
    CExoString(const char* szStr);
    CExoString(int32_t nValue);
    ~CExoString();

    CExoString& operator=(const char* szStr);
    CExoString operator+(const CExoString& sOther);
};

struct CResRef {
    uint32_t m_aWords[4];
    CResRef(const CExoString& sName);
};

struct CGuiTextField {
    void SetStrRef(uint32_t nStrRef);
};

struct CGuiTextureField {
    void SetTexture(const CResRef& resRef, int32_t bFlag);
};

struct CStyleSlotInfo {
    uint32_t m_nNameStrRef; // +0x00
    unsigned char m_pad04[0x0c];
    int32_t m_nStylePoints; // +0x10
    unsigned char m_pad14[0x10]; // size = 0x24 = 36 bytes
};

struct CGuiStyleSelectPanel {
    unsigned char m_pad00[0x3b4];
    CGuiTextureField m_imgSlotUp;      // +0x03b4
    unsigned char m_pad03B5[0x1ef];
    CGuiTextureField m_imgSlotDown;    // +0x05a4
    unsigned char m_pad05A5[0x1ef];
    CGuiTextureField m_imgSlotRight;   // +0x0794
    unsigned char m_pad0795[0x1ef];
    CGuiTextureField m_imgSlotLeft;    // +0x0984
    unsigned char m_pad0985[0x2b7];
    CGuiTextField m_lblSlotUp;         // +0x0c3c
    unsigned char m_pad0C3D[0x1ef];
    CGuiTextField m_lblSlotDown;       // +0x0e2c
    unsigned char m_pad0E2D[0x1ef];
    CGuiTextField m_lblSlotRight;      // +0x101c
    unsigned char m_pad101D[0x1ef];
    CGuiTextField m_lblSlotLeft;       // +0x120c
    unsigned char m_pad120D[0x127];
    CGuiTextureField m_imgBase;        // +0x1334
    unsigned char m_pad1335[0x14cb];
    CGuiTextureField m_imgSlotUpHi;    // +0x2800
    unsigned char m_pad2801[0x1ef];
    CGuiTextureField m_imgSlotDownHi;  // +0x29f0
    unsigned char m_pad29F1[0x1ef];
    CGuiTextureField m_imgSlotRightHi; // +0x2be0
    unsigned char m_pad2BE1[0x1ef];
    CGuiTextureField m_imgSlotLeftHi;  // +0x2dd0
    unsigned char m_pad2DD1[0x4a7];
    CGuiTextField m_lblSelectedStyle;  // +0x3278
    unsigned char m_pad3279[0x127];
    CGuiTextureField m_imgPoints;      // +0x33a0
    unsigned char m_pad33A1[0x6d3];
    int32_t m_nSelectedStyle;          // +0x3a74
    uint32_t m_nSelectedStrRef;        // +0x3a78
    CExoString m_sSelectedIcon;        // +0x3a7c (12 bytes -> 0x3a88)
    uint32_t m_pad3A88;                // +0x3a88
    CExoString m_sSelectedHiIcon;      // +0x3a8c (12 bytes -> 0x3a98)
    uint32_t m_pad3A98;                // +0x3a98
    CStyleSlotInfo m_aSlots[4];        // +0x3a9c

    void ResetHighlights();
    void HighlightDirectionSlot(int32_t nDirection, int32_t bUpdateSlot);
};

void CGuiStyleSelectPanel::HighlightDirectionSlot(int32_t nDirection, int32_t bUpdateSlot) {
    int32_t bApply = (bUpdateSlot != 0 && m_nSelectedStyle >= 0) ? 1 : 0;

    ResetHighlights();

    m_lblSelectedStyle.SetStrRef(m_aSlots[nDirection].m_nNameStrRef);

    int32_t nPoints = m_aSlots[nDirection].m_nStylePoints;
    if (nPoints <= 1) {
        nPoints = 1;
    }
    CExoString sPointsTex = CExoString("ui_spoints_") + CExoString(nPoints - 1);
    m_imgPoints.SetTexture(sPointsTex, 0);

    CExoString sBaseTex;
    if (nDirection == 2) {
        sBaseTex = "ui_ex_cbaseu";
        if (bApply) {
            m_imgSlotUp.SetTexture(m_sSelectedIcon, 0);
            m_lblSlotUp.SetStrRef(m_nSelectedStrRef);
            m_imgSlotUpHi.SetTexture(m_sSelectedHiIcon, 0);
        }
    } else if (nDirection == 3) {
        sBaseTex = "ui_ex_cbased";
        if (bApply) {
            m_imgSlotDown.SetTexture(m_sSelectedIcon, 0);
            m_lblSlotDown.SetStrRef(m_nSelectedStrRef);
            m_imgSlotDownHi.SetTexture(m_sSelectedHiIcon, 0);
        }
    } else if (nDirection == 0) {
        sBaseTex = "ui_ex_cbasel";
        if (bApply) {
            m_imgSlotLeft.SetTexture(m_sSelectedIcon, 0);
            m_lblSlotLeft.SetStrRef(m_nSelectedStrRef);
            m_imgSlotLeftHi.SetTexture(m_sSelectedHiIcon, 0);
        }
    } else if (nDirection == 1) {
        sBaseTex = "ui_ex_cbaser";
        if (bApply) {
            m_imgSlotRight.SetTexture(m_sSelectedIcon, 0);
            m_lblSlotRight.SetStrRef(m_nSelectedStrRef);
            m_imgSlotRightHi.SetTexture(m_sSelectedHiIcon, 0);
        }
    } else {
        sBaseTex = "ui_ex_cbase";
    }

    m_imgBase.SetTexture(sBaseTex, 0);
}
