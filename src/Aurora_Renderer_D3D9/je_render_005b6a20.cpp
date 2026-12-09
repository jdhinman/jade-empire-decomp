// Function: je_render_005b6a20
// Address:  0x005b6a20 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:16:34.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6a20
/*
 * Notes:
 * Parses an ASCII skin-mesh vertex bone-weight line in the Aurora D3D9 model loader (`Aurora_Renderer_D3D9.cpp`, called by the skin weight block parser at `0x005bf120`) and populates a `CSkinBoneWeight` record.
 * 
 * Parameters (`__cdecl`):
 * - `pszLine`: NUL-terminated text line containing up to four space-delimited `<boneName> <weight>` pairs.
 * - `pWeight`: Destination `CSkinBoneWeight` struct (`+0x00..+0x0c` four owned bone-name `char*` pointers, `+0x10..+0x1c` four `float` blend weights, `+0x20` and `+0x24` bone-index cache slots initialized to `-1`, `+0x30` parsed influence count `m_nNumBones`).
 * 
 * Algorithm & side effects:
 * 1. Allocates four 32-byte stack string buffers (`szBone0..szBone3`, protected by the MSVC 7.1 `/GS` stack cookie at frame offset `0x80`).
 * 2. Initializes fallback bone slots 1..3 to `"ROOT"` via `sprintf` and zeroes `m_afBoneWeights[1..3]` so lines with fewer than four influences leave deterministic defaults; slot 0 is expected to be present in every valid vertex line.
 * 3. Calls `sscanf(pszLine, "%s %f %s %f %s %f %s %f", ...)` to parse up to 8 tokens.
 * 4. Resets `m_nBoneIndex24` and `m_nBoneIndex20` to `-1` and stores `m_nNumBones = nScanned / 2` (signed divide-by-2 via `cdq; sub eax, edx; sar eax, 1`).
 * 5. Calls `CSkinBoneWeight::SetBoneNames` (`0x006293f0`, `__thiscall`), which frees any prior heap-allocated name strings at `+0x00..+0x0c` and duplicates all four parsed bone names.
 * 
 * Edge cases & codegen notes:
 * - Writing the `-1` index resets before assigning `m_nNumBones` keeps `EAX` live across the `-1` materialization, matching the exact `or ecx, 0xffffffff` and deferred `add esp, 0x40` stack cleanup for all four CRT calls.
 * - Declaration order (`szBone0`, `szBone3`, `szBone1`, `szBone2`) reproduces the exact stack buffer layout (`-0x24`, `-0x44`, `-0x64`, `-0x84`).
 */

#include <stdio.h>

struct CSkinBoneWeight {
    char* m_pszBoneNames[4];   // +0x00..+0x0c
    float m_afBoneWeights[4];  // +0x10..+0x1c
    int m_nBoneIndex20;        // +0x20
    int m_nBoneIndex24;        // +0x24
    int m_nField28;            // +0x28
    int m_nField2C;            // +0x2c
    int m_nNumBones;           // +0x30

    void SetBoneNames(const char* pszBone0, const char* pszBone1, const char* pszBone2, const char* pszBone3);
};

void ParseSkinBoneWeights(const char* pszLine, CSkinBoneWeight* pWeight)
{
    char szBone0[32];
    char szBone3[32];
    char szBone1[32];
    char szBone2[32];

    sprintf(szBone1, "ROOT");
    pWeight->m_afBoneWeights[1] = 0.0f;
    sprintf(szBone2, "ROOT");
    pWeight->m_afBoneWeights[2] = 0.0f;
    sprintf(szBone3, "ROOT");
    pWeight->m_afBoneWeights[3] = 0.0f;

    int nScanned = sscanf(
        pszLine,
        "%s %f %s %f %s %f %s %f",
        szBone0, &pWeight->m_afBoneWeights[0],
        szBone1, &pWeight->m_afBoneWeights[1],
        szBone2, &pWeight->m_afBoneWeights[2],
        szBone3, &pWeight->m_afBoneWeights[3]);

    pWeight->m_nBoneIndex24 = -1;
    pWeight->m_nBoneIndex20 = -1;
    pWeight->m_nNumBones = nScanned / 2;
    pWeight->SetBoneNames(szBone0, szBone1, szBone2, szBone3);
}
