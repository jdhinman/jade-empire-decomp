// Function: je_crt_0052d590
// Address:  0x0052d590 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:52.548Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d590
/*
 * Notes:
 * OnEvent is a GUI callback that ignores both of its stack arguments and always runs. It constructs a temporary CExoString from a global literal, loads the holder pointer at this+0x28, calls virtual slot 0 to obtain a target object, and passes the temporary string to that target. The temporary is destroyed afterwards under an EH frame, and the function returns with ret 8. Modders changing this action should hook the global name, the +0x28 holder, or the target Apply method. A null holder pointer is not checked and would fault on the virtual call.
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
struct Obj0052d590 {
    char m_pad[0x28];
    GuiHolder* m_pHolder;
    void OnEvent(int nSender, int nEvent);
};
void Obj0052d590::OnEvent(int nSender, int nEvent) {
    CExoString s(g_szEvtName);
    m_pHolder->GetTarget()->Apply(&s);
}
