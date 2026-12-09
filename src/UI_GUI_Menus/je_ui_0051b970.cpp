// Function: je_ui_0051b970
// Address:  0x0051b970 (753 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:44:58.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051b970
/*
 * Notes:
 * CGuiPanel::StartLoadFromLayout(const CResRef& resRef) initiates loading a GUI panel layout from a BioWare GUI GFF resource (type `0x7ff`, header `"GUI "`), parsing panel geometry, color, border/background, alpha, and control list.
 * 
 * Parameters & Key Offsets:
 * - `resRef` (`const CResRef&`): 16-byte resource reference naming the GUI layout file.
 * - `this` (`CGuiPanel*`): `m_Extent` (`+0x04`, 16-byte `CGuiExtent` with `m_nWidth` at `+0x0c` and `m_nHeight` at `+0x10`), `m_sName` (`+0x1c`, `CExoString`), `m_pLayoutGff` (`+0x3c`, `CResGFF*`), `m_nControlList` (`+0x40`), `m_nFlags` (`+0x48`, bit 0 marks load-started), `m_vColor` (`+0x54`, `CVector3`), and `m_pBorder` (`+0x60`, `CGuiBorder*` with `m_Background` at `+0x58`).
 * - `g_pExoBase` (`CExoBaseGlobals*`): `m_pDebug` (`+0x08`) used for `WriteToErrorFile` diagnostics referencing `".\\cgui.cpp"` lines `0x2b9` and `0x2ef`.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against re-entrant loads (`m_nFlags & 1`), logging `"CGuiPanel::StartLoadFromLayout - already started load"` and returning early.
 * 2. Allocates a `0xa0`-byte `CResGFF(0x7ff, "GUI ", resRef)` stored in `m_pLayoutGff` and calls virtual `Demand()` (vtable `+0x4`). On failure, logs `"CGuiPanel::StartLoadFromLayout - can not demand resource"`, deletes `m_pLayoutGff`, clears it to null, and returns.
 * 3. Formats `m_sName = CExoString("CGuiPanel.") + resRef.GetResRefStr()`, emits it to Win32 `OutputDebugStringA` bracketed by newlines, reads the top-level GFF struct, loads `m_Extent`, and reads `"COLOR"` (default `(-1, -1, -1)`).
 * 4. If a `"BORDER"` substruct exists, invokes `m_pBorder->LoadFromGff(pGff, &nRootStruct, "BORDER")` (vtable `+0x10`) and sets its rect to `(0, 0, m_nWidth, m_nHeight)` (vtable `+0x4`); otherwise reads `"BACKGROUND"` (default `""`) into `m_pBorder->GetBackground()->SetResRef(...)`.
 * 5. Reads `"ALPHA"` (default `1.0f`) into `SetAlpha()`, fetches the `"CONTROLS"` GFF list into `m_nControlList`, and sets `m_nFlags |= 1`.
 * 
 * Compiler Codegen Notes:
 * - Five C++ EH unwind states (state 0 for `new CResGFF`, states 1–3 for `CExoString` concatenation temporaries, state 4 for implicit `CExoString("BORDER")`).
 * - Caching `CResGFF* pGff` in a local keeps it in `edi` across all GFF reads; calling `m_pBorder->GetBackground()->SetResRef(...)` (with an inline single-arg wrapper forwarding flag `0`) computes `&m_pBorder->m_Background` in `ebx` before `ReadFieldRESREF` and pushes `0` afterward.
 */

extern "C" {
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
}

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct CRect {
    int left;
    int top;
    int right;
    int bottom;
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
    const char* CStr() const;
};

struct CResRef {
    char m_resRef[16];

    CResRef(const char* szName);
    const char* GetResRefStr() const;
};

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

struct CResGFF {
    unsigned char m_pad00[0x9c];

    CResGFF(unsigned short wResType, const char* szFileType, const CResRef& resRef);
    virtual ~CResGFF();
    virtual int Demand();

    int GetTopLevelStruct(int* pStruct);
    int GetList(int* pList, int* pStruct, const char* szField);
    int GetStructFromStruct(int* pOutStruct, int* pParentStruct, const char* szField);
    float ReadFieldFLOAT(int* pStruct, const char* szField, int* pSuccess, float fDefault);
    CResRef ReadFieldRESREF(int* pStruct, const char* szField, int* pSuccess, const CResRef& resDefault);
    CVector3 ReadFieldVECTOR(int* pStruct, const char* szField, int* pSuccess, const CVector3& vDefault);
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    void LoadFromGff(CResGFF* pGff, int* pStruct);
};

struct CGuiBackground {
    void SetResRef(const CResRef& resRef, int nFlag);
    void SetResRef(const CResRef& resRef) {
        SetResRef(resRef, 0);
    }
};

struct CGuiBorder {
    unsigned char m_pad00[0x54];
    CGuiBackground m_Background;

    CGuiBackground* GetBackground() {
        return &m_Background;
    }

    virtual void VFunc00();
    virtual void SetRect(CRect* pRect);
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void LoadFromGff(CResGFF* pGff, int* pStruct, const CExoString& sField);
};

struct CGuiPanel {
    unsigned char m_pad00[0x04];
    CGuiExtent m_Extent;
    unsigned char m_pad14[0x08];
    CExoString m_sName;
    unsigned char m_pad28[0x14];
    CResGFF* m_pLayoutGff;
    int m_nControlList;
    unsigned char m_pad44[0x04];
    unsigned int m_nFlags;
    unsigned char m_pad4C[0x08];
    CVector3 m_vColor;
    CGuiBorder* m_pBorder;

    void SetAlpha(float fAlpha);
    void StartLoadFromLayout(const CResRef& resRef);
};

void CGuiPanel::StartLoadFromLayout(const CResRef& resRef) {
    if (m_nFlags & 1) {
        g_pExoBase->m_pDebug->WriteToErrorFile(0x2b9, ".\\cgui.cpp", "CGuiPanel::StartLoadFromLayout - already started load");
        return;
    }

    CResGFF* pGff = new CResGFF(0x7ff, "GUI ", resRef);
    m_pLayoutGff = pGff;
    if (pGff->Demand()) {
        int nRootStruct = -1;
        int nBorderStruct = -1;

        m_sName = CExoString("CGuiPanel.") + resRef.GetResRefStr();
        OutputDebugStringA("\n");
        OutputDebugStringA(m_sName.CStr());
        OutputDebugStringA("\n");

        pGff->GetTopLevelStruct(&nRootStruct);
        m_Extent.LoadFromGff(pGff, &nRootStruct);

        int bSuccess;
        m_vColor = pGff->ReadFieldVECTOR(&nRootStruct, "COLOR", &bSuccess, CVector3(-1.0f, -1.0f, -1.0f));

        if (pGff->GetStructFromStruct(&nBorderStruct, &nRootStruct, "BORDER")) {
            m_pBorder->LoadFromGff(pGff, &nRootStruct, "BORDER");
            CRect rect;
            rect.left = 0;
            rect.top = 0;
            rect.right = m_Extent.m_nWidth;
            rect.bottom = m_Extent.m_nHeight;
            m_pBorder->SetRect(&rect);
        } else {
            m_pBorder->GetBackground()->SetResRef(pGff->ReadFieldRESREF(&nRootStruct, "BACKGROUND", &bSuccess, ""));
        }

        SetAlpha(pGff->ReadFieldFLOAT(&nRootStruct, "ALPHA", &bSuccess, 1.0f));
        pGff->GetList(&m_nControlList, &nRootStruct, "CONTROLS");
        m_nFlags |= 1;
    } else {
        g_pExoBase->m_pDebug->WriteToErrorFile(0x2ef, ".\\cgui.cpp", "CGuiPanel::StartLoadFromLayout - can not demand resource");
        delete m_pLayoutGff;
        m_pLayoutGff = 0;
    }
}
