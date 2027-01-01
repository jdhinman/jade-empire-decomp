// Function: je_crt_00530600
// Address:  0x00530600 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:53.484Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530600
/*
 * Notes:
 * OnConfirm handles a GUI confirmation event. The first argument is unused. If the event value is less than 1 the function returns immediately with ret 8 and does no work. Otherwise it constructs a temporary CExoString from a global literal and calls Apply on the same object with a pointer to that temporary. The temporary is destroyed before return under an EH frame. Modders changing the confirm action should edit the global name or the Apply method, and should keep the signed less-than-1 test because event value 1 is the confirm path used by the surrounding dialog.
 */

extern const char g_szConfirmName[];
struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    CExoString(const char* s);
    ~CExoString();
};
struct Obj00530600 {
    void Apply(CExoString* pStr);
    void OnConfirm(int nSender, int nEvent);
};
void Obj00530600::OnConfirm(int nSender, int nEvent) {
    if (nEvent < 1) {
        return;
    }
    CExoString s(g_szConfirmName);
    Apply(&s);
}
