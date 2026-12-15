// Function: je_render_00608130
// Address:  0x00608130 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:03:42.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608130
/*
 * Notes:
 * Role and Subsystem:
 * Animation/entry metadata accessor `CAuroraModelInstance::GetAnimationInfo` in the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`). Looks up an entry by index in an embedded pointer array on the model instance, unpacks five descriptor fields into caller-provided output pointers, and returns the entry pointer (or NULL if out of range).
 * 
 * Parameters and Data Layout:
 * - `this` (`CAuroraModelInstance*`, passed in ECX via `__thiscall`):
 *   - `+0x268`: `CAuroraAnimEntry** m_ppAnimEntries` (pointer array of active animation entries)
 *   - `+0x26C`: `int32_t m_nAnimEntryCount` (number of entries in `m_ppAnimEntries`)
 * - `nIndex` (`int32_t`, `[esp+0x4]`): Zero-based entry index.
 * - Output pointers (`[esp+0x8]`..`[esp+0x18]`):
 *   - `pOutName` (`const char**`, `[esp+0x8]`): Receives `&pEntry->m_pHeader->m_szName[0]` (`pEntry->m_pHeader + 0x8`).
 *   - `pOutPriority` (`uint32_t*`, `[esp+0xC]`): Receives `pEntry->m_nPriority` (`+0x1C`).
 *   - `pOutFlags` (`uint32_t*`, `[esp+0x10]`): Receives `pEntry->m_pHeader->m_nFlags` (`pHeader + 0x50`).
 *   - `pOutTransitionTime` (`float*`, `[esp+0x14]`): Receives `pEntry->m_fTransitionTime` (`+0x14`).
 *   - `pOutLength` (`float*`, `[esp+0x18]`): Receives `pEntry->m_fLength` (`+0x10`).
 * 
 * Algorithm and Edge Cases:
 * Initializes `pEntry = NULL`. If `nIndex < m_nAnimEntryCount` (signed comparison), fetches `pEntry = m_ppAnimEntries[nIndex]` and writes all five metadata fields through the output pointers (assumed non-null by the caller). Returns `pEntry` in EAX (`NULL` when `nIndex >= m_nAnimEntryCount`).
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`) as a `__thiscall` method with 6 stack arguments (`ret 0x18`), using only volatile registers (`EAX`, `ECX`, `EDX`). Because the output pointer writes may alias `pEntry->m_pHeader`, MSVC reloads `[eax+0xc]` before reading `[ecx+0x50]`, and copies the 32-bit float fields via integer `mov` instructions without touching the x87 FPU.
 */

#include "je_common.h"

struct CAuroraAnimHeader {
    uint8_t m_pad00[0x8];
    char m_szName[0x48];
    uint32_t m_nFlags;
};

struct CAuroraAnimEntry {
    uint8_t m_pad00[0xC];
    CAuroraAnimHeader* m_pHeader;
    float m_fLength;
    float m_fTransitionTime;
    uint32_t m_nPad18;
    uint32_t m_nPriority;
};

class CAuroraModelInstance {
public:
    CAuroraAnimEntry* GetAnimationInfo(
        int32_t nIndex,
        const char** pOutName,
        uint32_t* pOutPriority,
        uint32_t* pOutFlags,
        float* pOutTransitionTime,
        float* pOutLength);

    uint8_t m_pad00[0x268];
    CAuroraAnimEntry** m_ppAnimEntries;
    int32_t m_nAnimEntryCount;
};

CAuroraAnimEntry* CAuroraModelInstance::GetAnimationInfo(
    int32_t nIndex,
    const char** pOutName,
    uint32_t* pOutPriority,
    uint32_t* pOutFlags,
    float* pOutTransitionTime,
    float* pOutLength)
{
    CAuroraAnimEntry* pEntry = 0;
    if (nIndex < m_nAnimEntryCount) {
        pEntry = m_ppAnimEntries[nIndex];
        *pOutName = pEntry->m_pHeader->m_szName;
        *pOutPriority = pEntry->m_nPriority;
        *pOutFlags = pEntry->m_pHeader->m_nFlags;
        *pOutTransitionTime = pEntry->m_fTransitionTime;
        *pOutLength = pEntry->m_fLength;
    }
    return pEntry;
}
