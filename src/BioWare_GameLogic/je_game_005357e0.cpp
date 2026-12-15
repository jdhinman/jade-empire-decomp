// Function: je_game_005357e0
// Address:  0x005357e0 (637 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:09:20.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005357e0
/*
 * Notes:
 * Role & Subsystem:
 * CPanelAmulet2::CreateGemListItem (from cpanelamulet2.cpp, GUI/Amulet panel subsystem) constructs and configures a single list-item widget (CGuiAmuletItem, 0x5D8 bytes) representing an amulet gem entry in the Jade Empire Dragon Amulet management screen.
 * 
 * Parameters & Key Offsets:
 * - this (CPanelAmulet2*): reads m_nListWidth (+0x5BC), m_nBorderPadding (+0x5EC, byte), and m_pProtoItem (+0x5F8, prototype item with height at +0x10, border at +0xA8, highlight border at +0x16C, text info at +0x230).
 * - pGemEntry (SAmuletGemEntry*): asserted non-null at line 1011; reads m_nNameStrRef (+0x0C) and 16-byte CResRef m_resIcon (+0x14).
 * - bEquipped (int): when non-zero, enables the equipped badge ("ui_amuicon") on m_equippedIcon (+0x56C) and applies m_colorData (+0x2C8) to m_equippedOverlay (+0x514, vtable +0x04).
 * 
 * Algorithm & Side Effects:
 * 1. Allocates CGuiAmuletItem via operator new(0x5D8) and initializes it from m_pProtoItem via virtual slot 29 (+0x74) with width = m_nListWidth - 2*m_nBorderPadding - pProto->m_nHeight.
 * 2. Sets the display label StrRef on m_textLabel (+0x28C), derives the highlight icon by appending "h" to m_resIcon, and configures normal, highlight, and selected ("i_amulet_on") icons with flags (1, 2).
 * 3. Marks m_bSelectable (+0x510) = 1, expands m_rect (+0x04) height via SetExtent if rendered text height (+0x230) exceeds current height, attaches event 0x1D to CPanelAmulet2::OnGemItemEvent, sets m_nAlpha (+0x48) = 0xFF, and updates text alignment bits (+0x2BC) to (align & 7) | 0x10.
 * 
 * Codegen Details:
 * The 16-byte CResRef buffers trigger MSVC 7.1 /GS stack cookie protection; CExoString is 12 bytes with a non-trivial destructor, generating SEH try-states for operator new and the temporary "h" string. Implicit string conversions to CResRef and CExoString control in-place stack parameter construction and /GS slot ordering.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nAllocId;

    CExoString(const char* szSource);
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    CResRef(const char* szName);
    CResRef operator+=(const CExoString& sSuffix);
};

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct SGuiBorder {
    unsigned char m_pad00[0xC4];
};

struct SGuiTextInfo {
    unsigned char m_pad00[0x5C];
};

class CGuiTextRenderer {
public:
    unsigned char m_pad00[0x5C];
    int GetHeight(int nMaxWidth);
};

class CGuiTextLabel {
public:
    unsigned char m_pad00[0x30];
    unsigned int m_nAlignment;

    void SetStrRef(unsigned long nStrRef);
    void SetAlignment(unsigned int nAlignment);
};

class CGuiIconDisplay {
public:
    unsigned char m_pad00[0x40];
    void SetTexture(const CResRef& resRef, int bForce);
};

class CGuiColorTarget {
public:
    virtual void Destroy();
    virtual void SetColor(const void* pColor);
};

struct SAmuletGemEntry {
    unsigned char m_pad00[0x0C];
    unsigned long m_nNameStrRef;
    unsigned char m_pad10[0x04];
    CResRef m_resIcon;
};

class CPanelAmulet2;

typedef void (CPanelAmulet2::*PanelEventCallback)(void*, int);

class CGuiAmuletItem {
public:
    CGuiAmuletItem();

    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual void Vfn05();
    virtual void Vfn06();
    virtual void Vfn07();
    virtual void Vfn08();
    virtual void Vfn09();
    virtual void Vfn10();
    virtual void Vfn11();
    virtual void Vfn12();
    virtual void Vfn13();
    virtual void Vfn14();
    virtual void Vfn15();
    virtual void Vfn16();
    virtual void Vfn17();
    virtual void Vfn18();
    virtual void Vfn19();
    virtual void Vfn20();
    virtual void Vfn21();
    virtual void Vfn22();
    virtual void Vfn23();
    virtual void Vfn24();
    virtual void Vfn25();
    virtual void Vfn26();
    virtual void Vfn27();
    virtual void Vfn28();
    virtual void InitFromPrototype(
        void* pTextProto,
        void* pBorderProto,
        void* pHilightProto,
        int nWidth,
        int nHeight,
        int nFlags);

    void SetExtent(const SGuiRect* pRect);
    void RegisterEventHandler(int nEventId, CPanelAmulet2* pTarget, PanelEventCallback pfnCallback);
    void SetIcons(CResRef resNormal, CResRef resHighlight, CResRef resSelected, int nState, int nMode);

    SGuiRect m_rect;
    unsigned char m_pad14[0x34];
    unsigned char m_nAlpha;
    unsigned char m_pad49[0x1E7];
    CGuiTextRenderer m_textRenderer;
    CGuiTextLabel m_textLabel;
    unsigned char m_pad2C0[0x08];
    unsigned char m_colorData[0x248];
    int m_bSelectable;
    CGuiColorTarget m_equippedOverlay;
    unsigned char m_pad518[0x54];
    CGuiIconDisplay m_equippedIcon;
    unsigned char m_pad5AC[0x2C];
};

class CGuiProtoItem {
public:
    unsigned char m_pad00[0x10];
    int m_nHeight;
    unsigned char m_pad14[0x94];
    SGuiBorder m_border;
    SGuiBorder m_hilight;
    SGuiTextInfo m_text;
};

class CPanelAmulet2 {
public:
    unsigned char m_pad000[0x5BC];
    int m_nListWidth;
    unsigned char m_pad5C0[0x2C];
    unsigned char m_nBorderPadding;
    unsigned char m_pad5ED[0x0B];
    CGuiProtoItem* m_pProtoItem;

    void OnGemItemEvent(void* pControl, int nEventType);
    CGuiAmuletItem* CreateGemListItem(SAmuletGemEntry* pGemEntry, int bEquipped);
};

CGuiAmuletItem* CPanelAmulet2::CreateGemListItem(SAmuletGemEntry* pGemEntry, int bEquipped) {
    if (!pGemEntry) {
        g_pExoBase->m_pDebug->Assert(1011, ".\\cpanelamulet2.cpp", 0);
    }

    CGuiAmuletItem* pItem = new CGuiAmuletItem;

    CGuiProtoItem* pProto = m_pProtoItem;
    pItem->InitFromPrototype(
        &pProto->m_text,
        &pProto->m_border,
        &pProto->m_hilight,
        m_nListWidth - 2 * m_nBorderPadding - pProto->m_nHeight,
        pProto->m_nHeight,
        0);

    unsigned long nStrRef = pGemEntry->m_nNameStrRef;
    pItem->m_textLabel.SetStrRef(nStrRef);

    CResRef resNormal = pGemEntry->m_resIcon;
    CResRef resHighlight = pGemEntry->m_resIcon;
    resHighlight += "h";

    pItem->SetIcons(resNormal, resHighlight, "i_amulet_on", 1, 2);
    pItem->m_bSelectable = 1;

    SGuiRect rect = pItem->m_rect;
    int nTextHeight = pItem->m_textRenderer.GetHeight(-1);
    if (rect.m_nHeight < nTextHeight) {
        rect.m_nHeight = nTextHeight;
        pItem->SetExtent(&rect);
    }

    if (bEquipped) {
        pItem->m_equippedIcon.SetTexture("ui_amuicon", 0);
        pItem->m_equippedOverlay.SetColor(&pItem->m_colorData);
    }

    pItem->RegisterEventHandler(0x1D, this, &CPanelAmulet2::OnGemItemEvent);
    pItem->m_nAlpha = 0xFF;
    pItem->m_textLabel.SetAlignment((pItem->m_textLabel.m_nAlignment & 7) | 0x10);

    return pItem;
}
