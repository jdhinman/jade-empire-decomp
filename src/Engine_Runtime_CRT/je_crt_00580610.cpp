// Function: je_crt_00580610
// Address:  0x00580610 (398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:05:46.872Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580610
/*
 * Notes:
 * CGuiListPanel::AddListItem(CExoString sText, CExoString sTexture, CGuiControlList* pOutList) dynamically instantiates a styled list-entry CGuiButton cloned from m_pProtoItem (+0x5f8) and appends it to pOutList in Jade Empire's Aurora GUI subsystem. Both sText and sTexture are passed by value as 12-byte CExoString objects (28 bytes total stack args, ret 0x1c) and destroyed in the epilogue (0x005a1a50). If either pOutList or m_pProtoItem is null, it skips creation and cleans up the string arguments.
 * 
 * Otherwise, it copies m_pProtoItem->m_extent (+0x04, 16 bytes), allocates a 0x514-byte CGuiButton (0x00525a20), and initializes it via virtual InitializeFromProto (vtable +0x74) using the prototype's m_text (+0x230), m_border (+0xa8), m_highlight (+0x16c), width, height 32, and flags 0. It then assigns icon textures via SetIconTextures (0x00525700), passing three 16-byte CResRef values constructed in-place (sTexture, sTexture, ""), enables m_nEnabledFlag (+0x510 = 1), and sets the label text via m_textString.SetString (+0x28c, 0x00529280). Next, it copies pItem->m_extent, measures wrapped text height via m_text.GetRenderedHeight(-1) (+0x230, 0x005277c0), clamps height to max(32, nHeight), applies it via virtual SetExtent (vtable +0x04), and appends pItem to pOutList (0x004064a0).
 * 
 * Codegen note: Upcasting CGuiButton* to CGuiControl* const& in Add() creates a temporary pointer slot at [esp+0xc] so pItem stays in esi, while separate protoExtent and itemExtent locals allow MSVC 7.1 to scalarize protoExtent.m_nWidth into ebp and keep pOutList on the stack (sub esp, 0x14).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const CExoString& sOther);
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    CResRef(const char* pszName);
    CResRef(const CExoString& sName);
    CResRef(const CResRef& other);
};

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiBorder {
    unsigned char m_data[0xc4];
};

class CGuiText {
public:
    unsigned char m_pad00[0x5c];

    int GetRenderedHeight(int nMaxWidth);
};

class CGuiTextString {
public:
    int m_nState;
    void SetString(const CExoString& sText);
};

class CGuiControl {
public:
    SGuiExtent m_extent;
    unsigned char m_pad14[0x94];
    CGuiBorder m_border;
    CGuiBorder m_highlight;
    CGuiText m_text;
    CGuiTextString m_textString;
    unsigned char m_pad290[0x280];

    virtual void VFunc00();
    virtual void SetExtent(const SGuiExtent& extent);
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void InitializeFromProto(CGuiText* pText, CGuiBorder* pBorder, CGuiBorder* pHighlight, int nWidth, int nHeight, int nFlags);
};

class CGuiButton : public CGuiControl {
public:
    int m_nEnabledFlag;

    CGuiButton();

    void SetIconTextures(CResRef resNormal, CResRef resHighlight, CResRef resDisabled, int nFlag1, int nFlag2);
};

class CGuiControlList {
public:
    void Add(CGuiControl* const& pControl);
};

class CGuiListPanel {
public:
    unsigned char m_pad00[0x5f8];
    CGuiButton* m_pProtoItem;

    void AddListItem(CExoString sText, CExoString sTexture, CGuiControlList* pOutList);
};

void CGuiListPanel::AddListItem(CExoString sText, CExoString sTexture, CGuiControlList* pOutList)
{
    if (pOutList == 0 || m_pProtoItem == 0) {
        return;
    }

    CGuiButton* pProto = m_pProtoItem;
    SGuiExtent protoExtent = pProto->m_extent;

    CGuiButton* pItem = new CGuiButton();
    pItem->InitializeFromProto(&pProto->m_text, &pProto->m_border, &pProto->m_highlight, protoExtent.m_nWidth, 32, 0);
    pItem->SetIconTextures(sTexture, sTexture, "", 0, 1);
    pItem->m_nEnabledFlag = 1;
    pItem->m_textString.SetString(sText);

    SGuiExtent itemExtent = pItem->m_extent;
    int nHeight = pItem->m_text.GetRenderedHeight(-1);
    itemExtent.m_nHeight = 32;
    if (nHeight >= 32) {
        itemExtent.m_nHeight = nHeight;
    }
    pItem->SetExtent(itemExtent);

    pOutList->Add(pItem);
}
