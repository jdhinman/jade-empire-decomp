// Function: je_res_00650960
// Address:  0x00650960 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:03:26.929Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650960
/*
 * Notes:
 * CResGFF::AddStruct appends a new 12-byte GFF struct descriptor to the in-memory GFF struct table, growing the backing array geometrically when capacity is reached, and returns the new struct index.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CResGFF`, storing `unsigned int m_nStructGrowStep` at `+0x28`, `SGffHeader* m_pHeader` at `+0x40` (`unsigned int m_nStructCount` at `+0xc`), `SGffStructEntry* m_pStructs` at `+0x44`, and `unsigned int m_nStructCapacity` at `+0x48`.
 * - `SGffStructEntry` is 12 bytes (`0xc`): `unsigned int m_nType` (`+0x0`), `unsigned int m_nDataOrDataOffset` (`+0x4`), and `unsigned int m_nFieldCount` (`+0x8`).
 * - Stack argument (`__thiscall`, `ret 0x4`): `unsigned int nStructType`.
 * 
 * Algorithm & Side Effects:
 * - Returns `0xffffffff` if `m_pHeader == 0` or `m_pStructs == 0`.
 * - Reads `nIndex = m_pHeader->m_nStructCount`. When `nIndex >= m_nStructCapacity`, updates `m_nStructCapacity = m_nStructGrowStep + nIndex`, doubles `m_nStructGrowStep *= 2`, allocates `new SGffStructEntry[m_nStructCapacity]`, copies `nIndex * 12` bytes via `memcpy`, frees the old array via `delete[]`, and updates `m_pStructs`.
 * - Increments `m_pHeader->m_nStructCount = nIndex + 1`, initializes `m_pStructs[nIndex]` to `{ nStructType, 0xffffffff, 0 }`, and returns `nIndex`.
 * 
 * Compiler Codegen:
 * - Updating `m_nStructCapacity` directly without an intermediate local aligns MSVC 7.1's `eax/ecx/edx` scratch phase across the entire reallocation and entry-init sequence (`67/67`).
 */

#include "je_common.h"
#include <string.h>

struct SGffHeader {
    unsigned char m_pad[0xc];
    unsigned int m_nStructCount;
};

struct SGffStructEntry {
    unsigned int m_nType;
    unsigned int m_nDataOrDataOffset;
    unsigned int m_nFieldCount;
};

class CResGFF {
public:
    unsigned int AddStruct(unsigned int nStructType);

    unsigned char m_padA[0x28];
    unsigned int m_nStructGrowStep;
    unsigned char m_padB[0x14];
    SGffHeader* m_pHeader;
    SGffStructEntry* m_pStructs;
    unsigned int m_nStructCapacity;
};

unsigned int CResGFF::AddStruct(unsigned int nStructType) {
    if (m_pHeader == 0 || m_pStructs == 0) {
        return 0xffffffff;
    }

    unsigned int nIndex = m_pHeader->m_nStructCount;
    if (nIndex >= m_nStructCapacity) {
        m_nStructCapacity = m_nStructGrowStep + nIndex;
        m_nStructGrowStep *= 2;

        SGffStructEntry* pNewStructs = new SGffStructEntry[m_nStructCapacity];
        memcpy(pNewStructs, m_pStructs, nIndex * sizeof(SGffStructEntry));
        delete[] m_pStructs;
        m_pStructs = pNewStructs;
    }

    m_pHeader->m_nStructCount = nIndex + 1;
    m_pStructs[nIndex].m_nType = nStructType;
    m_pStructs[nIndex].m_nDataOrDataOffset = 0xffffffff;
    m_pStructs[nIndex].m_nFieldCount = 0;
    return nIndex;
}
