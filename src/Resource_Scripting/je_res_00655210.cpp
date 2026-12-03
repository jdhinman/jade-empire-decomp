// Function: je_res_00655210
// Address:  0x00655210 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:16:59.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655210
/*
 * Notes:
 * CResRef::operator=(const char*) (0x00655210, 243 bytes) assigns a C-string resource reference into a 16-byte fixed-width CResRef and returns a copy of *this by value (sret). It first zeroes all 16 bytes via intrinsic memset(m_szResRef, 0, 16). When szName is non-null, it loops over characters until the NUL terminator; if the index reaches 16, it formats a diagnostic CExoString (0x00653fc0) under EH state 0, invokes g_pDebugRoot->m_pAssert->AssertFail(0x39d, file, sMsg.CStr()), and stops copying (truncating to 16 bytes). Each copied byte in the ASCII lowercase range (0x61..0x7a) is converted to uppercase by subtracting 0x20. Modders creating custom assets must keep resource reference filenames at 16 characters or fewer to avoid truncation and debug assertions.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" void* memset(void* dst, int val, uint32_t count);

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    ~CExoString();
    const char* CStr();
    void __cdecl Format(const char* szFmt, ...);
};

struct CAssertHandler {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CDebugRoot {
    int32_t m_nPad00;
    int32_t m_nPad04;
    CAssertHandler* m_pAssert;
};

extern CDebugRoot* g_pDebugRoot;

struct CResRef {
    uint8_t m_szResRef[16];

    CResRef operator=(const char* szName);
};

CResRef CResRef::operator=(const char* szName) {
    memset(m_szResRef, 0, 16);
    if (szName != 0) {
        uint32_t i = 0;
        while (szName[i] != 0) {
            if (i >= 16) {
                CExoString sMsg;
                sMsg.Format("ResRef %s too long", szName);
                CAssertHandler* pAssert = g_pDebugRoot->m_pAssert;
                pAssert->AssertFail(0x39d, "ExoResRef.cpp", sMsg.CStr());
                break;
            }
            uint8_t c = (uint8_t)szName[i];
            m_szResRef[i] = c;
            if (c > 0x60 && c < 0x7b) {
                m_szResRef[i] = c - 0x20;
            }
            ++i;
        }
    }
    return *this;
}
