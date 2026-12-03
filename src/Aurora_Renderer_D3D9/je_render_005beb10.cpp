// Function: je_render_005beb10
// Address:  0x005beb10 (602 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:36:12.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005beb10
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall ASCII animation line parser (VA 0x005BEB10, 602 bytes, ret 0x4) on an Aurora animation object. Parses sequential non-exclusive directive checks from a single input line `pszLine`: (1) 10-byte prefix match scans a 128-byte scratch token and float into `this+0x50` (length); (2) 5-byte prefix match (`event`) constructs a 40-byte `AnimEvent` (`+0x00` float time, `+0x04` char[32] name, `+0x24` int32 flags), zeroes fields, scans 4 fields with fallback resetting flags to 0 when `sscanf` returns 2, finds the sorted insertion index in the `AnimEventList` at `this+0x7c` (`+0x7c` data pointer, `+0x80` count) by ascending `m_fTime`, and calls `Insert` (`je_render_005b8c30`); (3) token comparisons via `je_render_005b6600` and `je_crt_006b56cc` scan `this+0x50` (offset +6), `this+0x54` (offset +9), and byte `this+0x5a` (offset +8, defaulting to 0 if `sscanf` returns 0), and parse boolean bytes `this+0x58` (+14) and `this+0x59` (+9) via `je_render_005b6760`; (4) a 4-byte prefix match with reversed argument order dispatches `pszLine+4` and `this` to `je_render_005bdf90`. ABI/codegen: `/GS` places `char szTemp[128]` adjacent to the stack cookie (`sub esp, 0xb0`), with `AnimEvent` at `+0x04` and `nUnused` at `+0x00`; caching `m_Events.m_nCount` in a local variable causes MSVC .NET 2003 `/O2` to hoist it into shrink-wrapped `esi`, place `this` in `ebp`, and emit the exact 4x-unrolled x87 `fcomp`/`test ah, 0x41; jne` search loop and scalar remainder loop. Edge cases: NaN times break immediately because `evt.m_fTime > arr[i].m_fTime` evaluates false under `test ah, 0x41; jne`; empty lists (`nCount <= 0`) skip both loops and insert at index 0; missing optional event or priority fields safely default to 0.
 */

#include "je_common.h"

extern "C" {
int __cdecl ComparePrefix(const char *s1, const char *s2, size_t n);
int __cdecl CompareToken(const char *s1, const char *s2);
int __cdecl ScanFields(const char *str, const char *fmt, ...);
const char * __cdecl ExtractLineToken(const char *pszLine);
void __cdecl ParseBoolField(const char *pszLine, uint8_t *pOut);
void __cdecl ParseAnimNode(const char *pszLine, void *pAnim);
}

struct AnimEvent {
    float m_fTime;
    char m_szName[32];
    int32_t m_nFlags;
};

struct AnimEventList {
    AnimEvent *m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Insert(const AnimEvent &evt, int32_t index);
};

struct AuroraAnim {
    uint8_t m_pad00[0x50];
    float m_fLength;
    float m_fTransTime;
    uint8_t m_bField58;
    uint8_t m_bField59;
    uint8_t m_bField5A;
    uint8_t m_pad5B[0x21];
    AnimEventList m_Events;

    void sub_005beb10(const char *pszLine);
};

void AuroraAnim::sub_005beb10(const char *pszLine) {
    if (ComparePrefix("animheader", pszLine, 10) == 0) {
        char szTemp[128];
        ScanFields(pszLine + 10, "%s %f", szTemp, &m_fLength);
    }
    if (ComparePrefix("event", pszLine, 5) == 0) {
        AnimEvent evt;
        int32_t nUnused;
        evt.m_fTime = 0.0f;
        evt.m_nFlags = 0;
        evt.m_szName[0] = 0;
        if (ScanFields(pszLine + 5, "%f %s %d %d", &evt.m_fTime, evt.m_szName, &nUnused, &evt.m_nFlags) == 2) {
            evt.m_nFlags = 0;
        }
        int32_t nCount = m_Events.m_nCount;
        int32_t i = 0;
        while (i < nCount && evt.m_fTime > m_Events.m_pData[i].m_fTime) {
            ++i;
        }
        m_Events.Insert(evt, i);
    }
    if (CompareToken("length", ExtractLineToken(pszLine)) == 0) {
        ScanFields(pszLine + 6, "%f", &m_fLength);
    }
    if (CompareToken("transtime", ExtractLineToken(pszLine)) == 0) {
        ScanFields(pszLine + 9, "%f", &m_fTransTime);
    }
    if (CompareToken("priority", ExtractLineToken(pszLine)) == 0) {
        if (ScanFields(pszLine + 8, "%d", &m_bField5A) == 0) {
            m_bField5A = 0;
        }
    }
    if (CompareToken("ignoreposition", ExtractLineToken(pszLine)) == 0) {
        ParseBoolField(pszLine + 14, &m_bField58);
    }
    if (CompareToken("ignorerot", ExtractLineToken(pszLine)) == 0) {
        ParseBoolField(pszLine + 9, &m_bField59);
    }
    if (ComparePrefix(pszLine, "node", 4) == 0) {
        ParseAnimNode(pszLine + 4, this);
    }
}
