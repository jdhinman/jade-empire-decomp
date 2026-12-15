// Function: je_crt_004314f0
// Address:  0x004314f0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:07:27.718Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004314f0
/*
 * Notes:
 * CObjectVisual::GetEntryPosition (0x004314f0, 67 bytes, Engine_Runtime_CRT.cpp) resolves an object's nested mesh data pointer and returns the 3D position vector (`Vector3`) of the indexed 28-byte entry by value.
 * 
 * Signature & ABI:
 * - __thiscall member function (this in ECX) returning a 12-byte `Vector3` by value via MSVC's hidden return-value pointer (`sret`) at `[esp+0x4]`, with `int32_t nIndex` at `[esp+0x8]`, callee-cleaned (`ret 0x8`), returning the sret pointer in EAX.
 * 
 * Key struct offsets:
 * - CObjectVisual+0x4C (m_pModelInstance): pointer to `CModelInstance`.
 * - CModelInstance+0x48 (m_pHeader): pointer to `CModelHeader`.
 * - CModelHeader+0x04 (m_pMeshData): pointer to `CMeshData`.
 * - CMeshData+0x3C (m_pEntries): pointer to contiguous array of 28-byte (0x1C) `CMeshEntry` structs, each beginning with `Vector3 m_vPosition` at +0x00.
 * 
 * Algorithm & edge cases:
 * 1. Evaluates `GetMeshData()`: follows `m_pModelInstance -> m_pHeader -> m_pMeshData`, yielding NULL if either intermediate pointer is NULL.
 * 2. Indexes `m_pEntries[nIndex]` without a null check on `GetMeshData()` and copies the 3 floats (`x, y, z`) into the caller's sret buffer.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /Oy) computes the 28-byte stride as `(nIndex * 8 - nIndex) * 4` via `lea edx,[eax*8+0]; sub edx,eax; lea ecx,[eax+edx*4]`, then copies the 12-byte `Vector3` as three 32-bit `mov` transfers using `ESI` and `ECX`.
 */

#include "je_common.h"

struct CMeshEntry {
    Vector3 m_vPosition;
    uint8_t m_pad0C[0x10];
};

struct CMeshData {
    uint8_t m_pad00[0x3C];
    CMeshEntry* m_pEntries;
};

struct CModelHeader {
    uint8_t m_pad00[0x04];
    CMeshData* m_pMeshData;
};

struct CModelInstance {
    uint8_t m_pad00[0x48];
    CModelHeader* m_pHeader;
};

class CObjectVisual {
public:
    uint8_t m_pad00[0x4C];
    CModelInstance* m_pModelInstance;

    CMeshData* GetMeshData() const {
        if (m_pModelInstance && m_pModelInstance->m_pHeader) {
            return m_pModelInstance->m_pHeader->m_pMeshData;
        }
        return 0;
    }

    Vector3 GetEntryPosition(int32_t nIndex);
};

Vector3 CObjectVisual::GetEntryPosition(int32_t nIndex) {
    return GetMeshData()->m_pEntries[nIndex].m_vPosition;
}
