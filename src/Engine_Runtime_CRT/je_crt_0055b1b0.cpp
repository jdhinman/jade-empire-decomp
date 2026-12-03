// Function: je_crt_0055b1b0
// Address:  0x0055b1b0 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:09:58.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055b1b0
/*
 * Notes:
 * Dialog completion handler for a GUI panel (e.g., save/load or resource-selection screen). It obtains the active dialog via GetDialog(), returns immediately if none is open, and reads the entered string into a local CExoString via virtual slot +0x0c on the dialog's input sub-object at +0x1c. When bFlag is non-zero (success/confirm), it converts the string to a CResRef, appends it to the panel's list at +0x10a0, and refreshes the companion view at +0x10ac. Otherwise, if the string is non-empty, it displays an error string via ShowError() and clears flag bit 0x2 on three child controls (+0x528, +0x10c, +0x338). Finally it deletes the dialog via its virtual scalar deleting destructor.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const char* sz);
    ~CExoString();

    int32_t IsEmpty() const {
        return m_sString == 0 || m_sString[0] == '\0';
    }
};

struct CResRef {
    uint32_t m_a[4];
    CResRef(const CExoString& s);
};

struct CSub1C {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C(int32_t nArg, int32_t nFlag, CExoString* psOut);
};

struct CDialog {
    virtual ~CDialog();
    char m_pad4[0x1c - 4];
    CSub1C m_sub1C;
};

struct CResRefArray {
    void Add(const CResRef& res);
};

struct CSub10AC {
    void Update();
};

struct CPanel {
    char m_pad0[0x10c];
    uint32_t m_n10C;
    char m_pad110[0x338 - 0x110];
    uint32_t m_n338;
    char m_pad33C[0x528 - 0x33c];
    uint32_t m_n528;
    char m_pad52C[0x10a0 - 0x52c];
    CResRefArray m_arr10A0;
    char m_pad10A1[0x10ac - 0x10a1];
    CSub10AC m_sub10AC;

    CDialog* GetDialog();
    void ShowError(const CExoString& sErr);
    void HandleDialog(int32_t nArg1, int32_t bFlag);
};

void CPanel::HandleDialog(int32_t nArg1, int32_t bFlag) {
    CDialog* pDlg = GetDialog();
    if (pDlg == 0) {
        return;
    }
    CExoString sText;
    pDlg->m_sub1C.V0C(nArg1, 1, &sText);
    if (bFlag != 0) {
        CResRef res(sText);
        m_arr10A0.Add(res);
        m_sub10AC.Update();
    } else if (!sText.IsEmpty()) {
        CExoString sErr("err");
        ShowError(sErr);
        m_n528 &= ~2u;
        m_n10C &= ~2u;
        m_n338 &= ~2u;
    }
    delete pDlg;
}
