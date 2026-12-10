// Function: je_render_006293f0
// Address:  0x006293f0 (365 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:26:39.420Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006293f0
/*
 * Notes:
 * CAurMaterialNames::SetNames frees the four heap-allocated texture/shader channel name strings on a material descriptor and replaces each with a newly allocated copy of the supplied C-string (or a 1-byte empty string when null).
 * 
 * Parameters & Key Offsets:
 * - `this` (`CAurMaterialNames*`, in `ecx`/`ebx`): holds four owned `char*` string pointers at `+0x00` (`m_szDiffuse`), `+0x04` (`m_szBump`), `+0x08` (`m_szSpecular`), and `+0x0c` (`m_szEnvironment`).
 * - `szDiffuse`, `szBump`, `szSpecular`, `szEnvironment` (`const char*`): optional null-terminated source strings (null treated as empty string `""`).
 * 
 * Algorithm & Side Effects:
 * Calls `free()` on all four existing pointers (`+0x00..+0x0c`) with a single batched stack cleanup (`add esp, 0x10`). For each of the four arguments in order, if non-null computes `nLen = strlen(szSrc) + 1`, allocates `malloc(nLen)`, and copies `nLen` bytes via `memcpy` (`rep movsd`/`rep movsb`); if null, allocates `malloc(1)` and copies 1 byte from the shared empty-string sentinel `g_szEmptyString`. Stores the resulting pointers back into `+0x00`, `+0x04`, `+0x08`, and `+0x0c`.
 * 
 * Codegen Notes:
 * Using `__forceinline DuplicateString` with `extern const char g_szEmptyString[1]` prevents constant folding of the null terminator and reproduces all 142 instructions (including the loop alignment `mov edi, edi` at L109) at 100%.
 */

extern const char g_szEmptyString[1];
#include <string.h>

extern "C" {
    void* malloc(unsigned int nSize);
    void free(void* pPtr);
}

static __forceinline char* DuplicateString(const char* szSrc) {
    char* pDst;
    if (szSrc) {
        unsigned int nLen = (unsigned int)strlen(szSrc) + 1;
        pDst = (char*)malloc(nLen);
        memcpy(pDst, szSrc, nLen);
    } else {
        pDst = (char*)malloc(1);
        memcpy(pDst, g_szEmptyString, 1);
    }
    return pDst;
}

class CAurMaterialNames {
public:
    char* m_szDiffuse;
    char* m_szBump;
    char* m_szSpecular;
    char* m_szEnvironment;

    void SetNames(const char* szDiffuse, const char* szBump, const char* szSpecular, const char* szEnvironment);
};

void CAurMaterialNames::SetNames(const char* szDiffuse, const char* szBump, const char* szSpecular, const char* szEnvironment) {
    free(m_szDiffuse);
    free(m_szBump);
    free(m_szSpecular);
    free(m_szEnvironment);

    m_szDiffuse = DuplicateString(szDiffuse);
    m_szBump = DuplicateString(szBump);
    m_szSpecular = DuplicateString(szSpecular);
    m_szEnvironment = DuplicateString(szEnvironment);
}
