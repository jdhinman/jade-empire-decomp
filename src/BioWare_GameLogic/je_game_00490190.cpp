// Function: je_game_00490190
// Address:  0x00490190 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:51:36.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490190
/*
 * Notes:
 * stdcall routine, ret 8, two unused stack arguments. Builds a temporary CExoString on the stack, asks the manager at g_pExoBase+0x9c to fill or resolve it, and if that lookup returns 0 the function destroys the string and returns -100 (0xffffff9c). On success it passes the string address and -1 to a second global object, destroys the temporary, and returns 0. The unused parameters mean callers may pass context that this helper currently ignores. SEH state 0 covers the live string. Mods that change the lookup manager offset or the -100 failure code will break callers that test for that sentinel. The string is 12 bytes: pointer, length, tag.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;
    CExoString();
    ~CExoString();
};
struct LookupMgr {
    int Lookup(CExoString* pStr);
};
struct OtherMgr {
    void Apply(CExoString* pStr, int nFlag);
};
struct CExoBase {
    char pad[0x9c];
    LookupMgr* m_pLookup;
};
extern CExoBase* g_pExoBase;
extern OtherMgr* g_pOther;
int __stdcall Fn490190(int a, int b) {
    CExoString s;
    CExoBase* pBase = g_pExoBase;
    LookupMgr* pLookup = pBase->m_pLookup;
    if (pLookup->Lookup(&s) == 0) {
        return -100;
    }
    OtherMgr* pOther = g_pOther;
    CExoString* pStr = &s;
    pOther->Apply(pStr, -1);
    return 0;
}
