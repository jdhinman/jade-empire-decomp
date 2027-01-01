// Function: je_crt_00530c80
// Address:  0x00530c80 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:54.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530c80
/*
 * Notes:
 * OnConfirm is the confirmation handler for this panel. It ignores the sender argument and returns immediately when the event value is less than 1. On the confirm path it builds a temporary CExoString from a global literal and calls this object's Apply method with that temporary. The string is destroyed afterwards under an EH frame and the function returns with ret 8. Modders should treat event values below 1 as cancel or release events and keep the Apply callee consistent with this panel, because the surrounding dialog dispatches confirm as event 1.
 */

extern const char g_szConfirmName[];
struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    CExoString(const char* s);
    ~CExoString();
};
struct Obj00530c80 {
    void Apply(CExoString* pStr);
    void OnConfirm(int nSender, int nEvent);
};
void Obj00530c80::OnConfirm(int nSender, int nEvent) {
    if (nEvent < 1) {
        return;
    }
    CExoString s(g_szConfirmName);
    Apply(&s);
}
