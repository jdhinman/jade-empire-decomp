// Function: je_game_00453d00
// Address:  0x00453d00 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:09:31.571Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453d00
/*
 * Notes:
 * CCdTree::BuildUnknown (0x00453D00, located in .\cdtree.cpp) constructs the collision-detection tree's flat array of part pointers from a source part list, validates that every copied part pointer is non-null, optionally sorts the array with qsort, and resets the tree's build state flag.
 * 
 * Parameters (thiscall):
 * - this (ECX): CCdTree* collision detection tree instance.
 * - pSource ([esp+4]): CCdSource* source descriptor holding `CCdPart** m_ppParts` at +0x170 and `int32_t m_nNumParts` at +0x174.
 * - bSort ([esp+8]): int32_t boolean flag enabling `qsort` sorting via `CompareCdParts` (0x00453C30).
 * 
 * Key Structure Offsets:
 * - CCdTree + 0x14: CCdPart** m_Parts (dynamically allocated pointer array).
 * - CCdTree + 0x18: int32_t m_nNumParts (part count).
 * - CCdTree + 0x28: int32_t m_nBuildState (cleared to 0 before returning on every path).
 * 
 * Algorithm & Side Effects:
 * 1. If `pSource == nullptr` or `pSource->m_nNumParts <= 0`, sets `bResult = 0`.
 * 2. Otherwise allocates `m_Parts = new CCdPart*[pSource->m_nNumParts]`. If allocation fails, logs an assertion via `g_pExoBase->m_pDebug->LogAssert(0xB8, ".\\cdtree.cpp", "CCdTree::BuildUnknown(): m_Parts == NULL")` and sets `bResult = 0`.
 * 3. Copies `m_nNumParts = pSource->m_nNumParts` and loops `i = 0..m_nNumParts-1` while `bValid`, copying `m_Parts[i] = pSource->m_ppParts[i]` and updating `bValid = (m_Parts[i] != 0)`.
 * 4. If all entries were valid, sets `bResult = 1` and invokes `qsort(m_Parts, m_nNumParts, 4, CompareCdParts)` when `bSort != 0`. Otherwise deletes `m_Parts`, clears `m_Parts = 0` and `m_nNumParts = 0`, and sets `bResult = 0`.
 * 5. Clears `m_nBuildState = 0` and returns `bResult`.
 * 
 * Compiler Codegen Notes:
 * Leaving `bResult` uninitialized at function entry and assigning `bResult = 0` in the `else` branches keeps its live range disjoint from `pSource` (held in `edi`), allowing MSVC 7.1 to reuse `edi` for `bResult` without saving `ebp`.
 */

#include "je_common.h"
#include <stdlib.h>

class CExoDebug {
public:
    void LogAssert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CCdPart;

class CCdSource {
public:
    uint8_t m_pad00[0x170];
    CCdPart** m_ppParts;
    int32_t m_nNumParts;
};

extern "C" int __cdecl CompareCdParts(const void* pA, const void* pB);

class CCdTree {
public:
    uint8_t m_pad00[0x14];
    CCdPart** m_Parts;
    int32_t m_nNumParts;
    uint8_t m_pad1C[0x0C];
    int32_t m_nBuildState;

    int32_t BuildUnknown(CCdSource* pSource, int32_t bSort);
};

int32_t CCdTree::BuildUnknown(CCdSource* pSource, int32_t bSort) {
    int32_t bResult;
    int32_t bValid = 1;

    if (pSource && pSource->m_nNumParts > 0) {
        m_Parts = new CCdPart*[pSource->m_nNumParts];
        if (m_Parts) {
            m_nNumParts = pSource->m_nNumParts;
            for (int32_t i = 0; i < m_nNumParts && bValid; ++i) {
                m_Parts[i] = pSource->m_ppParts[i];
                bValid = (m_Parts[i] != 0);
            }

            if (bValid) {
                bResult = 1;
                if (bSort) {
                    qsort(m_Parts, m_nNumParts, 4, CompareCdParts);
                }
            } else {
                delete m_Parts;
                m_Parts = 0;
                m_nNumParts = 0;
                bResult = 0;
            }
        } else {
            g_pExoBase->m_pDebug->LogAssert(0xB8, ".\\cdtree.cpp", "CCdTree::BuildUnknown(): m_Parts == NULL");
            bResult = 0;
        }
    } else {
        bResult = 0;
    }

    m_nBuildState = 0;
    return bResult;
}
