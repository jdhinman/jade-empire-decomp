// Function: je_crt_0055b2b0
// Address:  0x0055b2b0 (429 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:32:16.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055b2b0
/*
 * Notes:
 * Implements CGuiLoadScreen::SelectRandomLoadImage, which opens the loading-screen 2DA table, randomly selects a row (optionally filtered by category), applies its texture resource to the background panel if no override is active, and records the selected row index.
 * 
 * Parameters & Layout:
 * - __thiscall on CGuiLoadScreen taking (int nFilterCategory) with callee stack cleanup (ret 0x4).
 * - Key load-screen fields: m_pBackgroundPanel (+0x60, with CGuiTexture m_texture at +0x58), m_nCurrentImageIndex (+0x1098), and m_nOverrideImage (+0x10D8).
 * - C2DAWrapper exposes virtual deleting destructor at +0x00 and an embedded C2DATableInterface at +0x1C (GetNumRows at vtable +0x08, GetStringEntry at vtable +0x0C).
 * 
 * Algorithm & Side Effects:
 * - Opens the 2DA via OpenLoadScreen2DA(); returns immediately if null.
 * - If GetNumRows() == 0, deletes p2DA and returns.
 * - If nFilterCategory == 0, picks nSelectedRow = rand() % GetNumRows().
 * - Otherwise scans all rows reading column 2 via GetIntEntry(i, 2, &nRowCategory), collects matching row indices into a local CExoCheckedArray<int>, and if non-empty picks one at random using bounds-checked operator[] (exobase.h:1835).
 * - If nSelectedRow != -1, reads column 1 into a local CExoStringEx sImageName; when m_nOverrideImage == -1, constructs a 16-byte CResRefEx from sImageName and applies it via m_pBackgroundPanel->m_texture.SetTexture(&resRef, 0). Updates m_nCurrentImageIndex = nSelectedRow and deletes p2DA.
 * 
 * Compiler Notes:
 * - Using uint32_t[4] for CResRefEx avoids a /GS stack cookie; defining CExoCheckedArray<T>::Add in the same TU enables MSVC 7.1 escape/alias analysis to overlap aMatchingRows/sImageName and keep m_nNumElements in EBP; early delete+return on empty 2DA reproduces the exact EBX/EDI register coloring.
 */

#include "je_common.h"

extern "C" int __cdecl rand();

class CExoDebugInternal {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoDebug {
    unsigned char m_pad00[0x08];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

class CExoStringEx : public CExoString {
public:
    int m_nMemoryPool;

    CExoStringEx();
    ~CExoStringEx();
};

class CResRefEx {
public:
    uint32_t m_nData[4];

    CResRefEx(const CExoStringEx& sName);
};

template <class T>
class CExoCheckedArray {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    CExoCheckedArray() : m_nNumElements(0), m_nArraySize(0), m_pElements(0) {}
    ~CExoCheckedArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    __declspec(noinline) void Add(const T& item) {
        if (m_nNumElements == m_nArraySize) {
            int nNew = m_nArraySize ? m_nArraySize * 2 : 8;
            T* pNew = new T[nNew];
            for (int i = 0; i < m_nNumElements; ++i) {
                pNew[i] = m_pElements[i];
            }
            if (m_pElements) {
                delete[] m_pElements;
            }
            m_pElements = pNew;
            m_nArraySize = nNew;
        }
        m_pElements[m_nNumElements++] = item;
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoDebug->m_pInternal->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class C2DATableInterface {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int GetNumRows();
    virtual void GetStringEntry(int nRow, int nCol, CExoStringEx* psOut);
};

class C2DAWrapper {
public:
    virtual ~C2DAWrapper();

    unsigned char m_pad04[0x18];
    C2DATableInterface m_table;

    void GetIntEntry(int nRow, int nCol, int* pnOut);
};

class CGuiTexture {
public:
    void SetTexture(CResRefEx* pResRef, int bFlags);
};

class CGuiBackgroundPanel {
public:
    unsigned char m_pad00[0x58];
    CGuiTexture m_texture;
};

class CGuiLoadScreen {
public:
    unsigned char m_pad00[0x60];
    CGuiBackgroundPanel* m_pBackgroundPanel;
    unsigned char m_pad64[0x1034];
    int m_nCurrentImageIndex;
    unsigned char m_pad109C[0x3C];
    int m_nOverrideImage;

    C2DAWrapper* OpenLoadScreen2DA();
    void SelectRandomLoadImage(int nFilterCategory);
};

void CGuiLoadScreen::SelectRandomLoadImage(int nFilterCategory) {
    C2DAWrapper* p2DA = OpenLoadScreen2DA();
    if (!p2DA) {
        return;
    }

    if (p2DA->m_table.GetNumRows() == 0) {
        delete p2DA;
        return;
    }
    {
        int nSelectedRow = -1;
        if (nFilterCategory == 0) {
            nSelectedRow = rand() % p2DA->m_table.GetNumRows();
        } else {
            CExoCheckedArray<int> aMatchingRows;
            int nNumRows = p2DA->m_table.GetNumRows();
            for (int i = 0; i < nNumRows; ++i) {
                int nRowCategory;
                p2DA->GetIntEntry(i, 2, &nRowCategory);
                if (nRowCategory == nFilterCategory) {
                    aMatchingRows.Add(i);
                }
            }
            if (aMatchingRows.m_nNumElements != 0) {
                nSelectedRow = aMatchingRows[rand() % aMatchingRows.m_nNumElements];
            }
        }

        if (nSelectedRow != -1) {
            CExoStringEx sImageName;
            p2DA->m_table.GetStringEntry(nSelectedRow, 1, &sImageName);
            if (m_nOverrideImage == -1) {
                CResRefEx resRef(sImageName);
                CGuiBackgroundPanel* pBg = m_pBackgroundPanel;
                pBg->m_texture.SetTexture(&resRef, 0);
            }
            m_nCurrentImageIndex = nSelectedRow;
        }
    }

    delete p2DA;
}
