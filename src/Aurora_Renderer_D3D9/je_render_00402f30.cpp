// Function: je_render_00402f30
// Address:  0x00402f30 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:18:39.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402f30
/*
 * Notes:
 * Role and subsystem:
 * Forwarding wrapper method on CAuroraViewportList (Aurora_Renderer_D3D9.cpp) that dispatches an update call to the currently selected 196-byte CAuroraViewportEntry element (callee at 0x004327f0).
 * 
 * Struct layout and offsets:
 * - CAuroraViewportList:
 *   - +0x00 (4 bytes): CAuroraViewportEntry* m_pEntries — contiguous array of 196-byte (0xC4) entries.
 *   - +0x04 (4 bytes): int m_nCount — number of valid entries in m_pEntries.
 *   - +0x08 (4 bytes): int m_nCurrentIndex — currently active entry index.
 * - CAuroraViewportEntry:
 *   - sizeof = 196 bytes (0xC4 = 49 * 4 bytes); virtual table pointer at +0x00 used by UpdateRegion (0x004327f0).
 * 
 * Parameters and return value (__thiscall, ret 0x18):
 * - nStartIndex (esp+0x04), nEndIndex (esp+0x08), nFlags (esp+0x18): passed through unchanged.
 * - pParamA (esp+0x0C), pParamB (esp+0x10), pParamC (esp+0x14): non-null pointers to 32-bit values dereferenced and forwarded by value to UpdateRegion.
 * - Returns 1 if m_nCurrentIndex is out of range (`< 0` or `>= m_nCount`), otherwise returns the result of UpdateRegion.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) performs sibling tail-call optimization (`jmp 0x4327f0`): because both caller and callee are 6-argument __thiscall methods (`ret 0x18`), it overwrites `[esp+0x14]`, `[esp+0x10]`, and `[esp+0x0C]` in place with their dereferenced values (right-to-left argument order), computes `m_nCurrentIndex * 196` via `lea edx,[eax+eax*2]; shl edx,4; add edx,eax; lea ecx,[eax+edx*4]`, and jumps directly to UpdateRegion without touching the stack frame.
 */

#include "je_common.h"

class CAuroraViewportEntry
{
public:
    unsigned char m_aData[196];

    int UpdateRegion(int nStartIndex, int nEndIndex, int nParamA, int nParamB, int nParamC, int nFlags);
};

class CAuroraViewportList
{
public:
    CAuroraViewportEntry* m_pEntries;
    int m_nCount;
    int m_nCurrentIndex;

    int UpdateCurrentRegion(int nStartIndex, int nEndIndex, const int* pParamA, const int* pParamB, const int* pParamC, int nFlags);
};

int CAuroraViewportList::UpdateCurrentRegion(int nStartIndex, int nEndIndex, const int* pParamA, const int* pParamB, const int* pParamC, int nFlags)
{
    if (m_nCurrentIndex < 0 || m_nCurrentIndex >= m_nCount)
    {
        return 1;
    }
    return m_pEntries[m_nCurrentIndex].UpdateRegion(nStartIndex, nEndIndex, *pParamA, *pParamB, *pParamC, nFlags);
}
