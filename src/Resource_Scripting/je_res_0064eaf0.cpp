// Function: je_res_0064eaf0
// Address:  0x0064eaf0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:31:46.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064eaf0
/*
 * Notes:
 * CScriptEventCache::RecordEntry maintains a fixed 18-entry circular cache mapping 16-bit keys to 32-bit values and tracks whether cached entries were updated in place or evicted without modification.
 * 
 * Parameters and struct layout:
 * - this (CScriptEventCache*):
 *   - +0x00: int m_nUpdateCount — incremented whenever an existing key is found with a changed value.
 *   - +0x04: uint16_t m_aKeys[18] — 16-bit entry keys (0xFFFF denotes an empty slot).
 *   - +0x28: uint32_t m_aValues[18] — 32-bit values paired with each key.
 *   - +0x70: int m_nNextIndex — circular write index in [0, 17].
 *   - +0x74: uint8_t m_aUpdated[18] — per-slot dirty flag (1 if updated in place, 0 when freshly inserted).
 * - nValue (uint32_t): value to record for the entry.
 * - nKey (int): 16-bit key identifier (compared via zero-extended WORD load and truncated to uint16_t on insert).
 * 
 * Algorithm and return values:
 * 1. Linearly scans m_aKeys[0..17] for nKey. If found and m_aValues[i] != nValue, increments m_nUpdateCount, updates m_aValues[i] = nValue, sets m_aUpdated[i] = 1, and returns 0.
 * 2. On cache miss, defaults nResult = 1; if the slot being overwritten at m_nNextIndex is occupied (!= 0xFFFF), has the same value (== nValue), and was never updated (m_aUpdated[m_nNextIndex] == 0), returns 2 instead.
 * 3. Writes nKey, nValue, and m_aUpdated = 0 into m_nNextIndex, advances m_nNextIndex = (m_nNextIndex + 1) % 18 (signed idiv by 18), and returns nResult.
 */

#include "je_common.h"

struct CScriptEventCache {
    int m_nUpdateCount;
    uint16_t m_aKeys[18];
    uint32_t m_aValues[18];
    int m_nNextIndex;
    uint8_t m_aUpdated[18];

    int RecordEntry(uint32_t nValue, int nKey);
};

int CScriptEventCache::RecordEntry(uint32_t nValue, int nKey) {
    for (int i = 0; i < 18; i++) {
        if (nKey == m_aKeys[i]) {
            if (nValue != m_aValues[i]) {
                m_nUpdateCount++;
                m_aValues[i] = nValue;
                m_aUpdated[i] = 1;
            }
            return 0;
        }
    }

    int nResult = 1;
    if (m_aKeys[m_nNextIndex] != 0xFFFF &&
        m_aValues[m_nNextIndex] == nValue &&
        m_aUpdated[m_nNextIndex] == 0) {
        nResult = 2;
    }

    m_aKeys[m_nNextIndex] = (uint16_t)nKey;
    m_aValues[m_nNextIndex] = nValue;
    m_aUpdated[m_nNextIndex] = 0;
    m_nNextIndex = (m_nNextIndex + 1) % 18;
    return nResult;
}
