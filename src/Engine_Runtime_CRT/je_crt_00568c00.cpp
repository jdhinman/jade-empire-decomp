// Function: je_crt_00568c00
// Address:  0x00568c00 (997 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:56:13.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00568c00
/*
 * Notes:
 * CPanelLoadSave::PopulateSaveList (VA 0x00568C00, 997 bytes, Engine_Runtime_CRT.cpp) enumerates all valid save-game folders under the SAVE:\ directory alias, constructs a CSaveListItem UI widget for each valid save, sorts the collected entries, and populates the panel's list-box control.
 * 
 * Parameters and key structures:
 * - __thiscall on CPanelLoadSave (this in ECX, saved in EBX and [esp+0x1C]).
 * - Key panel fields: m_ListBox at +0x4B4 (CListBoxCtrl), m_TemplateRect at +0x994 (16-byte CGuiRect copied to [esp+0x28]), and m_nFontId at +0x9D8 (copied to [esp+0x24]).
 * - CSaveListItem (allocated 0x4D8 bytes via operator new + ctor 0x00556E70): m_Border (+0x100), m_Label (+0x230), m_Text (+0x28C), m_wszSaveName (+0x2C4, 260-wchar buffer), and m_sFolderName (+0x4CC, CExoStringLocal).
 * - Large /GS-protected stack frame (sub esp, 0x7B4): local CAuroraArray<CSaveListItem*> arrItems (esp+0x10), char szFileName[522] (esp+0x60), WIN32_FIND_DATAA findData (esp+0x26C), and wchar_t wszFileName[522] (esp+0x3AC).
 * 
 * Algorithm and side effects:
 * 1. Resolves "SAVE:\\*" through g_pExoBase->GetAliasList()->ResolveFileName (0x0065B4C0) with type 0xFFFF and flag 0, then opens a Win32 directory search via FindFirstFileA.
 * 2. Iterates matching entries while bMore == 1: skips entries starting with '.' (calling FindNextFileA and continuing); copies cFileName into szFileName and validates it via g_pApp->IsValidSaveFolder (0x00409640).
 * 3. For each valid save: allocates and initializes CSaveListItem (vtable +0x6C InitBounds), sets label text via CExoStringLocal(szFileName, nLen) (0x006535D0 -> 0x00529280), converts UTF-8 szFileName to wide characters via MultiByteToWideChar(CP_UTF8=65001, ..., 522) and copies into m_wszSaveName via wcscpy, temporarily strips any trailing '\\' component via strrchr to assign m_sFolderName, recomputes rect.m_nBottom = m_Label.GetHeight(-1) + m_Border.GetMargin() * 2, updates bounds (vtable +0x04), registers click/select callbacks (events 0x1D and 0x2A via 0x00521F30), and appends the item via inlined CAuroraArray::Add (Assert line 0x77C in "../commoninclude\\exobase.h", doubling growth from 16 via 0x00514680).
 * 4. Closes the search handle via FindClose, sorts arrItems via SortSaveItemList (0x005579A0), binds them to m_ListBox (0x00523C40), selects index 0 (0x00523A40), and frees arrItems.m_pData on exit.
 * 
 * Compiler codegen details:
 * - Inline CExoBaseLocal::GetAliasList() loads m_pAliasList into ECX before pushing ResolveFileName arguments, aligning the loop header so MSVC emits a 1-byte nop instead of 2-byte mov edi, edi (exact 279/279 match).
 */

#include "je_common.h"
#include <windows.h>
#include <string.h>

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal(const char* szStr);
    CExoStringLocal(const char* szStr, int nLen);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    CExoStringLocal& operator=(const char* szStr);
    const char* CStr() const;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoAliasList {
public:
    CExoStringLocal ResolveFileName(const CExoStringLocal& sPath, unsigned short nType, int bFlag);
};

class CExoBaseLocal {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
    CExoAliasList* m_pAliasList;
    CExoAliasList* GetAliasList() const { return m_pAliasList; }
};

extern CExoBaseLocal* g_pExoBase;

class CAppGlobal {
public:
    int IsValidSaveFolder(const CExoStringLocal& sName);
};

extern CAppGlobal* g_pApp;

template <class T>
class CAuroraArray {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pData;

    CAuroraArray() : m_nCount(0), m_nAlloc(0), m_pData(0) {}
    ~CAuroraArray() {
        if (m_pData != 0) {
            operator delete(m_pData);
        }
    }

    void Allocate(int nNewSize);

    void Add(T elem) {
        if (m_nCount > m_nAlloc) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc != 0 ? m_nAlloc * 2 : 16);
        }
        m_pData[m_nCount] = elem;
        m_nCount++;
    }
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

class CBorderInfo {
public:
    int GetMargin();
};

class CTextCtrl {
public:
    void SetText(const CExoStringLocal& sText);
};

class CLabelCtrl {
public:
    int GetHeight(int nMaxWidth);
};

class CPanelLoadSave;

class CSaveListItem {
public:
    int m_nPad04[63];
    CBorderInfo m_Border;
    int m_nPad104[75];
    CLabelCtrl m_Label;
    int m_nPad234[22];
    CTextCtrl m_Text;
    int m_nPad290[13];
    unsigned short m_wszSaveName[260];
    CExoStringLocal m_sFolderName;

    CSaveListItem();

    virtual void VFunc00();
    virtual void SetRect(const CGuiRect* pRect);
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
    virtual void InitBounds(const CGuiRect* pRect, int nFontId);

    void RegisterCallback(int nEventId, CPanelLoadSave* pOwner, void (*pfnCallback)());
};

class CListBoxCtrl {
public:
    void SetItems(CAuroraArray<CSaveListItem*>* pItems, int bA, int bB, int bC, int bD);
    void SelectItem(int nIdx, int bFlag);
};

extern void SortSaveItemList(CAuroraArray<CSaveListItem*>* pItems, int nA, int nB);
extern void OnSaveItemClicked();
extern void OnSaveItemSelected();

class CPanelLoadSave {
public:
    int m_nPad00[301];
    CListBoxCtrl m_ListBox;
    int m_nPad4B8[311];
    CGuiRect m_TemplateRect;
    int m_nPad9A4[13];
    int m_nFontId;

    void PopulateSaveList();
};

void CPanelLoadSave::PopulateSaveList() {
    CAuroraArray<CSaveListItem*> arrItems;
    CGuiRect rect = m_TemplateRect;
    int nFontId = m_nFontId;

    CExoStringLocal sSearchPath("SAVE:\\*");
    sSearchPath = g_pExoBase->GetAliasList()->ResolveFileName(sSearchPath, 0xffff, 0);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(sSearchPath.CStr(), &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        BOOL bMore = 1;
        while (bMore == 1) {
            if (findData.cFileName[0] == '.') {
                bMore = FindNextFileA(hFind, &findData);
                continue;
            }
            char szFileName[522];
            strcpy(szFileName, findData.cFileName);
            int nLen = (int)strlen(szFileName);
            if (g_pApp->IsValidSaveFolder(szFileName)) {
                    CSaveListItem* pItem = new CSaveListItem();
                    pItem->InitBounds(&rect, nFontId);

                    CLabelCtrl* pLabel = &pItem->m_Label;
                    if (pLabel != 0) {
                        CTextCtrl* pText = &pItem->m_Text;
                        if (pText != 0) {
                            pText->SetText(CExoStringLocal(szFileName, nLen));
                        }
                    }

                    wchar_t wszFileName[522];
                    MultiByteToWideChar(65001, 0, szFileName, (int)strlen(szFileName), wszFileName, 522);
                    wszFileName[strlen(szFileName)] = 0;
                    wcscpy((wchar_t*)pItem->m_wszSaveName, wszFileName);

                    char* pSlash = strrchr(szFileName, '\\');
                    if (pSlash != 0) {
                        *pSlash = '\0';
                    }
                    pItem->m_sFolderName = szFileName;
                    if (pSlash != 0) {
                        *pSlash = '\\';
                    }

                    int nMargin = pItem->m_Border.GetMargin();
                    rect.m_nBottom = pLabel->GetHeight(-1) + nMargin * 2;
                    pItem->SetRect(&rect);

                    pItem->RegisterCallback(0x1d, this, OnSaveItemClicked);
                    pItem->RegisterCallback(0x2a, this, OnSaveItemSelected);
                arrItems.Add(pItem);
            }
            bMore = FindNextFileA(hFind, &findData);
        }
        FindClose(hFind);
    }

    SortSaveItemList(&arrItems, 0, 0);
    m_ListBox.SetItems(&arrItems, 1, 0, 0, 1);
    m_ListBox.SelectItem(0, 0);
}
