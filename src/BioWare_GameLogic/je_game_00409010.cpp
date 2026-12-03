// Function: je_game_00409010
// Address:  0x00409010 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:17:13.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409010
/*
 * Notes:
 * RefreshResourceTable refreshes an entry in the global Aurora resource manager (g_pExoResMan) by first removing an existing resource table and then re-registering it. In the first block (EH state 0), it constructs a 12-byte stack CExoString from a string literal, passes it by reference to g_pExoResMan->RemoveTable, and destroys the string upon leaving the scope. In the second block (EH state 1), it constructs a second stack CExoString in the adjacent 12-byte stack slot, passes it to g_pExoResMan->AddTable along with flags (0, 0, 1), and destroys the string before unwinding the EH frame. Modders hooking resource-table reloads or override-directory refreshes can intercept the AddTable call to inject custom archive paths or priority flags.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(const char* sz);
    ~CExoString();
};

class CExoResMan {
public:
    void RemoveTable(const CExoString& sName);
    void AddTable(const CExoString& sName, int32_t a, int32_t b, int32_t c);
};

extern CExoResMan* g_pExoResMan;

void RefreshResourceTable() {
    {
        CExoString s1("a");
        g_pExoResMan->RemoveTable(s1);
    }
    {
        CExoString s2("b");
        g_pExoResMan->AddTable(s2, 0, 0, 1);
    }
}
