// Function: je_ui_0044ad50
// Address:  0x0044ad50 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:29:25.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044ad50
/*
 * Notes:
 * This UI helper builds and displays a module status or diagnostic dialog/overlay. It retrieves the active CModule* from g_pEngine->GetSubA0()->GetModule() (+0xa0), converts the module CResRef at +0x0c to a C-string via CResRef::GetString(), multiplies the global integer counter by a constant float scale factor (promoted to double for varargs CExoString::Format), and formats the resulting text into sMsg. It then constructs three CExoString label/button strings (s3, s2, s1) and passes them along with sMsg and mode 0 to ShowDialog before unwinding all four CExoString instances under structured exception handling.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();

    void __cdecl Format(const char* szFmt, ...);
};

struct CResRef {
    char m_szResRef[16];

    const char* GetString() const;
};

struct CModule {
    int32_t m_pad00[3];
    CResRef m_resRef0C;
};

struct CSubA0 {
    CModule* GetModule();
};

struct CEngine {
    char m_pad0[0xa0];
    CSubA0* m_pSubA0;

    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;
extern int32_t g_nCount;

struct CUIDebug {
    void ShowDialog(int32_t nMode, const CExoString& sMsg, const CExoString& s1, const CExoString& s2, const CExoString& s3);
    void ShowStats();
};

void CUIDebug::ShowStats() {
    CExoString sMsg;
    CModule* pMod = g_pEngine->GetSubA0()->GetModule();
    sMsg.Format("%s %.2f", pMod->m_resRef0C.GetString(), (float)g_nCount * 0.5f);
    CExoString s3("s3");
    CExoString s2("s2");
    CExoString s1("s1");
    ShowDialog(0, sMsg, s1, s2, s3);
}
