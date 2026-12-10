// Function: je_ai_00561750
// Address:  0x00561750 (878 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:23:31.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00561750
/*
 * Notes:
 * CGuiPanelDialog::SetReplies(CExoLocString* pReplies, int* pReplyIds, uint32_t nReplyCount, uint32_t oidSpeaker, uint32_t oidOwner, int nParam6, int bParam7) (0x00561750, 878 bytes, __thiscall, ret 0x1c) builds and populates the player dialog reply button list box for an active conversation node (and also resets the reply list when called with count 0 from CNWSDialog::ClearDialog).
 * 
 * Key struct layouts and fields:
 * - CGuiPanelDialog: +0xd4 m_listBox (CGuiListBox, containing +0x38 m_nFlags38, +0x4e0 m_rectProto, +0x524 m_nProtoStyle, +0x538/+0x53c m_fScrollX/m_fScrollY), +0xa00 m_nFieldA00, +0xa04 m_oidOwner, +0xa08 m_oidSpeaker, +0xa0c m_nFieldA0C, +0xa10 m_nFieldA10, +0xa14 m_nFieldA14, +0xa20 m_nDialogMode, +0xa24 m_nFieldA24.
 * - CGuiDialogReplyButton (0x2b8 bytes, 3-level hierarchy CGuiControlBase -> CGuiTextButton -> CGuiDialogReplyButton): +0x15c m_text15C, +0x1b8 m_label1B8, +0x1f0 m_sub1F0, +0x248 m_sub248, +0x2b4 m_nReplyId.
 * - CTokenParser (g_pClientExoApp +0xbc): +0x0c m_nContextByte, +0x50 m_pSpeaker, +0x54/+0x58 reset to 0.
 * 
 * Algorithm and side effects:
 * 1. If nReplyCount > 0 and m_nDialogMode != 2, sets m_nDialogMode = 2 and calls UpdateLayout(0).
 * 2. Resolves oidSpeaker via g_pClientExoApp->m_pInternal->GetObjectById, copies the list box prototype rect and style, and resizes a local CExoArrayList<CGuiDialogReplyButton*> to nReplyCount.
 * 3. For each reply: allocates a CGuiDialogReplyButton, initializes it from the prototype rect/style, extracts the localized string for pSpeaker->GetGender(), falls back to StrRef 0x4aa (if bParam7 != 0) or 0x4ab when empty or runs CTokenParser token substitution when non-empty, sets m_nReplyId, computes rect.m_nHeight = textHeight + padding*2 + 5, updates button rect, registers handlers for events 0x5/0x9/0x29/0x1d/0x1e, and stores the button via bounds-checked operator[] (asserting line 0x72b in exobase.h).
 * 4. Commits m_oidOwner/m_oidSpeaker, populates and resets selection on m_listBox, updates panel state fields (m_nFieldA14 = -1), calls UpdateLayout(0), sets both scroll floats to 0.5f, and sets dirty bit 0x2 on m_listBox.m_nFlags38.
 * 
 * Compiler codegen notes:
 * Using delete[] in ~CExoArrayListLocal emits the EH state -1 write and triggers hoisting or ebp, -1; passing pSpeaker->GetGender() directly and caching nReplyId/pInternal/rFlags match all 249 instructions with stack_delta=0.
 */

#include "je_common.h"

extern "C" void free(void* pBlock);

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal();
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    inline bool IsEmpty() const { return m_sString == 0 || m_sString[0] == '\0'; }
};

class CExoLocStringLocal {
public:
    int m_nPad00[5];

    CExoStringLocal GetString(int nGender);
};

class CDebugLog {
public:
    void LogAssert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad00[2];
    CDebugLog* m_pDebugLog;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayListLocal {
public:
    int m_nCount;
    int m_nAllocSize;
    T* m_pElements;

    CExoArrayListLocal() : m_nCount(0), m_nAllocSize(0), m_pElements(0) {}
    ~CExoArrayListLocal() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    void SetSize(uint32_t nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebugLog->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGameObject {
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
    virtual int GetGender();
};

class CTokenParser {
public:
    int m_nPad00[3];
    uint8_t m_nContextByte;
    uint8_t m_nPad0D[3];
    int m_nPad10[16];
    CGameObject* m_pSpeaker;
    int m_nField54;
    int m_nField58;

    uint8_t ComputeContextByte();
    void ParseTokens(CExoStringLocal* pText);
};

class CClientExoAppInternal {
public:
    CGameObject* GetObjectById(uint32_t* pOid);
};

class CClientExoApp {
public:
    int m_nPad00[40];
    CClientExoAppInternal* m_pInternal;
    int m_nPadA4[6];
    CTokenParser* m_pTokenParser;
};

extern CClientExoApp* g_pClientExoApp;

class CGuiTextField {
public:
    int m_nData;
    int GetHeight(int nMaxWidth);
};

class CGuiLabelSub {
public:
    int m_nData;
    void SetText(CExoStringLocal* pText);
    void SetTextByStrRef(int nStrRef);
};

class CGuiWidgetSub1F0 {
public:
    int m_nPad00[22];
    CGuiWidgetSub1F0();
};

class CGuiPaddingSub {
public:
    int m_nPad00[27];
    int GetPadding();
};

class CGuiPanelDialog;
typedef void (*GuiEventCallback)(CGuiPanelDialog*, void*);

extern void OnReplyButtonEvent(CGuiPanelDialog* pPanel, void* pEvent);
extern void OnReplyFocusIn(CGuiPanelDialog* pPanel, void* pEvent);
extern void OnReplyFocusOut(CGuiPanelDialog* pPanel, void* pEvent);

class CGuiControlBase {
public:
    int m_nPad04[86];
    CGuiTextField m_text15C;
    int m_nPad160[22];
    CGuiLabelSub m_label1B8;
    int m_nPad1BC[13];

    CGuiControlBase();
    virtual ~CGuiControlBase();
    virtual void SetRect(CGuiRect* pRect);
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
    virtual void SetEnabled(int bEnabled);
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
    virtual void InitFromRect(CGuiRect* pRect, int nStyle);

    void RegisterHandler(int nEventId, CGuiPanelDialog* pOwner, GuiEventCallback pfnCallback);
};

class CGuiTextButton : public CGuiControlBase {
public:
    CGuiWidgetSub1F0 m_sub1F0;
    CGuiPaddingSub m_sub248;

    CGuiTextButton() : CGuiControlBase(), m_sub1F0() {}
    virtual ~CGuiTextButton();
};

class CGuiDialogReplyButton : public CGuiTextButton {
public:
    int m_nReplyId;

    CGuiDialogReplyButton() : CGuiTextButton() {}
    virtual ~CGuiDialogReplyButton();
};

class CGuiListBox {
public:
    int m_nPad00[14];
    uint32_t m_nFlags38;
    int m_nPad3C[297];
    CGuiRect m_rectProto;
    int m_nPad4F0[13];
    int m_nProtoStyle;
    int m_nPad528[4];
    float m_fScrollX;
    float m_fScrollY;

    void SetItems(CExoArrayListLocal<CGuiDialogReplyButton*>* pItems, int a, int b, int c, int d);
    void SetSelection(int nIndex, int bNotify);
};

class CGuiPanelDialog {
public:
    int m_nPad00[53];
    CGuiListBox m_listBox;
    int m_nPad614[251];
    int m_nFieldA00;
    uint32_t m_oidOwner;
    uint32_t m_oidSpeaker;
    int m_nFieldA0C;
    int m_nFieldA10;
    int m_nFieldA14;
    int m_nPadA18[2];
    int m_nDialogMode;
    int m_nFieldA24;

    void UpdateLayout(int bFlag);

    void SetReplies(
        CExoLocStringLocal* pReplies,
        int* pReplyIds,
        uint32_t nReplyCount,
        uint32_t oidSpeaker,
        uint32_t oidOwner,
        int nParam6,
        int bParam7);
};

void CGuiPanelDialog::SetReplies(
    CExoLocStringLocal* pReplies,
    int* pReplyIds,
    uint32_t nReplyCount,
    uint32_t oidSpeaker,
    uint32_t oidOwner,
    int nParam6,
    int bParam7)
{
    if (nReplyCount > 0 && m_nDialogMode != 2) {
        m_nDialogMode = 2;
        UpdateLayout(0);
    }

    CGuiRect rect;
    rect.m_nHeight = 0;
    rect.m_nWidth = 0;
    rect.m_nTop = 0;
    rect.m_nLeft = 0;

    CExoArrayListLocal<CGuiDialogReplyButton*> arrButtons;
    CExoStringLocal sReplyText;

    uint32_t oidTemp = oidSpeaker;
    CClientExoAppInternal* pInternal = g_pClientExoApp->m_pInternal;
    CGameObject* pSpeaker = pInternal->GetObjectById(&oidTemp);

    rect = m_listBox.m_rectProto;
    int nProtoStyle = m_listBox.m_nProtoStyle;
    arrButtons.SetSize(nReplyCount);

    for (uint32_t i = 0; i < nReplyCount; ++i) {
        CGuiDialogReplyButton* pButton = new CGuiDialogReplyButton();
        pButton->InitFromRect(&rect, nProtoStyle);

        sReplyText = pReplies[i].GetString(pSpeaker->GetGender());

        if (sReplyText.IsEmpty()) {
            if (bParam7 != 0) {
                pButton->m_label1B8.SetTextByStrRef(0x4aa);
            } else {
                pButton->m_label1B8.SetTextByStrRef(0x4ab);
            }
        } else {
            CTokenParser* pParser = g_pClientExoApp->m_pTokenParser;
            pParser->m_pSpeaker = pSpeaker;
            pParser->m_nContextByte = pParser->ComputeContextByte();
            pParser->m_nField54 = 0;
            pParser->m_nField58 = 0;
            pParser->ParseTokens(&sReplyText);
            pButton->m_label1B8.SetText(&sReplyText);
        }

        int nReplyId = pReplyIds[i];
        pButton->m_nReplyId = nReplyId;
        int nPad = pButton->m_sub248.GetPadding();
        rect.m_nHeight = pButton->m_text15C.GetHeight(-1) + nPad * 2 + 5;
        pButton->SetRect(&rect);

        pButton->RegisterHandler(0x5, this, OnReplyButtonEvent);
        pButton->RegisterHandler(0x9, this, OnReplyButtonEvent);
        m_nFieldA24 = 0;
        pButton->RegisterHandler(0x29, this, OnReplyButtonEvent);
        pButton->RegisterHandler(0x1d, this, OnReplyFocusIn);
        pButton->RegisterHandler(0x1e, this, OnReplyFocusOut);

        if (i >= nReplyCount) {
            pButton->SetEnabled(0);
        }

        arrButtons[i] = pButton;
    }

    m_oidOwner = oidOwner;
    m_oidSpeaker = oidSpeaker;
    CGuiListBox* pList = &m_listBox;
    pList->SetItems(&arrButtons, 1, 0, 1, 1);
    pList->SetSelection(0, 0);

    m_nFieldA0C = nParam6;
    m_nFieldA10 = bParam7;
    m_nFieldA00 = 0;
    m_nFieldA14 = -1;
    UpdateLayout(0);

    pList->m_fScrollY = 0.5f;
    pList->m_fScrollX = 0.5f;
    uint32_t& rFlags = pList->m_nFlags38;
    rFlags |= 2;
}
