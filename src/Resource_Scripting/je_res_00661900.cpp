// Function: je_res_00661900
// Address:  0x00661900 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:11:50.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661900
/*
 * Notes:
 * CResHashTable::FindEntry (0x00661900, 208 B) performs open-addressed linear-probing lookup of a 28-byte resource key-table entry (CKeyTableEntry) by 16-byte CResRef and 16-bit resource type ID.
 * 
 * Parameters & Layout:
 * - this (CResHashTable*): holds uint32_t m_nTableSize at +0x18 and CKeyTableEntry* m_pTable at +0x1C.
 * - cResRef (const CExoResRef&): 16-byte resource reference key (CExoResRef::operator==(const char*) at 0x00654fc0, operator==(const CExoResRef&) at 0x00654f60).
 * - nType (uint16_t): 16-bit resource type identifier.
 * - CKeyTableEntry (28 bytes / 0x1C): CExoResRef m_cResRef at +0x00 and uint16_t m_nType at +0x1A.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes pFound = nullptr and bWrapped = 0; immediately returns nullptr if cResRef == "" or m_nTableSize == 0.
 * 2. Computes initial hash bucket nStartIdx = ComputeHash(cResRef, nType) (0x00660580) and sets probe index nIdx = nStartIdx.
 * 3. Loops while bNotFound && !bWrapped: if m_pTable[nIdx] matches both cResRef and nType, records pFound = &m_pTable[nIdx] and clears bNotFound; if the slot's resref is empty (""), clears bNotFound to stop probing; otherwise increments nIdx modulo m_nTableSize and sets bWrapped = 1 upon returning to nStartIdx.
 * 4. Returns pFound (or nullptr if absent). Pure read-only lookup.
 * 
 * Codegen Notes:
 * - Splitting the two early-return guards keeps the inline early epilogue at L16-L21, and using dual loop flags while (bNotFound && !bWrapped) lets MSVC 7.1 fold bNotFound = 0 into exits while preserving bWrapped on the stack at [esp+0x10] (sub esp, 0x8) and coalescing nStartIdx onto the dead cResRef parameter slot, matching all 73 instructions byte-for-byte.
 */

#include "je_common.h"

class CExoResRef {
public:
    char m_resRef[16];

    int operator==(const CExoResRef& cResRef) const;
    int operator==(const char* szStr) const;
};

struct CKeyTableEntry {
    CExoResRef m_cResRef;  // +0x00
    uint8_t m_pad10[0x0A]; // +0x10
    uint16_t m_nType;      // +0x1A (total 0x1C = 28 bytes)
};

class CResHashTable {
public:
    uint8_t m_pad00[0x18];
    uint32_t m_nTableSize;    // +0x18
    CKeyTableEntry* m_pTable; // +0x1C

    uint32_t ComputeHash(const CExoResRef& cResRef, uint16_t nType);
    CKeyTableEntry* FindEntry(const CExoResRef& cResRef, uint16_t nType);
};

CKeyTableEntry* CResHashTable::FindEntry(const CExoResRef& cResRef, uint16_t nType) {
    CKeyTableEntry* pFound = 0;
    int bWrapped = 0;

    if (cResRef == "") {
        return 0;
    }
    if (m_nTableSize == 0) {
        return 0;
    }

    uint32_t nStartIdx = ComputeHash(cResRef, nType);
    uint32_t nIdx = nStartIdx;

    int bNotFound = 1;
    while (bNotFound && !bWrapped) {
        if (m_pTable[nIdx].m_cResRef == cResRef && m_pTable[nIdx].m_nType == nType) {
            pFound = &m_pTable[nIdx];
            bNotFound = 0;
        } else if (m_pTable[nIdx].m_cResRef == "") {
            bNotFound = 0;
        } else {
            nIdx++;
            if (nIdx >= m_nTableSize) {
                nIdx = 0;
            }
            if (nIdx == nStartIdx) {
                bWrapped = 1;
            }
        }
    }

    return pFound;
}
