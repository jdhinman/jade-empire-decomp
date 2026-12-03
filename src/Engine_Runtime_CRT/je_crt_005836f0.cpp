// Function: je_crt_005836f0
// Address:  0x005836f0 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:39:13.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005836f0
/*
 * Notes:
 * CPanel5836F0::SetupStrings (0x005836f0, 215 bytes) initializes a UI panel or screen controller by first calling its base initialization helper with -1, then sequentially assigning string labels/assets to three embedded 0x1f0-byte sub-objects located at offsets +0x3bcc, +0x3fac, and +0x3dbc. Each assignment constructs a block-scoped 12-byte CExoString on the stack, passes it by const reference to the sub-object setter under EH states 0, 1, and 2 respectively, and destroys the local immediately afterward (reusing the first 12-byte stack slot across the first two scopes and placing the third in the adjacent slot). Modders customizing this screen layout or its embedded widget strings can intercept the three sub-object setter calls or update the referenced string literals directly.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szVal);
    ~CExoString();
};

struct CSubObj {
    int32_t m_nPad[124];
    void SetName(const CExoString& sName);
};

struct CPanel5836F0 {
    char m_pad0[0x3bcc];
    CSubObj m_obj3BCC;
    CSubObj m_obj3DBC;
    CSubObj m_obj3FAC;

    void InitBase(int32_t nVal);
    void SetupStrings();
};

void CPanel5836F0::SetupStrings() {
    InitBase(-1);
    {
        CExoString s("a");
        m_obj3BCC.SetName(s);
    }
    {
        CExoString s("b");
        m_obj3FAC.SetName(s);
    }
    {
        CExoString s("c");
        m_obj3DBC.SetName(s);
    }
}
