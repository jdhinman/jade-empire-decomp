// Function: je_game_004b6010
// Address:  0x004b6010 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:17.413Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6010
/*
 * Notes:
 * Purpose: Looks up an indexed entry (stride 0xbc = 188 bytes) in the manager's sub-object array, verifies it is in bounds and non-null, queries an inner sub-object via je_crt_0046a570(key), and returns the 32-bit field at offset 0xac of the resulting structure (or 0 if invalid).
 * 
 * Struct offsets:
 * - CManager+0x0c: CData* m_pData
 * - CData+0x4c: CEntry* m_pEntries (element stride 0xbc bytes; entry+0x00 is CObj* m_pObj)
 * - CData+0x50: uint32_t m_nCount (unsigned array length)
 * - CObj+0x0c: CInnerObj* m_pInner
 * - CInnerResult+0xac: uint32_t m_val (returned in EAX)
 * 
 * ABI & codegen rationale:
 * - MSVC .NET 2003 __thiscall member function taking (uint32_t key, uint32_t idx) with callee cleanup (ret 0x8).
 * - Inline HasObj returning int performs the unsigned bounds check (cmp/jae) and compares [eax+esi] directly against 0 without spilling m_pObj into ESI.
 * - Inline GetObj is called in the true branch, reusing the precomputed 188*idx offset in EAX; assigning ->m_pInner to a local CInnerObj* forces mov eax,[eax+0xc] before pushing key from [esp+0x4] and setting ECX=EAX for je_crt_0046a570.
 * 
 * Edge cases:
 * - Returns 0 when idx >= m_nCount or m_pEntries[idx].m_pObj is null. Assumes m_pData, m_pInner, and the return value of je_crt_0046a570 are non-null when HasObj(idx) succeeds.
 */

#include "je_common.h"

struct CInnerResult {
    uint8_t pad[0xac];
    uint32_t m_val;
};

struct CInnerObj {
    CInnerResult* GetResult(uint32_t key);
};

struct CObj {
    uint8_t pad[0x0c];
    CInnerObj* m_pInner;
};

struct CEntry {
    CObj* m_pObj;
    uint8_t pad[0xbc - 4];
};

struct CData {
    uint8_t pad[0x4c];
    CEntry* m_pEntries;
    uint32_t m_nCount;

    int HasObj(uint32_t idx) {
        return idx < m_nCount && m_pEntries[idx].m_pObj != 0;
    }

    CObj* GetObj(uint32_t idx) {
        if (idx < m_nCount) {
            return m_pEntries[idx].m_pObj;
        }
        return 0;
    }
};

struct CManager {
    uint8_t pad[0x0c];
    CData* m_pData;

    uint32_t sub_004b6010(uint32_t key, uint32_t idx);
};

uint32_t CManager::sub_004b6010(uint32_t key, uint32_t idx) {
    if (m_pData->HasObj(idx)) {
        CInnerObj* pInner = m_pData->GetObj(idx)->m_pInner;
        return pInner->GetResult(key)->m_val;
    }
    return 0;
}
