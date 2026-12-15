// Function: je_render_005b7e30
// Address:  0x005b7e30 (416 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:38:40.358Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b7e30
/*
 * Notes:
 * Subsystem & Role:
 * `ParseModelStringList(const char* sLine, CAurStringArray* pList)` (VA `0x005b7e30`, 416 bytes, `Aurora_Renderer_D3D9.cpp`, called by `0x005b9f10`) parses an ASCII Aurora MDL string list into a `CExoArrayList<char*>`-layout dynamic array, supporting both explicit-count headers and `"endlist"`-terminated blocks.
 * 
 * Parameters & Key Struct Offsets:
 * - `sLine` (`[esp+4]`, `const char*`): remainder of the directive header line, optionally starting with an integer element count.
 * - `pList` (`[esp+8]`, `CAurStringArray*`, 12 bytes):
 *   - `+0x00`: `char** m_pElements` — heap array of `char*` string buffers (each allocated as `new char[128]`).
 *   - `+0x04`: `int m_nCount` — active element count.
 *   - `+0x08`: `int m_nAllocated` — allocated capacity.
 * - External callees: `sscanf` (`0x006b29db`), `strncmp` (`0x006b2c80`), `GetNextModelLine` (`0x00613b50`), `CAurStringArray::Allocate` (`0x0059a2d0`), `operator new` (`0x006b27aa`), `operator delete` (`0x006b2306`).
 * 
 * Algorithm & Edge Cases:
 * 1. **Counted mode:** Attempts `sscanf(sLine, "%d", &nCount)`. If `> 0`, pre-allocates `nCount` slots via `pList->Allocate(nCount)`, sets `m_nCount = nCount`, and for each index `0..m_nCount-1` allocates a 128-byte buffer (`new char[128]`), reads the next line via `GetNextModelLine()`, and extracts the first token with `sscanf(sNext, "%s", sBuf)` (writing `'\0'` if empty).
 * 2. **`"endlist"` mode:** Otherwise loops over lines from `GetNextModelLine()` until EOF (`NULL`) or a line whose first non-whitespace (`' '`, `'\t'`) token starts with `"endlist"` (`strncmp(..., "endlist", 7) == 0`). For each item, grows `pList` on demand (allocating 1 slot if empty, otherwise doubling capacity or starting at 8 via `Allocate` and duplicating the previous slot before overwriting `m_pElements[nCount]` with `new char[128]`) and scans one `%s` token. After the loop, advances past leading whitespace and the 7-byte `"endlist"` token.
 * 
 * Compiler Codegen Notes (MSVC 7.1 /O2 /G7):
 * - Writing `SkipSpaces` with an early `if (p == 0) return 0;` causes MSVC 7.1 to emit the exact out-of-line forward-branch whitespace loops (`jne` forward -> `while` -> `jne` back) without loop-alignment NOPs.
 * - Calling `char* sNext = GetNextModelLine();` before `sscanf(sNext, "%s", sBuf)` allows MSVC to defer the 4-byte stack cleanup from `operator new(0x80)` into a combined `add esp, 0x10` after `sscanf`, matching all 154 instructions with `stack_delta == 0`.
 */

#include "je_common.h"

extern "C" int sscanf(const char* sBuffer, const char* sFormat, ...);
extern "C" int strncmp(const char* s1, const char* s2, unsigned int nCount);
extern "C" char* GetNextModelLine();

class CAurStringArray {
public:
    char** m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);

    __forceinline void Add(char* const& rElement) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount] = rElement;
        m_nCount++;
    }

    __forceinline void EnsureIndex(int nIndex) {
        if (m_nCount == 0) {
            char** pOld = m_pElements;
            m_pElements = new char*[1];
            if (m_pElements != 0) {
                m_nAllocated = 1;
                if (pOld != 0) {
                    delete[] pOld;
                }
                m_nCount = 1;
            } else {
                m_pElements = pOld;
                m_nCount = 1;
            }
        } else if (m_nCount == nIndex) {
            Add(m_pElements[nIndex - 1]);
        }
    }
};

static __forceinline const char* SkipSpaces(const char* p) {
    if (p == 0) {
        return 0;
    }
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    return p;
}

void ParseModelStringList(const char* sLine, CAurStringArray* pList) {
    int nCount = 0;
    if (sscanf(sLine, "%d", &nCount) > 0) {
        int nNum = nCount;
        pList->Allocate(nNum);
        pList->m_nCount = nNum;
        for (int i = 0; i < pList->m_nCount; ++i) {
            pList->m_pElements[i] = new char[128];
            char* sBuf = pList->m_pElements[i];
            char* sNext = GetNextModelLine();
            if (sscanf(sNext, "%s", sBuf) == 0) {
                sBuf[0] = '\0';
            }
        }
        return;
    }

    char* sCurLine = GetNextModelLine();
    while (sCurLine != 0) {
        if (strncmp(SkipSpaces(sCurLine), "endlist", 7) == 0) {
            break;
        }
        pList->EnsureIndex(nCount);
        pList->m_pElements[nCount] = new char[128];
        char* sBuf = pList->m_pElements[nCount];
        if (sscanf(sCurLine, "%s", sBuf) == 0) {
            sBuf[0] = '\0';
        }
        nCount++;
        sCurLine = GetNextModelLine();
    }
    SkipSpaces(SkipSpaces(sCurLine) + 7);
}
