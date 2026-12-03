// Function: je_crt_00520950
// Address:  0x00520950 (249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:53:29.308Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520950
/*
 * Notes:
 * CPanel520950::LoadWidgets (0x00520950, 249 bytes) loads or binds three consecutive 0xc4-byte embedded polymorphic sub-widgets at offsets +0xa8, +0x16c, and +0x230 within a parent panel/object. For each sub-widget it constructs a block-scoped 12-byte CExoString literal on the stack (reusing the first 12-byte slot across the first two scopes and placing the third in the adjacent slot), invokes the virtual method at vtable offset +0x10 with (a, b, s) under EH states 0, 1, and 2, and destroys the string immediately afterward. Finally it calls FinishLoad(a, b) (0x00520750) on this. Modders customizing this UI panel can override vtable slot +0x10 on the sub-widget class or hook 0x00520750 to adjust post-load layout.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szVal);
    ~CExoString();
};

struct CSubWidget {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void Load(int32_t a, int32_t b, const CExoString& s);

    void CallLoad(int32_t a, int32_t b, const CExoString& s) {
        Load(a, b, s);
    }

    char m_pad[0xc4 - 4];
};

struct CPanel520950 {
    char m_pad0[0xa8];
    CSubWidget m_subA8;
    CSubWidget m_sub16C;
    CSubWidget m_sub230;

    void FinishLoad(int32_t a, int32_t b);
    void LoadWidgets(int32_t a, int32_t b);
};

void CPanel520950::LoadWidgets(int32_t a, int32_t b) {
    {
        CExoString s("a");
        m_subA8.CallLoad(a, b, s);
    }
    {
        CExoString s("b");
        m_sub16C.CallLoad(a, b, s);
    }
    {
        CExoString s("c");
        m_sub230.CallLoad(a, b, s);
    }
    FinishLoad(a, b);
}
