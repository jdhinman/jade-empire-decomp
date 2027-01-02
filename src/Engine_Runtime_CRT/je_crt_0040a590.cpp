// Function: je_crt_0040a590
// Address:  0x0040a590 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:12:01.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a590
/*
 * Notes:
 * Adds a string to a numbered list kept in a settings section, if it is not there already. One stack argument, ret 4; the incoming ecx is never read, so it may be a member that ignores this or a stdcall function. It reads the entry count with 0x00597fd0 (default 0), then for entries 1 to count it formats a key into a 32-byte buffer, reads that key's string with 0x00597f60 and compares it with the argument's text. A zero compare result returns 1 without writing anything. If no entry matches, the count is increased by one, written back with 0x00597ef0, and the new string is written under the new number with 0x00597e00; the function then returns 0. Entry numbers therefore start at 1. The buffer brings in a stack cookie check on both exits. The settings helpers' names and last two parameters are inferred, and the compare function at 0x006b56cc is assumed to be a CRT string compare; only the zero/nonzero test is visible here.
 */

class CExoString {
public:
    char* CStr() const;
};

extern "C" int sprintf(char* szBuffer, const char* szFormat, ...);
extern "C" int _stricmp(const char* szA, const char* szB);

int ReadIniInt(const char* szSection, const char* szKey, int nDefault, const char* szFile, int bCreate);
const char* ReadIniString(const char* szSection, const char* szKey, const char* szDefault, const char* szFile, int bCreate);
void WriteIniInt(const char* szSection, const char* szKey, int nValue, const char* szFile);
void WriteIniString(const char* szSection, const char* szKey, const char* szValue, const char* szFile);

extern const char g_szSection[];
extern const char g_szCountKey[];
extern const char g_szEntryFormat[];
extern const char g_szEmpty[];

class CIniList {
public:
    int AddEntry(const CExoString& sEntry);
};

int CIniList::AddEntry(const CExoString& sEntry) {
    char szKey[32];
    int nCount = ReadIniInt(g_szSection, g_szCountKey, 0, 0, 1);
    for (int i = 0; i < nCount; i++) {
        sprintf(szKey, g_szEntryFormat, i + 1);
        const char* szValue = ReadIniString(g_szSection, szKey, g_szEmpty, 0, 1);
        if (_stricmp(szValue, sEntry.CStr()) == 0) {
            return 1;
        }
    }
    nCount++;
    sprintf(szKey, g_szEntryFormat, nCount);
    WriteIniInt(g_szSection, g_szCountKey, nCount, 0);
    WriteIniString(g_szSection, szKey, sEntry.CStr(), 0);
    return 0;
}
