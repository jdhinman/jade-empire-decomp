// Function: je_res_00650ff0
// Address:  0x00650ff0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:21:07.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650ff0
/*
 * Notes:
 * Subsystem & Role:
 * `CResGFF::GetFieldCount` (`Resource_Scripting.cpp`, VA `0x00650ff0`, 51 bytes) is a `__thiscall` accessor on the Aurora Engine GFF (Generic File Format) reader `CResGFF` (called from `0x004acc70`) that returns the number of fields contained in a GFF struct entry.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CResGFF*` instance.
 *   - `+0x40`: `CResGFFFileHeader* m_pFileHeader` — GFF header with `uint32_t m_nStructCount` at `+0x0C`.
 *   - `+0x44`: `CResGFFStruct* m_pStructArray` — contiguous array of 12-byte `CResGFFStruct` entries (`m_nType` at `+0x00`, `m_nDataOrDataOffset` at `+0x04`, `m_nFieldCount` at `+0x08`).
 * - `CResStruct* pStruct` (`[esp+0x4]`): handle wrapping `uint32_t m_nStructIndex` at `+0x00`.
 * 
 * Algorithm & Edge Cases:
 * 1. Inlines `GetStruct(pStruct)`: validates `pStruct != 0`, `m_pFileHeader != 0`, `m_pStructArray != 0`, and unsigned bounds `pStruct->m_nStructIndex < m_pFileHeader->m_nStructCount`, returning `&m_pStructArray[nIndex]` (or `0` if invalid).
 * 2. If `GetStruct` returns `0`, returns `0xFFFFFFFF` (`or eax, 0xffffffff; ret 0x4`).
 * 3. Otherwise returns `pGffStruct->m_nFieldCount` (`[eax+0x8]`). Pure read-only query with no side effects.
 * 
 * Compiler Codegen:
 * Inlining `CResGFF::GetStruct` reproduces both the 12-byte stride addressing (`lea eax, [eax+eax*2]; lea eax, [ecx+eax*4]`) and the post-`lea` `test eax, eax; jne` null check before the `or eax, 0xffffffff` failure path.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nStructIndex;
};

struct CResGFFFileHeader {
    uint32_t m_nFileType;
    uint32_t m_nFileVersion;
    uint32_t m_nStructOffset;
    uint32_t m_nStructCount; // +0x0C
};

struct CResGFFStruct {
    uint32_t m_nType;
    uint32_t m_nDataOrDataOffset;
    uint32_t m_nFieldCount; // +0x08
};

class CResGFF {
public:
    uint8_t m_pad00[0x40];
    CResGFFFileHeader* m_pFileHeader; // +0x40
    CResGFFStruct* m_pStructArray;    // +0x44

    CResGFFStruct* GetStruct(CResStruct* pStruct);
    uint32_t GetFieldCount(CResStruct* pStruct);
};

inline CResGFFStruct* CResGFF::GetStruct(CResStruct* pStruct) {
    if (pStruct != 0 && m_pFileHeader != 0 && m_pStructArray != 0) {
        uint32_t nIndex = pStruct->m_nStructIndex;
        if (nIndex < m_pFileHeader->m_nStructCount) {
            return &m_pStructArray[nIndex];
        }
    }
    return 0;
}

uint32_t CResGFF::GetFieldCount(CResStruct* pStruct) {
    CResGFFStruct* pGffStruct = GetStruct(pStruct);
    if (pGffStruct == 0) {
        return 0xFFFFFFFF;
    }
    return pGffStruct->m_nFieldCount;
}
