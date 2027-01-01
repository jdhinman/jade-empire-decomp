// Function: je_crt_00583380
// Address:  0x00583380 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:55.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583380
/*
 * Notes:
 * OnEvent is an always-on GUI callback. Both stack arguments are ignored. The function constructs a temporary CExoString from a global literal, loads the holder at this+0x28, calls virtual slot 0 to obtain a target, and asks that target to apply the string. The temporary is destroyed under an EH frame and the function returns with ret 8. Modders changing this action can replace the global name or the target Apply implementation. The holder pointer is dereferenced without a null check, matching the original engine behavior.
 */

extern const char g_szEvtName[];
struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    CExoString(const char* s);
    ~CExoString();
};
struct GuiTarget {
    void Apply(CExoString* pStr);
};
struct GuiHolder {
    virtual GuiTarget* GetTarget();
};
struct Obj00583380 {
    char m_pad[0x28];
    GuiHolder* m_pHolder;
    void OnEvent(int nSender, int nEvent);
};
void Obj00583380::OnEvent(int nSender, int nEvent) {
    CExoString s(g_szEvtName);
    m_pHolder->GetTarget()->Apply(&s);
}
