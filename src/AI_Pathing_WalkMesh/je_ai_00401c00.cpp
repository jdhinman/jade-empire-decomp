// Function: je_ai_00401c00
// Address:  0x00401c00 (416 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:40:02.636Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401c00
/*
 * Notes:
 * Releases the heap-allocated payload held by a CAIVariantData tagged union in the Aurora AI subsystem (aimaster.cpp), asserting pointer/type invariants for each variant tag before invoking the appropriate destructor and resetting the variant to empty (type 5, NULL).
 * 
 * Parameters & Struct Layout:
 * - this (CAIVariantData* in ECX): int m_nType at +0x0 (0..4 = active payload types, 5 = NULL/empty), void* m_pData at +0x4.
 * - g_pDebugSystem (global CDebugSystem*): CAssertHandler* m_pAssertHandler at +0x8, with AssertFailed(int nLine, const char* szFile, const char* szMessage).
 * 
 * Algorithm & Side Effects:
 * - Switches on m_nType via a 6-entry jump table (cases 0..5):
 *   - Cases 0, 2, 4: assert m_pData != NULL (lines 0x3e4, 0x3ec, 0x3f4), then delete the typed object (calling its non-trivial destructor followed by operator delete when non-null).
 *   - Cases 1, 3: assert m_pData != NULL (lines 0x3e8, 0x3f0), then call operator delete directly on the trivially destructible payload.
 *   - Case 5 (empty): asserts m_pData == NULL (line 0x3f8).
 *   - Default (invalid tag): asserts "Trying to free an invalid event node." (line 0x3fc).
 * - Unconditionally resets m_nType = 5 and m_pData = NULL before returning.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 emits a 6-entry jump table, tail-merges the trivial delete paths of cases 1 and 3 and the assert call tails of cases 5 and default, and duplicates the m_nType=5 / m_pData=NULL epilogue at the end of each delete branch.
 */

#include "je_common.h"

struct CAssertHandler {
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssertHandler;
};

extern CDebugSystem* g_pDebugSystem;

struct CAIStructTypeA {
    ~CAIStructTypeA();
};

struct CAIStructTypeB {
    ~CAIStructTypeB();
};

struct CAIStructTypeC {
    ~CAIStructTypeC();
};

class CAIVariantData {
public:
    int m_nType;
    void* m_pData;

    void Clear();
};

void CAIVariantData::Clear() {
    switch (m_nType) {
    case 0:
        if (m_pData == NULL) {
            g_pDebugSystem->m_pAssertHandler->AssertFailed(
                0x3e4, ".\\aimaster.cpp", "Invalid state in a CAIVariantData; pointer is NULL.");
        }
        delete (CAIStructTypeA*)m_pData;
        break;
    case 1:
        if (m_pData == NULL) {
            g_pDebugSystem->m_pAssertHandler->AssertFailed(
                0x3e8, ".\\aimaster.cpp", "Invalid state in a CAIVariantData; pointer is NULL.");
        }
        delete (int*)m_pData;
        break;
    case 2:
        if (m_pData == NULL) {
            g_pDebugSystem->m_pAssertHandler->AssertFailed(
                0x3ec, ".\\aimaster.cpp", "Invalid state in a CAIVariantData; pointer is NULL.");
        }
        delete (CAIStructTypeB*)m_pData;
        break;
    case 3:
        if (m_pData == NULL) {
            g_pDebugSystem->m_pAssertHandler->AssertFailed(
                0x3f0, ".\\aimaster.cpp", "Invalid state in a CAIVariantData; pointer is NULL.");
        }
        delete (float*)m_pData;
        break;
    case 4:
        if (m_pData == NULL) {
            g_pDebugSystem->m_pAssertHandler->AssertFailed(
                0x3f4, ".\\aimaster.cpp", "Invalid state in a CAIVariantData; pointer is NULL.");
        }
        delete (CAIStructTypeC*)m_pData;
        break;
    case 5:
        if (m_pData != NULL) {
            g_pDebugSystem->m_pAssertHandler->AssertFailed(
                0x3f8, ".\\aimaster.cpp", "Invalid state in a CAIVariantData; type is NULL, pointer is not.");
        }
        break;
    default:
        g_pDebugSystem->m_pAssertHandler->AssertFailed(
            0x3fc, ".\\aimaster.cpp", "Trying to free an invalid event node.");
        break;
    }

    m_nType = 5;
    m_pData = NULL;
}
