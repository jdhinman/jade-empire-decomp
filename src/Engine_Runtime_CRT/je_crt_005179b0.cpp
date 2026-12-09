// Function: je_crt_005179b0
// Address:  0x005179b0 (687 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:54:02.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005179b0
/*
 * Notes:
 * CAreaMap::LoadFrom2DA(int nRow) (0x005179b0, careamap.cpp) loads minimap geometry, scaling, texture, title string, and region identifier for an area from the global 2DA table array entry 0x14 (20, minimap 2DA).
 * 
 * Parameters & Key Struct Offsets:
 * - this (CAreaMap*):
 *   - +0x00d4: m_mapWidget (embedded UI widget with virtual SetRect(const CAreaMapRect*) at vtable +0x04)
 *   - +0x0a90: m_nMapFlags (2DA column 17)
 *   - +0x0aa8: m_fZoom (2DA column 20)
 *   - +0x0aac: m_nMinX (2DA column 3)
 *   - +0x0ab0: m_nMaxY (2DA column 4)
 *   - +0x0ab4: m_fScale (2DA column 15)
 *   - +0x0ac0: m_nRegionId (2DA column 19)
 * - nRow (int): row index in the minimap 2DA table.
 * 
 * Algorithm & Side Effects:
 * 1. Bounds-checks (*g_pp2DATables)->m_nCount <= 0x14 (asserting via exobase.h line 0x72b) and fetches C2DA* p2DA = m_pElements[0x14].
 * 2. Calls virtual p2DA->m_base.GetNumRows() (vtable at C2DA +0x1c, slot +0x08). If GetNumRows() <= nRow, logs "Trying to get the minimap of an area not in the mini map 2da" at careamap.cpp line 0x47c and returns early.
 * 3. Reads columns 3 (MinX), 4 (MaxY), 5 (MaxX -> nWidth = MaxX - MinX), 6 (MinY -> nHeight = MaxY - MinY), 15 (scale), 17 (flags), and 20 (zoom), defaulting missing entries to 0 / 0.0f.
 * 4. Scales nWidth and nHeight by m_fScale (truncating to int) and passes CAreaMapRect(0, 0, nWidth, nHeight) to m_mapWidget.SetRect.
 * 5. Fetches column 2 string into a local 12-byte CAreaExoString, constructs a 16-byte CResRef, and calls SetMapTexture. Fetches column 1 string and passes it by value to SetMapTitle, then reads column 19 into m_nRegionId.
 * 
 * Codegen & Edge Cases:
 * - Using `if (GetINTEntry(...)) return nVal; return 0;` (which MSVC 7.1 if-converts to `neg/sbb/and`) and `if (!GetFLOATEntry(...)) return 0.0f; return fVal;` reproduces the exact CFG weighting, `ebp`/`ebx` callee-saved coloring, and branch layout.
 * - The 16-byte `CResRef` char buffer triggers `/GS` stack cookie protection, and the two local 12-byte `CAreaExoString` objects establish the 2-state C++ EH frame.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CAreaExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CAreaExoString();
    CAreaExoString(const CAreaExoString& other);
    ~CAreaExoString();
};

struct CResRef {
    char m_szResRef[16];

    CResRef(const CAreaExoString* pString);
};

struct CAreaMapRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

struct C2DABase {
    virtual void Dtor();
    virtual void Reserved04();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CAreaExoString* pOut);
};

struct C2DA {
    unsigned char m_pad00[0x1c];
    C2DABase m_base;

    int GetINTEntry(int nRow, int nCol, int* pOut);
    int GetFLOATEntry(int nRow, int nCol, float* pOut);

    int GetIntDefault0(int nRow, int nCol) {
        int nVal;
        if (GetINTEntry(nRow, nCol, &nVal)) return nVal;
        return 0;
    }

    float GetFloatDefault0(int nRow, int nCol) {
        float fVal;
        if (!GetFLOATEntry(nRow, nCol, &fVal)) return 0.0f;
        return fVal;
    }
};

struct C2DAArray {
    unsigned char m_pad00[0x04];
    int m_nCount;
    unsigned char m_pad08[0x04];
    C2DA** m_pElements;

    C2DA* operator[](int nIndex) {
        if (m_nCount <= nIndex) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern C2DAArray** g_pp2DATables;

struct CAreaMapWidget {
    virtual void Dtor();
    virtual void SetRect(const CAreaMapRect* pRect);
};

struct CAreaMap {
    unsigned char m_pad00[0xd4];
    CAreaMapWidget m_mapWidget;
    unsigned char m_padD8[0x9b8];
    int m_nMapFlags;    // 0xa90
    unsigned char m_padA94[0x14];
    float m_fZoom;      // 0xaa8
    int m_nMinX;        // 0xaac
    int m_nMaxY;        // 0xab0
    float m_fScale;     // 0xab4
    unsigned char m_padAB8[0x08];
    int m_nRegionId;    // 0xac0

    void SetMapTexture(const CResRef* pResRef);
    void SetMapTitle(CAreaExoString sTitle);

    void LoadFrom2DA(int nRow);
};

void CAreaMap::LoadFrom2DA(int nRow) {
    C2DA* p2DA = (**g_pp2DATables)[0x14];
    if (p2DA->m_base.GetNumRows() <= nRow) {
        g_pExoBase->m_pDebug->LogError(
            0x47c,
            ".\\careamap.cpp",
            "Trying to get the minimap of an area not in the mini map 2da");
        return;
    }

    m_nMinX = p2DA->GetIntDefault0(nRow, 3);
    m_nMaxY = p2DA->GetIntDefault0(nRow, 4);
    int nWidth = p2DA->GetIntDefault0(nRow, 5) - m_nMinX;
    int nHeight = m_nMaxY - p2DA->GetIntDefault0(nRow, 6);
    m_fScale = p2DA->GetFloatDefault0(nRow, 15);
    m_nMapFlags = p2DA->GetIntDefault0(nRow, 17);
    m_fZoom = p2DA->GetFloatDefault0(nRow, 20);

    nWidth = (int)((float)nWidth * m_fScale);
    nHeight = (int)((float)nHeight * m_fScale);
    CAreaMapRect rect;
    rect.m_nLeft = 0;
    rect.m_nTop = 0;
    rect.m_nRight = nWidth;
    rect.m_nBottom = nHeight;
    m_mapWidget.SetRect(&rect);

    CAreaExoString sTexName;
    p2DA->m_base.GetCExoStringEntry(nRow, 2, &sTexName);
    CResRef resTex(&sTexName);
    SetMapTexture(&resTex);

    CAreaExoString sAreaName;
    p2DA->m_base.GetCExoStringEntry(nRow, 1, &sAreaName);
    SetMapTitle(sAreaName);

    m_nRegionId = p2DA->GetIntDefault0(nRow, 19);
}
