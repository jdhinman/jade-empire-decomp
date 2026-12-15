// Function: je_anim_0046b3a0
// Address:  0x0046b3a0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:58:50.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b3a0
/*
 * Notes:
 * `CSkeletonInstance::GetTrackFlags` (VA `0x0046b3a0`, 64 bytes, `Animation_Skeleton.cpp`) returns the `m_nTrackFlags` integer field for an indexed animation track in a skeleton instance's backing `CSkeletonData` descriptor, returning `0` when the track index is out of bounds.
 * 
 * ### Parameters & Struct Layout
 * - ABI: `__thiscall` (`this` in `ecx`, 1 stack arg `unsigned int uIndex` at `[esp+0x08]` after `push esi`, callee cleanup `ret 0x4`).
 * - `CSkeletonInstance+0x0C`: `CSkeletonData* m_pData`.
 * - `CSkeletonData+0x4C`: `SAnimationTrack* m_pTracks` (element stride `0xBC` = 188 bytes).
 * - `CSkeletonData+0x50`: `unsigned int m_uNumTracks`.
 * - `SAnimationTrack+0x04`: `int m_nTrackFlags`.
 * 
 * ### Algorithm & Edge Cases
 * Evaluates `m_pData->GetTrack(uIndex) ? m_pData->GetTrack(uIndex)->m_nTrackFlags : 0`. Because `GetTrack(uIndex)` bounds-checks `uIndex < m_uNumTracks` (unsigned `jae`), out-of-range or negative indices safely return `0` without dereferencing invalid memory.
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy /G7`: inlining `GetTrack(uIndex)` twice inside the ternary preserves both bounds checks (including the unreachable `xor esi, esi; mov eax, [esi+0x4]` null-deref path on the second inline), computes the `0xBC` element offset via shift-add arithmetic (`((i*3)<<4 - i)*4`), and loads `m_pData` into `esi` before loading `uIndex` into `ecx`.
 */

struct SAnimationTrack {
    unsigned int m_uTrackId;
    int m_nTrackFlags;
    unsigned char m_pad08[0xBC - 0x08];
};

class CSkeletonData {
public:
    SAnimationTrack* GetTrack(unsigned int uIndex) {
        if (uIndex < m_uNumTracks) {
            return &m_pTracks[uIndex];
        }
        return 0;
    }

    unsigned char m_pad00[0x4C];
    SAnimationTrack* m_pTracks;
    unsigned int m_uNumTracks;
};

class CSkeletonInstance {
public:
    int GetTrackFlags(unsigned int uIndex);

    unsigned char m_pad00[0x0C];
    CSkeletonData* m_pData;
};

int CSkeletonInstance::GetTrackFlags(unsigned int uIndex) {
    return m_pData->GetTrack(uIndex) ? m_pData->GetTrack(uIndex)->m_nTrackFlags : 0;
}
