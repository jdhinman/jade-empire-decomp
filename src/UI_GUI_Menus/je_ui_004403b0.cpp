// Function: je_ui_004403b0
// Address:  0x004403b0 (316 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:37:46.662Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004403b0
/*
 * Notes:
 * CStyleQuery::GetAttackCategory (0x004403b0, 316 bytes) classifies a martial arts style move into a numeric attack category for combat UI and move-list presentation.
 * 
 * Parameters & Key Struct Offsets:
 * - nMoveIndex (int32_t, arg1): zero-based index into the style's CStyleMoveList entry table.
 * - nAnimType (int32_t, arg2): animation subtype forwarded to CStyleManager::GetAttackAnimTag (0x43f410).
 * - nStyleIndex (int32_t, arg3): index into the style record array stored at g_pAppManager->m_pStyleManager (+0xac)->m_pStorage (+0x0c)->m_aStyles (+0x4c).
 * - CStyleRecord has stride 0xbc bytes with CStyleMoveList* m_pMoves at +0x00; CStyleMoveList holds m_pEntries (+0x00) and m_nCount (+0x04). Each CStyleMoveEntry has stride 0x30 bytes with int32_t m_nMoveType at +0x10.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and looks up pMoves via m_aStyles.GetMoveList(nStyleIndex) (unsigned bounds check against m_nCount; returns NULL when out of range).
 * 2. Validates 0 <= nMoveIndex < pMoves->m_nCount, firing an assertion at cstylestorage.h line 0x251 (593) via g_pExoBase->m_pDebug->Assert (0x6531f0) on failure.
 * 3. Reads m_nMoveType:
 *    - Type 1 (standard attack): queries CStyleManager::GetAttackAnimTag(nAnimType, nStyleIndex) and matches the returned tag via intrinsic strcmp: "m2"/"m1" -> 1, "m2b"/"m1b" -> 2, "m2c"/"m1c" -> 3.
 *    - Type 0x100 -> 4; Type 0x101 -> 5; all other values leave nResult at 0.
 * 
 * Compiler Codegen Notes:
 * Declaring nResult = 0 at entry and assigning nResult across all branches preserves ebp = 0 while allowing tail-duplication of the return epilogue for categories 1-4 and the conditional mov eax, 5 / je / mov eax, ebp sequence for 0x101. Caching pStyleMgr in a local matches the argument push order for GetAttackAnimTag, and using an inline GetMoveList method on CStyleRecordArray reproduces the add eax, 0x4c base adjustment and lea/shl/sub stride-0xbc indexing.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CStyleMoveEntry {
    uint8_t m_pad00[0x10];
    int32_t m_nMoveType;
    uint8_t m_pad14[0x1c];
};

struct CStyleMoveList {
    CStyleMoveEntry* m_pEntries;
    int32_t m_nCount;
};

struct CStyleRecord {
    CStyleMoveList* m_pMoves;
    uint32_t m_pad04[0x2e];
};

struct CStyleRecordArray {
    CStyleRecord* m_pRecords;
    uint32_t m_nCount;

    CStyleMoveList* GetMoveList(int32_t nStyleIndex) {
        if ((uint32_t)nStyleIndex < m_nCount) {
            return m_pRecords[nStyleIndex].m_pMoves;
        }
        return 0;
    }
};

class CStyleStorageData {
public:
    uint8_t m_pad00[0x4c];
    CStyleRecordArray m_aStyles;
};

class CStyleManager {
public:
    uint8_t m_pad00[0x0c];
    CStyleStorageData* m_pStorage;

    const char* GetAttackAnimTag(int32_t nAnimType, int32_t nStyleIndex);
};

class CAppManager {
public:
    uint8_t m_pad00[0xac];
    CStyleManager* m_pStyleManager;
};

extern CAppManager* g_pAppManager;

class CStyleQuery {
public:
    int32_t GetAttackCategory(int32_t nMoveIndex, int32_t nAnimType, int32_t nStyleIndex);
};

int32_t CStyleQuery::GetAttackCategory(int32_t nMoveIndex, int32_t nAnimType, int32_t nStyleIndex) {
    int32_t nResult = 0;
    CStyleMoveList* pMoves = g_pAppManager->m_pStyleManager->m_pStorage->m_aStyles.GetMoveList(nStyleIndex);

    if (nMoveIndex < 0 || nMoveIndex >= pMoves->m_nCount) {
        g_pExoBase->m_pDebug->Assert(0x251, "c:\\backup\\bioware\\jadepc\\warriors\\cstylestorage.h", 0);
    }

    int32_t nMoveType = pMoves->m_pEntries[nMoveIndex].m_nMoveType;
    if (nMoveType == 1) {
        CStyleManager* pStyleMgr = g_pAppManager->m_pStyleManager;
        const char* szTag = pStyleMgr->GetAttackAnimTag(nAnimType, nStyleIndex);
        if (strcmp(szTag, "m2") == 0 || strcmp(szTag, "m1") == 0) {
            nResult = 1;
        } else if (strcmp(szTag, "m2b") == 0 || strcmp(szTag, "m1b") == 0) {
            nResult = 2;
        } else if (strcmp(szTag, "m2c") == 0 || strcmp(szTag, "m1c") == 0) {
            nResult = 3;
        }
    } else if (nMoveType == 0x100) {
        nResult = 4;
    } else if (nMoveType == 0x101) {
        nResult = 5;
    }

    return nResult;
}
