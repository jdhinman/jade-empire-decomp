// Function: je_crt_0051edf0
// Address:  0x0051edf0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:47:31.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051edf0
/*
 * Notes:
 * OnEvent handles a two-argument notification on an object that embeds a polymorphic target at +0x1f0. It constructs a 12-byte CExoString on the stack from a global name, then dispatches virtual slot 4 (+0x10) on that embedded target, passing the two integer arguments and the address of the local string. The string is destroyed immediately after the virtual call, before the follow-up method 0x0051eba0 runs with the same two integers. That nested lifetime is required: if the string lived until the end of the function, the destructor would run after the follow-up call and the listing would not match. The method is thiscall, cleans 8 bytes of arguments, and uses an SEH frame so the local string is destroyed if the virtual call throws. Mods that hook the virtual slot must accept a CExoString pointer, not a raw char pointer. The two integer arguments are forwarded unchanged to both the virtual call and the follow-up method.
 */

extern const char g_szEvt51edf0[];
struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    CExoString(const char* s);
    ~CExoString();
};
struct Target51edf0 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void Apply(int a, int b, CExoString* s);
};
struct Obj51edf0 {
    char pad[0x1f0];
    Target51edf0 m_target;
    void Other(int a, int b);
    void OnEvent(int a, int b);
};
void Obj51edf0::OnEvent(int a, int b) {
    {
        CExoString s(g_szEvt51edf0);
        m_target.Apply(a, b, &s);
    }
    Other(a, b);
}
