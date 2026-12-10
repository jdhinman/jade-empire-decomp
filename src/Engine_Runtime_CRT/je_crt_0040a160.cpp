// Function: je_crt_0040a160
// Address:  0x0040a160 (786 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:58:03.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a160
/*
 * Notes:
 * CAppBase::DoMGEncounter(const CExoString& sArg1, const CExoString& sArg2, int nRowIndex, int nArg4) (Engine_Runtime_CRT / mini-game encounter launcher in cappbase.cpp) loads encounter metadata from mggroupdata.2da, plays the takeoff cutscene movie, displays the encounter background image panel, and configures the encounter confirmation dialog.
 * 
 * Parameters & Key Struct Offsets:
 * - Implicit this pointer (ECX) points to CAppBase (+0xb0 CMovieManager* m_pMovieMgr, +0xb4 CGuiManager* m_pGuiMgr).
 * - Stack arguments: sArg1 ([esp+0x6c]), sArg2 ([esp+0x70]), nRowIndex ([esp+0x74]), nArg4 ([esp+0x78]).
 * - CGuiEncounterDialog (panel ID 0x7): +0x550 CGuiText m_TextButton1, +0x814 CGuiText m_TextButton2, +0x860 CExoString m_sField860, +0x86c CExoString m_sField86C, +0x878 int m_nRowIndex, +0x87c int m_nField87C, +0x880 int m_nField880.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nMessage = -1 and empty CExoStrings sImage and sTakeOff, then allocates C2DA("mggroupdata", 0) (0x84 bytes) and calls Load2DArray().
 * 2. If loaded, queries row nRowIndex for "Message" (int), "Image" (CExoString), and "TakeOff" (CExoString) via short-circuit OR; logs line 0x14bd on read failure or line 0x14c3 if loading failed, then deletes p2DA via its virtual destructor.
 * 3. Calls GetMovieMgr()->PlayMovie(sTakeOff) and logs line 0x14ca if the return value is not -1.
 * 4. Shows panel 0x55 (background image panel), retrieves it, and assigns CResRef(sImage) via SetImage.
 * 5. Shows panel 0x7 (encounter dialog), sets its message STRREF to nMessage, sets button labels to STRREFs 0x8980 and 0x8981, stores nArg4, nRowIndex, sArg1, sArg2, and sets m_nField880 = 1.
 * 
 * Compiler & Codegen Notes:
 * - Compiled under MSVC 7.1 /O2 /EHsc with a 0x4c-byte stack frame and 6 C++ EH unwind states, including conditional destructor bitmask flags (bits 0..2 in EBX) for the three short-circuit CExoString column-name temporaries.
 * - Implicit CResRef("mggroupdata") constructs the by-value parameter directly in the outgoing stack slot (sub esp, 0x10), and inline GetMovieMgr()/GetGuiMgr() getters match the exact callee-saved register assignment (this in ESI, p2DA in EDI).
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
};

struct CResRef {
    char m_szResRef[16];

    CResRef(const char* szName);
    CResRef(const CExoString& sName);
};

struct CExoDebug {
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct C2DA {
    unsigned char m_pad04[0x80];

    C2DA(CResRef resRef, int bFlag);
    virtual ~C2DA();

    int Load2DArray();
    int GetINTEntry(int nRow, const CExoString& sCol, int* pOut);
    int GetCExoStringEntry(int nRow, const CExoString& sCol, CExoString* pOut);
};

struct CMovieManager {
    int PlayMovie(const CResRef& resRef);
};

struct CGuiText {
    unsigned char m_pad00[0x3c];

    void SetTextByStrRef(unsigned int nStrRef);
};

struct CGuiLoadingPanel {
    void SetImage(const CResRef& resRef);
};

struct CGuiEncounterDialog {
    unsigned char m_pad00[0x550];
    CGuiText m_TextButton1;         // +0x550..+0x58b
    unsigned char m_pad58C[0x288];
    CGuiText m_TextButton2;         // +0x814..+0x84f
    unsigned char m_pad850[0x10];
    CExoString m_sField860;         // +0x860
    CExoString m_sField86C;         // +0x86c
    int m_nRowIndex;                // +0x878
    int m_nField87C;                // +0x87c
    int m_nField880;                // +0x880

    void SetMessageStrRef(int nStrRef);
};

struct CGuiManager {
    void ShowPanel(int nPanelId, int bFlag);
    void* GetPanel(int nPanelId);
};

struct CAppBase {
    unsigned char m_pad00[0xb0];
    CMovieManager* m_pMovieMgr;     // +0xb0
    CGuiManager* m_pGuiMgr;         // +0xb4

    CMovieManager* GetMovieMgr() { return m_pMovieMgr; }
    CGuiManager* GetGuiMgr() { return m_pGuiMgr; }
    void DoMGEncounter(const CExoString& sArg1, const CExoString& sArg2, int nRowIndex, int nArg4);
};

void CAppBase::DoMGEncounter(const CExoString& sArg1, const CExoString& sArg2, int nRowIndex, int nArg4) {
    int nMessage = -1;
    CExoString sImage;
    CExoString sTakeOff;

    C2DA* p2DA = new C2DA("mggroupdata", 0);
    if (p2DA && p2DA->Load2DArray()) {
        if (!p2DA->GetINTEntry(nRowIndex, "Message", &nMessage) ||
            !p2DA->GetCExoStringEntry(nRowIndex, "Image", &sImage) ||
            !p2DA->GetCExoStringEntry(nRowIndex, "TakeOff", &sTakeOff)) {
            g_pExoBase->m_pDebug->LogError(0x14bd, ".\\cappbase.cpp",
                "CAppBase::DoMGEncounter(): Could not read data from mggroupdata.2da");
        }
    } else {
        g_pExoBase->m_pDebug->LogError(0x14c3, ".\\cappbase.cpp",
            "CAppBase::DoMGEncounter(): Could not open and load mggroupdata.2da");
    }

    delete p2DA;

    if (GetMovieMgr()->PlayMovie(sTakeOff) != -1) {
        g_pExoBase->m_pDebug->LogError(0x14ca, ".\\cappbase.cpp",
            "CAppBase::DoMGEncounter(): Couldn't play take off movie");
    }

    GetGuiMgr()->ShowPanel(0x55, 0);
    CGuiLoadingPanel* pBgPanel = (CGuiLoadingPanel*)GetGuiMgr()->GetPanel(0x55);
    pBgPanel->SetImage(sImage);

    GetGuiMgr()->ShowPanel(0x7, 0);
    CGuiEncounterDialog* pDlg = (CGuiEncounterDialog*)GetGuiMgr()->GetPanel(0x7);
    pDlg->SetMessageStrRef(nMessage);
    pDlg->m_TextButton1.SetTextByStrRef(0x8980);
    pDlg->m_TextButton2.SetTextByStrRef(0x8981);
    pDlg->m_nField87C = nArg4;
    pDlg->m_nRowIndex = nRowIndex;
    pDlg->m_sField860 = sArg1;
    pDlg->m_sField86C = sArg2;
    pDlg->m_nField880 = 1;
}
