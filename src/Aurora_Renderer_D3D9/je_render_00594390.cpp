// Function: je_render_00594390
// Address:  0x00594390 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:20:43.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594390
/*
 * Notes:
 * Resolves a localized renderer or system error string by numeric index into a caller-provided character buffer. First, it checks whether nIndex is in the valid table range [0, 0x10a) (266 entries). If out of bounds, it copies an 8-byte (7-character plus NUL) fallback string into szOut via intrinsic strcpy (compiled to two 32-bit stores) and returns szOut. For valid indices, it constructs a 16-byte CTlkString on the stack (guarded by SEH state 0), obtains the global CTlkTable pointer from g_pEngineApp+0x10, clears the flag byte at CTlkTable+0x0c, and looks up the StrRef stored at g_anErrorStrRefs[nIndex] with flags (1, 1). Finally, it copies the resulting C-string into szOut via intrinsic strcpy, destroys the temporary CTlkString, and returns szOut. Modders can expand or edit the dialog.tlk StrRef entries referenced by this table to customize renderer error messages.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" char* __cdecl strcpy(char* dst, const char* src);

class CTlkString {
public:
    CTlkString();
    ~CTlkString();
    const char* CStr();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
    uint32_t m_nExtra;
};

class CTlkTable {
public:
    uint8_t m_pad00[0x0c];
    uint8_t m_bFlag0C;

    void GetString(uint32_t nStrRef, CTlkString* pOut, int32_t bParam3, int32_t bParam4);
    void FetchString(uint32_t nStrRef, CTlkString* pOut) {
        m_bFlag0C = 0;
        GetString(nStrRef, pOut, 1, 1);
    }
};

struct CEngineApp {
    uint8_t m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CEngineApp* g_pEngineApp;
inline CEngineApp* GetEngineApp() { return g_pEngineApp; }
extern uint32_t g_anErrorStrRefs[];

class CErrorTable {
public:
    char* GetErrorString(int32_t nIndex, char* szOut);
};

char* CErrorTable::GetErrorString(int32_t nIndex, char* szOut) {
    if (nIndex < 0 || nIndex >= 0x10a) {
        strcpy(szOut, "UNKNOWN");
        return szOut;
    }
    CTlkString sText;
    CTlkTable* pTlk = g_pEngineApp->m_pTlkTable;
    pTlk->FetchString(g_anErrorStrRefs[nIndex], &sText);
    strcpy(szOut, sText.CStr());
    return szOut;
}
