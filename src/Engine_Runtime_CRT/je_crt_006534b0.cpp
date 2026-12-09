// Function: je_crt_006534b0
// Address:  0x006534b0 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:40:16.583Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006534b0
/*
 * Notes:
 * Constructs a `CExoString` from a null-terminated C string (`const char*`), attaching an optional diagnostic allocation tag and copying the string into a newly allocated buffer subject to the engine's global string memory budget.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CExoString` (12 bytes).
 *   - `+0x00`: `char* m_sString` (heap-allocated null-terminated character buffer, or null if empty).
 *   - `+0x04`: `int m_nBufferLength` (allocated buffer size in bytes including NUL terminator).
 *   - `+0x08`: `int m_nTag` (diagnostic allocation tag, or `-1` when untracked).
 * - `sSource`: source `const char*` (may be null or empty).
 * - Globals: `g_bTrackStringAlloc` (0x007ee6bc), `g_nCurrentStringTag` (0x00769d5c), and `g_nAllocatedStringBytes` (0x007ee6b4).
 * 
 * Algorithm and edge cases:
 * - Initializes `m_sString = 0` and `m_nBufferLength = 0`.
 * - Consumes a one-shot allocation tag: if `g_bTrackStringAlloc == 1`, assigns `g_nCurrentStringTag` and resets `g_bTrackStringAlloc = 0`; otherwise assigns `-1`.
 * - If `sSource` is non-null and `strlen(sSource) > 0`, computes `nAlloc = nLen + 1`. Checks that remaining budget `0x12c0000 - g_nAllocatedStringBytes >= nAlloc` (19,660,800 bytes / ~18.75 MiB cap). If within budget, sets `m_nBufferLength = nAlloc`, allocates via `new char[nAlloc]` (0x006b27aa), and copies `m_nBufferLength` bytes with `memcpy` if allocation succeeds.
 * - Returns `this` in `eax`.
 * 
 * Compiler codegen notes:
 * - Factoring the tag lookup into an inline helper `ConsumeStringAllocTag()` emits a single shared `mov [ebp+0x8], eax` store after `or eax, 0xffffffff` on the untracked branch. Both `strlen` and `memcpy` are emitted inline via `/Oi` (`rep movsd` / `rep movsb`).
 */

extern "C" unsigned int strlen(const char* s);
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

extern int g_bTrackStringAlloc;
extern int g_nCurrentStringTag;
extern int g_nAllocatedStringBytes;

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;

    CExoString(const char* sSource);
};

static inline int ConsumeStringAllocTag() {
    if (g_bTrackStringAlloc == 1) {
        int nTag = g_nCurrentStringTag;
        g_bTrackStringAlloc = 0;
        return nTag;
    }
    return -1;
}

CExoString::CExoString(const char* sSource) {
    m_sString = 0;
    m_nBufferLength = 0;
    m_nTag = ConsumeStringAllocTag();

    if (sSource) {
        int nLen = (int)strlen(sSource);
        if (nLen > 0) {
            int nAlloc = nLen + 1;
            if (0x12c0000 - g_nAllocatedStringBytes >= nAlloc) {
                m_nBufferLength = nAlloc;
                m_sString = new char[nAlloc];
                if (m_sString) {
                    memcpy(m_sString, sSource, m_nBufferLength);
                }
            }
        }
    }
}
