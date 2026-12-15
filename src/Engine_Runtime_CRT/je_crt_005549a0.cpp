// Function: je_crt_005549a0
// Address:  0x005549a0 (373 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:35:50.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005549a0
/*
 * Notes:
 * CGuiDescriptionPanel::SetDescriptionStrRef (Engine_Runtime_CRT.cpp) populates a scrollable GUI description panel from a talk-table string reference (StrRef), instantiating a label control from the scroll box's prototype, sizing it to fit the wrapped text, and toggling the scrollbar visibility flag.
 * 
 * Parameters and struct layout:
 * - __thiscall taking one unsigned int argument (nStrRef, stack arg +0x04, ret 0x4).
 * - CGuiDescriptionPanel embeds CGuiScrollBox m_cScrollBox at +0xD9C, with m_rBounds at +0x04 (height at panel +0xDAC), m_bFlags at +0x515 (bit 0x80 = scrollbar visible), and CGuiControl* m_pPrototype at +0x524 (panel +0x12C0).
 * - CGuiControl (size 0x1F0) holds GuiRect m_rBounds at +0x04, CGuiTextLayout at +0x15C, and CGuiTextField at +0x1B8, with SetBounds at vtable +0x04 and InitFromPrototype at vtable +0x6C.
 * - CTlkStringResource (STR_RES, 16 bytes) wraps CExoString m_sText (+0x00, 12 bytes) and float m_fSoundLength (+0x0C).
 * 
 * Algorithm and side effects:
 * 1. Clears m_cScrollBox via Clear(); returns early if nStrRef == 0xFFFFFFFF.
 * 2. Copies m_pPrototype->m_rBounds, allocates a new CGuiControl (0x1F0 bytes), and initializes it via InitFromPrototype(&rBounds, pPrototype).
 * 3. Sets g_pExoBase->m_pTlkTable->m_nGender from the active player's GetGender() (vtable +0xC4) and calls CTlkTable::Fetch(nStrRef, cStrRes, 0, 1).
 * 4. Assigns cStrRes.m_sText to pItem->m_cText, computes wrapped height via ComputeHeight(-1), updates rBounds.h and SetBounds(&rBounds), and appends pItem via AddItem(&pItem, 1, 1, 0, 0, 1).
 * 5. Sets or clears bit 0x80 of m_cScrollBox.m_bFlags depending on whether rBounds.h > m_cScrollBox.m_rBounds.h.
 * 
 * Edge cases and codegen notes:
 * Handles invalid StrRef (0xFFFFFFFF) by clearing the scroll box and returning immediately. Under MSVC 7.1 /O2 /EHsc, the 16-byte CTlkStringResource (STR_RES) and 16-byte GuiRect plus the 4-byte new-temp produce the exact 0x24-byte stack frame with SEH states 0 -> -1 -> 1 -> -1 and pItem placed in the dead parameter slot.
 */

struct GuiRect {
    int x;
    int y;
    int w;
    int h;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nLength;

    CExoString();
    ~CExoString();
};

struct CTlkStringResource {
    CExoString m_sText;
    float m_fSoundLength;
};

class CGuiTextLayout {
public:
    int ComputeHeight(int nMaxWidth);
};

class CGuiTextField {
public:
    void SetText(CExoString* pText);
};

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void SetBounds(GuiRect* pBounds);
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void InitFromPrototype(GuiRect* pBounds, CGuiControl* pPrototype);

    GuiRect m_rBounds;
    unsigned char m_pad14[0x15C - 0x14];
    CGuiTextLayout m_cTextLayout;
    unsigned char m_pad15D[0x1B8 - 0x15D];
    CGuiTextField m_cText;
    unsigned char m_pad1B9[0x1F0 - 0x1B9];

    CGuiControl();
};

class CGuiScrollBox {
public:
    unsigned char m_pad00[0x04];
    GuiRect m_rBounds;
    unsigned char m_pad14[0x515 - 0x14];
    unsigned char m_bFlags;
    unsigned char m_pad516[0x524 - 0x516];
    CGuiControl* m_pPrototype;

    void Clear();
    void AddItem(CGuiControl** ppItem, int a, int b, int c, int d, int e);
};

class CPlayer {
public:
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
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual unsigned char GetGender();
};

class CServerExoApp {
public:
    CPlayer* GetPlayer();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CTlkTable {
public:
    unsigned char m_pad00[0x0C];
    unsigned char m_nGender;

    void Fetch(unsigned int nStrRef, CTlkStringResource& rOut, int bFlag1, int bFlag2);
};

class CExoBase {
public:
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CExoBase* g_pExoBase;

class CGuiDescriptionPanel {
public:
    unsigned char m_pad00[0xD9C];
    CGuiScrollBox m_cScrollBox;

    void SetDescriptionStrRef(unsigned int nStrRef);
};

void CGuiDescriptionPanel::SetDescriptionStrRef(unsigned int nStrRef) {
    CGuiScrollBox* pScrollBox = &m_cScrollBox;
    pScrollBox->Clear();
    if (nStrRef != 0xFFFFFFFF) {
        CGuiControl* pPrototype = m_cScrollBox.m_pPrototype;
        GuiRect rBounds = pPrototype->m_rBounds;
        CGuiControl* pItem = new CGuiControl();
        pItem->InitFromPrototype(&rBounds, pPrototype);

        CTlkStringResource cStrRes;
        CPlayer* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayer();
        CTlkTable* pTlkTable = g_pExoBase->m_pTlkTable;
        pTlkTable->m_nGender = pPlayer->GetGender();
        pTlkTable->Fetch(nStrRef, cStrRes, 0, 1);

        pItem->m_cText.SetText(&cStrRes.m_sText);
        rBounds.h = pItem->m_cTextLayout.ComputeHeight(-1);
        pItem->SetBounds(&rBounds);

        pScrollBox->AddItem(&pItem, 1, 1, 0, 0, 1);

        if (rBounds.h > m_cScrollBox.m_rBounds.h) {
            pScrollBox->m_bFlags |= 0x80;
        } else {
            pScrollBox->m_bFlags &= 0x7F;
        }
    }
}
