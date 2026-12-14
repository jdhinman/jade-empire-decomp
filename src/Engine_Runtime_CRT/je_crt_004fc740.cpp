// Function: je_crt_004fc740
// Address:  0x004fc740 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:01:49.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fc740
/*
 * Notes:
 * Role & Subsystem: Linear search member function on an indexed container/registry in Engine_Runtime_CRT.cpp, iterating over all registered slots to locate the first entry matching a caller-supplied key.
 * 
 * Parameters & Struct Layout: Uses standard __thiscall (container pointer in ECX, single 32-bit key argument pKey on stack, callee cleans 4 bytes via ret 0x4, returns 32-bit int/pointer result in EAX). Reads the signed 32-bit element count m_nCount at offset +0x0 of the receiver object and invokes the sibling member MatchEntryAt(int nIndex, void* pKey) (at 0x4fc6b0).
 * 
 * Algorithm & Side Effects: Initializes nResult to 0 and scans indices i from 0 up to m_nCount - 1. On each iteration, calls MatchEntryAt(i, pKey); if the return value is non-zero, immediately terminates the loop and returns that value. If no slot matches (or m_nCount <= 0), returns 0. Performs no direct state mutation beyond any side effects of MatchEntryAt.
 * 
 * Edge Cases & Invariants: Signed comparison (m_nCount <= 0) safely skips the loop and returns 0 without reading pKey. Because m_nCount is reloaded from [edi] on every loop iteration, dynamic changes to the container size during MatchEntryAt are respected.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /G7) keeps this in EDI and the loop index in ESI, zero-initializes both ESI and EAX before the initial guard, shrink-wraps EBX push/pop inside the non-empty loop path to cache pKey across calls, and uses add esi, 1 under Pentium 4 tuning.
 */

#include "je_common.h"

class CIndexedRegistry {
public:
    int m_nCount;

    int MatchEntryAt(int nIndex, void* pKey);
    int FindFirstMatch(void* pKey);
};

int CIndexedRegistry::FindFirstMatch(void* pKey) {
    int nResult = 0;
    for (int i = 0; i < m_nCount; ++i) {
        nResult = MatchEntryAt(i, pKey);
        if (nResult != 0) {
            break;
        }
    }
    return nResult;
}
