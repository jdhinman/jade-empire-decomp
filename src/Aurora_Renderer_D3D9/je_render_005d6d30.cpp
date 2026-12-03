// Function: je_render_005d6d30
// Address:  0x005d6d30 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:42:22.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6d30
/*
 * Notes:
 * Free cdecl helper in the Aurora renderer subsystem that loads a named resource using an 8-parameter configuration block. It first validates that the C-string resource name szName does not exceed the 16-character CResRef limit via intrinsic strlen; if strlen(szName) > 16, it returns 0 immediately. Otherwise, it implicitly converts szName into a 16-byte CResRef passed by value to construct a 0x1c-byte stack-allocated CResFile (whose embedded char buffer triggers /GS stack cookie protection, guarded by SEH state 0). It then forwards the remaining eight 32-bit parameters (a2..a9) to CResFile::Load, saves the return value in esi, destroys the CResFile (SEH state -1), validates the security cookie, and returns the load result. Modders debugging missing or truncated renderer resource names should note the strict 16-character ResRef length check.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" uint32_t __cdecl strlen(const char* s);

class CResRef {
public:
    CResRef(const char* szName);
    char m_szResRef[16];
};

class CResFile {
public:
    CResFile(CResRef resRef, int32_t nFlags);
    ~CResFile();
    int32_t Load(int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9);

    uint32_t m_pad00[3];
    char m_szName[16];
};

int32_t __cdecl LoadResFile(const char* szName, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9) {
    if (strlen(szName) > 16) {
        return 0;
    }
    CResFile res(szName, 0);
    return res.Load(a2, a3, a4, a5, a6, a7, a8, a9);
}
