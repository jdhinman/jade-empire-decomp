// Function: je_crt_00525e90
// Address:  0x00525e90 (737 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:23:07.470Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00525e90
/*
 * Notes:
 * Subsystem & Role:
 * CGUIFileSelectPanel::PopulateDirectory populates a GUI directory/file selection dialog panel's listbox with clickable CGUIButton entries enumerated from a target directory path, optionally setting the panel title text.
 * 
 * Parameters & Key Offsets:
 * - this (CGUIFileSelectPanel*): +0x04 m_Extent (CGUIExtent, 16 bytes), +0x47c m_TitleText (CGUIText), +0x4b4 m_ListBox (CGUIListBox, containing m_ItemExtent at +0x4e0 / panel +0x994 and m_nItemFont at +0x524 / panel +0x9d8), +0xa08 m_sDirectory (CExoString).
 * - szDir (const char*): directory path opened by CExoFileList and stored in m_sDirectory.
 * - szTitle (const char*): optional title string; when non-null, wrapped in CExoString and applied to m_TitleText.
 * - Allocated CGUIButton (0x2c4 bytes): +0x04 m_Extent, +0x1c4 m_HiliteBorder (CGUIBorder, style field +0x00 set to 4, edge/corner textures set to "ui_reddrk"), +0x28c m_Text (CGUIText), vtable +0x04 SetExtent and +0x6c InitButton.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs CGUIExtent (zeroed), CExoArrayList<CGUIButton*> aButtons (SEH state 0), and CExoFileList fileList (SEH state 1).
 * 2. Opens szDir via fileList.Open(szDir), records m_sDirectory = szDir, and counts entries via fileList.GetNumEntries(0, 0).
 * 3. If szTitle is non-null, constructs a scoped CExoString(szTitle) (SEH state 2) and applies it to m_TitleText.
 * 4. Resizes aButtons to nCount via SetSize(nCount), copies m_ListBox.m_ItemExtent into extent, and reads m_ListBox.m_nItemFont.
 * 5. Loops i = 0..nCount-1: allocates a 0x2c4-byte CGUIButton (SEH state 3), calls InitButton(&extent, nFont), sets m_HiliteBorder edge/corner textures to CResRef("ui_reddrk") with flag 0 and style 4, reads the next directory entry into a 256-byte stack buffer szEntry, and when szEntry[0] != 0 sets pBtn->m_Text via a scoped CExoString(szEntry) (SEH state 4), clamps extent.m_nHeight = 25 (0x19), calls pBtn->SetExtent(&extent), and stores pBtn in aButtons[i] (with bounds assert line 0x72b).
 * 6. Commits aButtons into m_ListBox via SetItems(&aButtons, 1, 0, 0, 1), resets selection to index 0 via SetSelectedIndex(0, 0), refreshes panel layout via SetExtent(&m_Extent), and unwinds fileList and aButtons with /GS cookie verification.
 * 
 * Compiler Codegen Notes:
 * The 256-byte szEntry buffer activates MSVC 7.1 /GS stack cookie protection (+0x178) and buffer-first stack layout; keeping CExoFileList's trailing 8 bytes as int fields (rather than char[]) prevents /GS from reordering fileList above CExoResRef temporaries, producing 100% identical 0x16c frame offsets and 201/201 instruction parity.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;

    inline CExoDebug* GetDebug() { return m_pDebug; }
};

extern CExoBase* g_pExoBase;

struct CExoStringObj {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nStrRef;

    CExoStringObj(const char* szStr);
    ~CExoStringObj();
    CExoStringObj& operator=(const char* szStr);
};

struct CExoResRef {
    char m_aResRef[16];

    CExoResRef(const char* szStr);
};

struct CExoFileList {
    void* m_pHandle;
    int m_nPad04;
    int m_nPad08;

    CExoFileList();
    ~CExoFileList();

    void Open(const char* szPath);
    int GetNumEntries(int nArg1, int nArg2);
    int GetNextEntry(char* szOut, int nArg2, int nOffset, int nArg4);
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pData;

    inline CExoArrayList() : m_nNum(0), m_nAllocated(0), m_pData(0) {}
    inline ~CExoArrayList() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    void SetSize(int nSize);

    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetDebug()->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CGUIExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    inline CGUIExtent() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

struct CGUIBorder {
    int m_nStyle;                       // +0x00
    unsigned char m_pad04[0x54];        // total 0x58

    void SetEdgeTexture(const CExoResRef* pTex, int nFlags);
    void SetCornerTexture(const CExoResRef* pTex, int nFlags);
};

struct CGUIText {
    unsigned char m_pad00[0x38];

    void SetString(const CExoStringObj* pStr);
};

struct CGUIButton {
    CGUIExtent m_Extent;                // +0x04..+0x13
    unsigned char m_pad14[0x1b0];       // +0x14..+0x1c3
    CGUIBorder m_HiliteBorder;          // +0x1c4..+0x21b
    unsigned char m_pad21c[0x70];       // +0x21c..+0x28b
    CGUIText m_Text;                    // +0x28c..+0x2c3 (total size 0x2c4)

    CGUIButton();

    virtual void VFunc00();             // +0x00
    virtual void SetExtent(const CGUIExtent* pExtent); // +0x04
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void InitButton(const CGUIExtent* pExtent, int nFont); // +0x6c
};

struct CGUIListBox {
    unsigned char m_pad000[0x4e0];      // +0x000..+0x4df (at panel +0x4b4..+0x993)
    CGUIExtent m_ItemExtent;            // +0x4e0..+0x4ef (at panel +0x994..+0x9a3)
    unsigned char m_pad4f0[0x34];       // +0x4f0..+0x523 (at panel +0x9a4..+0x9d7)
    int m_nItemFont;                    // +0x524 (at panel +0x9d8)

    void SetItems(CExoArrayList<CGUIButton*>* pItems, int bArg1, int bArg2, int bArg3, int bArg4);
    void SetSelectedIndex(int nIndex, int bNotify);
};

struct CGUIFileSelectPanel {
    CGUIExtent m_Extent;                // +0x04..+0x13
    unsigned char m_pad14[0x468];       // +0x14..+0x47b
    CGUIText m_TitleText;               // +0x47c..+0x4b3
    CGUIListBox m_ListBox;              // +0x4b4..+0x9db
    unsigned char m_pad9dc[0x2c];       // +0x9dc..+0xa07
    CExoStringObj m_sDirectory;         // +0xa08..+0xa13

    virtual void VFunc00();             // +0x00
    virtual void SetExtent(const CGUIExtent* pExtent); // +0x04

    void PopulateDirectory(const char* szDir, const char* szTitle);
};

void CGUIFileSelectPanel::PopulateDirectory(const char* szDir, const char* szTitle) {
    CGUIExtent extent;
    CExoArrayList<CGUIButton*> aButtons;
    CExoFileList fileList;

    fileList.Open(szDir);
    m_sDirectory = szDir;

    int nCount = fileList.GetNumEntries(0, 0);
    if (szTitle != 0) {
        CExoStringObj sTitle(szTitle);
        m_TitleText.SetString(&sTitle);
    }

    aButtons.SetSize(nCount);

    extent = m_ListBox.m_ItemExtent;
    int nFont = m_ListBox.m_nItemFont;
    int nOffset = 0;

    for (int i = 0; i < nCount; ++i) {
        CGUIButton* pBtn = new CGUIButton();
        pBtn->InitButton(&extent, nFont);

        CExoResRef resEdge("ui_reddrk");
        pBtn->m_HiliteBorder.SetEdgeTexture(&resEdge, 0);
        CExoResRef resCorner("ui_reddrk");
        pBtn->m_HiliteBorder.SetCornerTexture(&resCorner, 0);
        pBtn->m_HiliteBorder.m_nStyle = 4;

        char szEntry[256];
        nOffset = fileList.GetNextEntry(szEntry, 0, nOffset, 0);
        if (szEntry[0] != 0) {
            {
                CExoStringObj sEntry(szEntry);
                pBtn->m_Text.SetString(&sEntry);
            }
            extent.m_nHeight = 0x19;
            pBtn->SetExtent(&extent);
            aButtons[i] = pBtn;
        }
    }

    m_ListBox.SetItems(&aButtons, 1, 0, 0, 1);
    m_ListBox.SetSelectedIndex(0, 0);

    extent = m_Extent;
    SetExtent(&extent);
}
