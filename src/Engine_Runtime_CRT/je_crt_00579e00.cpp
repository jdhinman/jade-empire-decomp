// Function: je_crt_00579e00
// Address:  0x00579e00 (1664 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:24:47.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579e00
/*
 * Notes:
 * Subsystem & Role:
 * `CPanelStyleMenuImpl::FillQuickLists` (`Engine_Runtime_CRT.cpp`) populates the 10-slot quick-style number, icon, and name list boxes in Jade Empire's Combat Styles menu by matching the player's equipped quick-style IDs against the panel's previously built style entry list.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CPanelStyleMenuImpl*`): owns three `CGUIListBox` controls (size `0x54c` each, prototype item pointer `m_pProtoItem` at `+0x524`): `m_cIconListBox` (`+0x1140`), `m_cNameListBox` (`+0x168c`), and `m_cNumberListBox` (`+0x1bd8`); plus `CExoArrayList<CStyleListEntry*> m_aStyles` at `+0x23f0`.
 * - `CPlayerObject` (retrieved via `g_pAppManager->m_pGameWorld->GetPlayer()`): stores `int m_anQuickStyles[10]` at `+0x810`.
 * - `CStyleListEntry`: `int m_nStyleID` (`+0x00`), `unsigned long m_nNameStrRef` (`+0x78`), and `CExoString m_sIcon` (`+0x80`).
 * - `CGUIButton` (size `0x2c4`): `CGUIExtent m_cExtent` (`+0x04`), `CGUIBorder m_cNormalBorder` (`+0x100`, size `0x58`), `CGUIBorder m_cHiliteBorder` (`+0x1c4`, size `0x58`), and `CGUIText m_cText` (`+0x28c`, size `0x38`, holding `CExoString` at `+0x00`).
 * 
 * Algorithm & Side Effects:
 * If `m_aStyles.GetNum() == 0`, logs `"FillQuickLists(): Style list is empty, call FillStyleLists() first.\n"` via `OutputDebugStringA` and returns immediately. Otherwise pre-allocates three 10-element `CExoArrayList<CGUIButton*>` arrays (`aNumberButtons`, `aIconButtons`, `aNameButtons`) and iterates `i = 0 .. 9`. For each slot, constructs default `CGUIBorder`s (`cNormalBorder`, `cHiliteBorder`) and `CGUIText cText`, searches `m_aStyles` for `pPlayer->m_anQuickStyles[i]`, and allocates three `CGUIButton`s cloned from each list box's prototype: a number button labeled `(i + 1) % 10`, an icon button textured with `pStyle->m_sIcon` (or empty highlight texture `""` if unassigned), and a name button labeled with `pStyle->m_nNameStrRef` (or fallback StrRef `0x1fc13`). Each button registers click (`0x5`, `0x29`) and hover (`0x1d`) callbacks. Finally calls `SetItems` on all three list boxes and destroys the temporary arrays.
 * 
 * Codegen Notes:
 * Local `CResRef` buffers trigger MSVC 7.1 `/GS` security cookie protection (`sub esp, 0x1d4`). Inline `m_aStyles.GetNum() == 0` forces `mov eax,[esi+0x23f0]; cmp eax,ebp` in the prologue, and writing `if (pStyle != 0) cText.SetStrRef(pStyle->m_nNameStrRef); else cText.SetStrRef(0x1fc13);` instead of a ternary preserves exact shared-tail `push` codegen and scratch register phase through the epilogue.
 */

// CPanelStyleMenuImpl::FillQuickLists - BioWare Aurora Engine Combat Style Quick-Slot List Population

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* szOutput);

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(int nVal);
    ~CExoString();
};

class CResRef {
public:
    char m_aResRef[16];

    CResRef();
    CResRef(const CExoString& sStr);
    CResRef(const char* szStr);
};

struct CVector {
    float x;
    float y;
    float z;

    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    CExoArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    int GetNum() const { return m_nNum; }
    void SetSize(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGUIBorder {
    unsigned char m_nPad00[0x58]; // size 0x58

    CGUIBorder(const CResRef& rEdge, const CResRef& rCorner, const CResRef& rFill,
               int nStyle, int nArg5, float fArg6, const CVector& vColor, int nArg8);

    void CopyFrom(const CGUIBorder* pOther);
    void SetFillTexture(const CResRef& rTex, int nArg);
};

struct CGUIText {
    CExoString m_sText;           // +0x00 (gives implicit ~CGUIText -> ~CExoString)
    unsigned char m_nPad0c[0x2c]; // total size 0x38

    CGUIText();

    void CopyFrom(const CGUIText* pOther);
    void SetString(const CExoString& sText);
    void SetStrRef(unsigned long nStrRef);
};

struct CGUIExtent {
    unsigned char m_nPad00[0xfc];
};

typedef void (__cdecl *GUICallbackFn)(void*, int);

class CGUIButton {
public:
    CGUIExtent m_cExtent;          // +0x04 (after vptr)
    CGUIBorder m_cNormalBorder;    // +0x100
    unsigned char m_nPad158[0x6c];
    CGUIBorder m_cHiliteBorder;    // +0x1c4
    unsigned char m_nPad21c[0x70];
    CGUIText m_cText;              // +0x28c (size 0x38 -> ends at 0x2c4!)

    CGUIButton();
    ~CGUIButton();

    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual CGUIButton* GetButton(); // +0x48
    virtual void VSlot4C();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5C();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6C();
    virtual void InitButton(const CGUIExtent* pExtent, const CGUIText* pText,
                            const CGUIBorder* pNormal, const CGUIBorder* pHilite); // +0x70

    void SetCallback(int nEvent, void* pTarget, GUICallbackFn pFn);
};

class CGUIListBox {
public:
    unsigned char m_nPad00[0x524];
    CGUIButton* m_pProtoItem;      // +0x524
    unsigned char m_nPad528[0x24]; // total size 0x54c

    void SetItems(CExoArrayList<CGUIButton*>* pItems, int nCount, int bArg3, int bArg4, int bArg5);
};

struct CStyleListEntry {
    int m_nStyleID;                // +0x00
    unsigned char m_nPad04[0x74];
    unsigned long m_nNameStrRef;   // +0x78
    unsigned char m_nPad7c[0x04];
    CExoString m_sIcon;            // +0x80
};

class CPlayerObject {
public:
    unsigned char m_nPad00[0x810];
    int m_anQuickStyles[10];       // +0x810
};

class CGameWorld {
public:
    CPlayerObject* GetPlayer();
};

class CAppManager {
public:
    unsigned char m_nPad00[0xa0];
    CGameWorld* m_pGameWorld;      // +0xa0
};

extern CAppManager* g_pAppManager;

extern void __cdecl OnQuickStyleClick(void*, int);
extern void __cdecl OnQuickStyleHover(void*, int);

class CPanelStyleMenuImpl {
public:
    unsigned char m_nPad00[0x1140];
    CGUIListBox m_cIconListBox;                  // +0x1140 (proto +0x1664)
    CGUIListBox m_cNameListBox;                  // +0x168c (proto +0x1bb0)
    CGUIListBox m_cNumberListBox;                // +0x1bd8 (proto +0x20fc)
    unsigned char m_nPad2124[0x2cc];
    CExoArrayList<CStyleListEntry*> m_aStyles;   // +0x23f0

    void FillQuickLists();
};

void CPanelStyleMenuImpl::FillQuickLists() {
    if (m_aStyles.GetNum() == 0) {
        OutputDebugStringA("FillQuickLists(): Style list is empty, call FillStyleLists() first.\n");
        return;
    }

    CExoArrayList<CGUIButton*> aNumberButtons;
    CExoArrayList<CGUIButton*> aIconButtons;
    CExoArrayList<CGUIButton*> aNameButtons;

    CPlayerObject* pPlayer = g_pAppManager->m_pGameWorld->GetPlayer();
    aNumberButtons.SetSize(10);
    aIconButtons.SetSize(10);
    aNameButtons.SetSize(10);

    for (int i = 0; i < 10; i++) {
        CStyleListEntry* pStyle = 0;
        CGUIBorder cNormalBorder(CResRef(), CResRef(), CResRef(), 2, 0, 1.0f, CVector(1.0f, 1.0f, 1.0f), 0);
        CGUIBorder cHiliteBorder(CResRef(), CResRef(), CResRef(), 2, 0, 1.0f, CVector(1.0f, 1.0f, 1.0f), 0);
        CGUIText cText;

        int nQuickStyleID = pPlayer->m_anQuickStyles[i];
        for (int j = 0; j < m_aStyles.m_nNum; j++) {
            if (m_aStyles[j]->m_nStyleID == nQuickStyleID) {
                pStyle = m_aStyles[j];
                break;
            }
        }

        CGUIButton* pProto = m_cNumberListBox.m_pProtoItem->GetButton();
        cNormalBorder.CopyFrom(&pProto->m_cNormalBorder);
        cHiliteBorder.CopyFrom(&pProto->m_cNormalBorder);
        cText.CopyFrom(&pProto->m_cText);
        cText.SetString(CExoString((i + 1) % 10));

        CGUIButton* pNumBtn = new CGUIButton();
        pNumBtn->InitButton(&pProto->m_cExtent, &cText, &cNormalBorder, &cHiliteBorder);
        pNumBtn->SetCallback(0x5, this, OnQuickStyleClick);
        pNumBtn->SetCallback(0x29, this, OnQuickStyleClick);
        pNumBtn->SetCallback(0x1d, this, OnQuickStyleHover);
        aNumberButtons[i] = pNumBtn;

        pProto = m_cIconListBox.m_pProtoItem->GetButton();
        cNormalBorder.CopyFrom(&pProto->m_cNormalBorder);
        cHiliteBorder.CopyFrom(&pProto->m_cHiliteBorder);
        if (pStyle != 0) {
            cNormalBorder.SetFillTexture(pStyle->m_sIcon, 0);
            cHiliteBorder.SetFillTexture(pStyle->m_sIcon, 0);
        } else {
            cHiliteBorder.SetFillTexture("", 0);
        }

        CGUIButton* pIconBtn = new CGUIButton();
        pIconBtn->InitButton(&pProto->m_cExtent, &pProto->m_cText, &cNormalBorder, &cHiliteBorder);
        pIconBtn->SetCallback(0x5, this, OnQuickStyleClick);
        pIconBtn->SetCallback(0x29, this, OnQuickStyleClick);
        pIconBtn->SetCallback(0x1d, this, OnQuickStyleHover);
        aIconButtons[i] = pIconBtn;

        pProto = m_cNameListBox.m_pProtoItem->GetButton();
        cNormalBorder.CopyFrom(&pProto->m_cNormalBorder);
        cHiliteBorder.CopyFrom(&pProto->m_cHiliteBorder);
        cText.CopyFrom(&pProto->m_cText);
        if (pStyle != 0) {
            cText.SetStrRef(pStyle->m_nNameStrRef);
        } else {
            cText.SetStrRef(0x1fc13);
        }

        CGUIButton* pNameBtn = new CGUIButton();
        pNameBtn->InitButton(&pProto->m_cExtent, &cText, &cNormalBorder, &cHiliteBorder);
        pNameBtn->SetCallback(0x5, this, OnQuickStyleClick);
        pNameBtn->SetCallback(0x29, this, OnQuickStyleClick);
        pNameBtn->SetCallback(0x1d, this, OnQuickStyleHover);
        aNameButtons[i] = pNameBtn;
    }

    m_cNumberListBox.SetItems(&aNumberButtons, aNumberButtons.m_nNum, 0, 0, 1);
    m_cIconListBox.SetItems(&aIconButtons, aIconButtons.m_nNum, 0, 0, 1);
    m_cNameListBox.SetItems(&aNameButtons, aNameButtons.m_nNum, 0, 0, 1);
}
