// Function: je_game_004e7e00
// Address:  0x004e7e00 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:16:50.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7e00
/*
 * Notes:
 * Looks up the matching slot index (0..12) for a CSlotEntry by comparing its ResRef string and category against the 13 registered slot names in BioWare_GameLogic.cpp.
 * 
 * Signature: __thiscall int32_t CSlotRegistry::FindSlotIndex(CSlotEntry* pEntry) (ret 0x4; returns matched index 0..12, or -1 if not found or pEntry is null).
 * 
 * Struct Offsets:
 * - CSlotEntry: CResRef m_resRef at +0x0c (queried via GetResRefStr 0x0043f350), CExoString m_sCategory at +0x20.
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes nResult = -1 and constructs three local CExoString objects: sTag from pEntry->m_resRef.GetResRefStr() (note: dereferences pEntry+0xc before the null check on pEntry), plus empty sSlotName and sSlotPrefix (SEH states 0..2).
 * 2. If pEntry != 0, iterates i from 0 to 12:
 *    - Fetches sSlotName = GetSlotName(i) (0x004e69a0, SEH state 3->2 for temporary return value).
 *    - Computes sSlotPrefix = sSlotName.SubString(0, sSlotName.GetLength() - 1) (0x006540a0 + 0x00654550, SEH state 4->2).
 *    - Tests sSlotName.ComparePrefix(sTag) (0x00654780) && pEntry->m_sCategory == sSlotPrefix (0x00653860).
 *    - On match, sets nResult = i and breaks out of the loop.
 * 3. Destroys sSlotPrefix, sSlotName, and sTag in reverse order (SEH states 1, 0, -1) and returns nResult.
 * 
 * Codegen: 0x40-byte frame holds nResult (4 B) plus 5 CExoString slots (3 locals + 2 temporaries = 60 B), with bl caching SEH state 2 across the loop.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoStringObj();
    CExoStringObj(const char* szText);
    CExoStringObj(const CExoStringObj& other);
    ~CExoStringObj();

    CExoStringObj& operator=(const CExoStringObj& other);
    int32_t GetLength();
    CExoStringObj SubString(int32_t nStart, int32_t nCount);
    int32_t ComparePrefix(const CExoStringObj& other);
    int32_t operator==(const CExoStringObj& other);
};

class CResRefObj {
public:
    uint32_t m_resRef[4];

    const char* GetResRefStr();
};

class CSlotEntry {
public:
    unsigned char m_pad00[0xc];
    CResRefObj m_resRef;
    unsigned char m_pad1C[0x4];
    CExoStringObj m_sCategory;
};

class CSlotRegistry {
public:
    CExoStringObj GetSlotName(int32_t nSlotIndex);
    int32_t FindSlotIndex(CSlotEntry* pEntry);
};

int32_t CSlotRegistry::FindSlotIndex(CSlotEntry* pEntry) {
    int32_t nResult = -1;
    CExoStringObj sTag(pEntry->m_resRef.GetResRefStr());
    CExoStringObj sSlotName;
    CExoStringObj sSlotPrefix;

    if (pEntry != 0) {
        for (int32_t i = 0; i < 13; ++i) {
            sSlotName = GetSlotName(i);
            sSlotPrefix = sSlotName.SubString(0, sSlotName.GetLength() - 1);
            if (sSlotName.ComparePrefix(sTag) && pEntry->m_sCategory == sSlotPrefix) {
                nResult = i;
                break;
            }
        }
    }

    return nResult;
}
