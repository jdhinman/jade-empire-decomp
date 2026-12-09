// Function: je_render_00608040
// Address:  0x00608040 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:04:14.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608040
/*
 * Notes:
 * Role / Subsystem:
 * `CAnimModel::GetAnimationStatus` queries an animated model's playback status for a named animation in `Aurora_Renderer_D3D9.cpp`, returning the active animation instance if currently playing and populating optional output pointers with its current playback time and total duration.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CAnimModel` (explicitly null-checked at entry):
 *   - `+0x268`: `CActiveAnim** m_ppActiveAnims`
 *   - `+0x26C`: `int32_t m_nNumActiveAnims`
 * - Stack arguments (`ret 0xC`):
 *   - `szAnimName` (`+0x04`): animation name to match case-insensitively (`_stricmp` at `0x006B56CC`).
 *   - `pfCurrentTime` (`+0x08`): optional output receiving current playback time (or `-1.0f` if inactive/invalid).
 *   - `pfDuration` (`+0x0C`): optional output receiving animation duration (or `-1.0f` if not found/invalid).
 * - `CActiveAnim`: `+0x0C` `CAnimData* m_pAnimData`, `+0x1C` `float m_fCurrentTime`.
 * - `CAnimData`: `+0x08` inline `char m_szName[]`, `+0x50` `float m_fDuration`.
 * - Callee: `FindModelAnimation(CAnimModel*, const char*, int32_t)` (`0x00603470`, `cdecl`).
 * 
 * Algorithm & Compiler Codegen:
 * If `!szAnimName || !this`, writes `-1.0f` (`0xBF800000`) to both `*pfCurrentTime` and `*pfDuration` and returns `NULL`. Otherwise scans `m_ppActiveAnims[0..m_nNumActiveAnims-1]` with `_stricmp`; if found, reports `pActive->m_fCurrentTime` and `pActive->m_pAnimData->m_fDuration` and returns `pActive`. If not actively playing, falls back to `FindModelAnimation(this, szAnimName, 0)`, writes `-1.0f` to `*pfCurrentTime`, writes `pAnim ? pAnim->m_fDuration : -1.0f` to `*pfDuration`, and returns `NULL`. Matches all 87 instructions under MSVC 7.1 `/O2 /G7`.
 */

#include "je_common.h"
#include <string.h>

struct CAnimData {
    uint8_t m_pad00[0x8];
    char m_szName[0x48];
    float m_fDuration;
};

struct CActiveAnim {
    uint8_t m_pad00[0xC];
    CAnimData* m_pAnimData;
    uint8_t m_pad10[0xC];
    float m_fCurrentTime;
};

struct CAnimModel;

extern CAnimData* FindModelAnimation(CAnimModel* pModel, const char* szAnimName, int32_t bSearchParents);

struct CAnimModel {
    uint8_t m_pad00[0x268];
    CActiveAnim** m_ppActiveAnims;
    int32_t m_nNumActiveAnims;

    CActiveAnim* GetAnimationStatus(const char* szAnimName, float* pfCurrentTime, float* pfDuration);
};

CActiveAnim* CAnimModel::GetAnimationStatus(const char* szAnimName, float* pfCurrentTime, float* pfDuration) {
    if (!szAnimName || !this) {
        *pfCurrentTime = -1.0f;
        *pfDuration = -1.0f;
        return 0;
    }

    CActiveAnim* pActive = 0;
    for (int32_t i = 0; i < m_nNumActiveAnims; ++i) {
        if (_stricmp(m_ppActiveAnims[i]->m_pAnimData->m_szName, szAnimName) == 0) {
            pActive = m_ppActiveAnims[i];
            break;
        }
    }

    if (pActive) {
        if (pfCurrentTime) {
            *pfCurrentTime = pActive->m_fCurrentTime;
        }
        if (pfDuration) {
            *pfDuration = pActive->m_pAnimData->m_fDuration;
        }
    } else {
        CAnimData* pAnim = FindModelAnimation(this, szAnimName, 0);
        if (pfCurrentTime) {
            *pfCurrentTime = -1.0f;
        }
        if (pfDuration) {
            if (pAnim) {
                *pfDuration = pAnim->m_fDuration;
            } else {
                *pfDuration = -1.0f;
            }
        }
    }

    return pActive;
}
