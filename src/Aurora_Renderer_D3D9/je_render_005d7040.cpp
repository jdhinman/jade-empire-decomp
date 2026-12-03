// Function: je_render_005d7040
// Address:  0x005d7040 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:32:04.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d7040
/*
 * Notes:
 * Free cdecl helper function in the Aurora renderer subsystem that constructs a prefixed file path and delegates opening it to the global file manager. It allocates three 12-byte CExoString slots on the stack (36 bytes total): sPath (SEH state 0), a temporary converted from the C-string argument szName (SEH state 1), and the concatenation result returned by value via hidden sret from CExoString::operator+ (SEH state 2). After assigning the prefix literal to sPath and concatenating szName, it destroys both temporaries in reverse order and invokes g_pFileManager->OpenFile(sPath, nParam2, 0, 1). Finally, it saves the return value in esi, destroys sPath (SEH state -1), and returns the handle or status code. Modders can hook this function to redirect or override renderer asset paths at load time.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const char* szText);
    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;

    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CFileManager {
public:
    int32_t OpenFile(const CExoString& sPath, int32_t nParam2, int32_t nParam3, int32_t nParam4);
};

extern CFileManager* g_pFileManager;

int32_t __cdecl OpenPrefixedFile(const char* szName, int32_t nParam2) {
    CExoString sPath;
    sPath = "data\\";
    sPath = sPath + szName;
    return g_pFileManager->OpenFile(sPath, nParam2, 0, 1);
}
