// Function: je_crt_004ceba0
// Address:  0x004ceba0 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:56:09.858Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ceba0
/*
 * Notes:
 * Role & Subsystem:
 * CStyleManager::SyncUnlockedStyles synchronizes two 64-bit style/technique unlock bitmasks (12 rows of 5 bits each) in the Aurora Engine runtime (Engine_Runtime_CRT / character progression & style upgrades). Any bit newly set in the source mask relative to the destination mask is looked up in a 2DA table and granted to the destination record.
 * 
 * Parameters & Key Struct Layout:
 * - this (CStyleManager*, ecx): Manager providing UnlockStyleEntry(SStyleUnlockMask*, int).
 * - pDest (SStyleUnlockMask*): Target unlock state (+0x05 unsigned char m_nUnlockedCount, +0x10 unsigned __int64 m_nBits).
 * - pSrc (SStyleUnlockMask*): Source unlock state to synchronize from.
 * - pTable (CRes2DA*): 2DA table mapping (nRow, nCol + 2) to a style/upgrade integer ID via GetIntEntry.
 * - nUnused (int): Unused fourth stack parameter preserved by ret 0x10.
 * 
 * Algorithm & Side Effects:
 * 1. Iterates nRow from 0 to 11 and nCol from 0 to 4, indexing 1-based row nRow + 1 via SStyleUnlockMask::GetRowBits(nRow) (which returns 0 if nRow > 12, else extracts the 5-bit slice at bit offset (nRow - 1) * 5) and IsBitSet(nRow, nCol).
 * 2. When a bit is set in pSrc and clear in pDest, fetches nStyleId from pTable->GetIntEntry(nRow, nCol + 2, &nStyleId), calls UnlockStyleEntry(pDest, nStyleId), and increments nAdded.
 * 3. Contains an empty else-if branch for bits clear in pSrc and set in pDest.
 * 4. Adds (unsigned char)nAdded to pDest->m_nUnlockedCount and copies the full 64-bit pSrc->m_nBits into pDest->m_nBits.
 * 
 * Compiler Codegen Details:
 * Inlining IsBitSet(nRow, nCol) with the empty else-if (!pSrc->IsBitSet(...) && pDest->IsBitSet(...)) prevents MSVC 7.1 (/O2) from eliminating the 64-bit __allshl/__allshr helper calls on the else path, reproducing the exact 36-byte stack frame (sub esp, 0x24), register allocation, and all 121 instructions.
 */

struct SStyleUnlockMask {
    int m_nPad0;
    unsigned char m_nPad4;
    unsigned char m_nUnlockedCount;
    unsigned char m_nPad6[10];
    unsigned __int64 m_nBits;

    unsigned __int64 GetRowBits(unsigned int nRow) {
        if (nRow > 12) {
            return 0;
        }
        unsigned int nShift = (nRow - 1) * 5;
        return (m_nBits & (0x1fULL << nShift)) >> nShift;
    }

    int IsBitSet(unsigned int nRow, unsigned int nCol) {
        return (GetRowBits(nRow) & (1ULL << nCol)) != 0;
    }
};

class CRes2DA {
public:
    void GetIntEntry(int nRow, int nCol, int* pOut);
};

class CStyleManager {
public:
    void UnlockStyleEntry(SStyleUnlockMask* pDest, int nStyleId);
    void SyncUnlockedStyles(SStyleUnlockMask* pDest, SStyleUnlockMask* pSrc, CRes2DA* pTable, int nUnused);
};

void CStyleManager::SyncUnlockedStyles(SStyleUnlockMask* pDest, SStyleUnlockMask* pSrc, CRes2DA* pTable, int nUnused) {
    int nAdded = 0;
    for (int nRow = 0; nRow < 12; ++nRow) {
        for (int nCol = 0; nCol < 5; ++nCol) {
            if (pSrc->IsBitSet(nRow + 1, nCol) && !pDest->IsBitSet(nRow + 1, nCol)) {
                int nStyleId;
                pTable->GetIntEntry(nRow, nCol + 2, &nStyleId);
                UnlockStyleEntry(pDest, nStyleId);
                ++nAdded;
            } else if (!pSrc->IsBitSet(nRow + 1, nCol) && pDest->IsBitSet(nRow + 1, nCol)) {
            }
        }
    }
    pDest->m_nUnlockedCount += (unsigned char)nAdded;
    pDest->m_nBits = pSrc->m_nBits;
}
