// Function: je_crt_00511370
// Address:  0x00511370 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:00:09.334Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511370
/*
 * Notes:
 * Subsystem: Engine Runtime / Threshold-Based Record Queue Pruning (Engine_Runtime_CRT.cpp).
 * Role: CTimedRecordQueue::PruneExpiredRecords() sweeps a bounds-checked dynamic array of 16-byte record structs in reverse order whenever both m_bEnabled and m_bDirty are set, removing every record whose m_nPriority field meets or exceeds m_nThreshold, and then clears the dirty flag.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CTimedRecordQueue*.
 *   - +0x0c: CTimedRecordList m_aRecords (bounds-checked dynamic array of 16-byte CTimedRecord16 structs: +0x0c m_nNum, +0x10 m_nArraySize, +0x14 CTimedRecord16* m_pData; RemoveAt at 0x510fb0).
 *   - +0x18: int m_bEnabled (returns immediately if 0).
 *   - +0x1c: int m_bDirty (returns immediately if 0; cleared to 0 after pruning).
 *   - +0x20: int m_nThreshold (records with m_nPriority >= m_nThreshold are removed).
 * - g_pExoBase (0x76c588): +0x08 holds CExoDebug* whose Assert(0x72b, "../commoninclude\\exobase.h", 0) (0x6531f0) fires on out-of-bounds indexing.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if m_bEnabled == 0 or m_bDirty == 0.
 * 2. Starts at i = m_aRecords.m_nNum and loops `while (i > 0) { --i; ... }`, checking bounds via operator[] and removing index i via RemoveAt(i) whenever m_aRecords[i].m_nPriority >= m_nThreshold.
 * 3. Resets m_bDirty = 0 after the sweep finishes.
 * 
 * Edge Cases & Modding Notes:
 * - Reverse iteration ensures removing an element via RemoveAt(i) does not shift unvisited indices.
 * - Compiler codegen: `int i = m_aRecords.m_nNum; while (i > 0) { --i; ... }` emits `test esi,esi / jle` before the loop, strength-reduced `edi = i << 4` with top-of-loop `sub esi,1; sub edi,0x10`, and `test esi,esi / jg` at the bottom, matching all 42 instructions verbatim.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CTimedRecord16 {
    int m_nPriority;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
};

class CTimedRecordList {
public:
    int m_nNum;
    int m_nArraySize;
    CTimedRecord16* m_pData;

    void RemoveAt(int nIndex);

    CTimedRecord16& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CTimedRecordQueue {
public:
    unsigned char m_pad00[0x0c];
    CTimedRecordList m_aRecords;
    int m_bEnabled;
    int m_bDirty;
    int m_nThreshold;

    void PruneExpiredRecords();
};

void CTimedRecordQueue::PruneExpiredRecords() {
    if (m_bEnabled == 0 || m_bDirty == 0) {
        return;
    }

    int i = m_aRecords.m_nNum;
    while (i > 0) {
        --i;
        if (m_aRecords[i].m_nPriority >= m_nThreshold) {
            m_aRecords.RemoveAt(i);
        }
    }
    m_bDirty = 0;
}
