// Function: je_res_00661ce0
// Address:  0x00661ce0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:42:48.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661ce0
/*
 * Notes:
 * CResResourceTable::GetEntryData (54 bytes, __thiscall, 1 stack parameter, ret 0x4, local frame 0x20) resolves a 14-bit resource index into a direct pointer to that entry's payload inside a loaded Aurora resource buffer.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CResResourceTable*` (derived from `CRes`) with raw resource buffer pointer `m_pData` (`uint8_t*`) at offset +0x30.
 * - `nResId` ([esp+0x4]): packed 32-bit resource identifier whose low 14 bits (`nResId & 0x3FFF`) index the entry table.
 * - `SRimHeader`: header at `m_pData` containing `m_nEntryTableOffset` (`uint32_t`) at offset +0x10.
 * - `SRimResourceEntry`: 32-byte (0x20) table record with `m_nDataOffset` (`uint32_t`) at offset +0x18.
 * 
 * Algorithm and side effects:
 * 1. Calls the inlined helper `GetEntry(nResId)`, which masks `nResId` with `0x3FFF`, scales by 32 (`shl esi, 5`), adds `pHeader->m_nEntryTableOffset` (`[ecx+0x10]`) and `m_pData`, and copies the 32-byte `SRimResourceEntry` by value onto the stack via `rep movsd` (`ecx = 8`).
 * 2. Adds `entry.m_nDataOffset` (`[esp+0x20]`) to `m_pData` and returns the resulting payload pointer in EAX.
 * 
 * Edge cases and codegen notes:
 * - Pure read-only lookup with no bounds checking; assumes `m_pData` is non-null and `nResId & 0x3FFF` is a valid entry index.
 * - Returning `m_pData + GetEntry(nResId).m_nDataOffset` as a single expression under MSVC 7.1 `/O2` reloads `m_pData` into both ECX and EAX before `rep movsd`, and structuring `SRimResourceEntry` with `uint32_t` fields avoids `/GS` stack cookie insertion.
 */

#include "je_common.h"

struct SRimHeader {
    uint32_t m_nSignature;
    uint32_t m_nVersion;
    uint32_t m_nReserved;
    uint32_t m_nEntryCount;
    uint32_t m_nEntryTableOffset;
};

struct SRimResourceEntry {
    uint32_t m_nResRef0;
    uint32_t m_nResRef1;
    uint32_t m_nResRef2;
    uint32_t m_nResRef3;
    uint32_t m_nResType;
    uint32_t m_nResId;
    uint32_t m_nDataOffset;
    uint32_t m_nDataSize;
};

class CResResourceTable {
public:
    uint8_t m_pad00[0x30];
    uint8_t* m_pData;

    SRimResourceEntry GetEntry(uint32_t nResId) {
        SRimHeader* pHeader = (SRimHeader*)m_pData;
        return ((SRimResourceEntry*)(m_pData + pHeader->m_nEntryTableOffset))[nResId & 0x3FFF];
    }

    uint8_t* GetEntryData(uint32_t nResId);
};

uint8_t* CResResourceTable::GetEntryData(uint32_t nResId) {
    return m_pData + GetEntry(nResId).m_nDataOffset;
}
