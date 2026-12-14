// Function: je_render_00627e50
// Address:  0x00627e50 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:46:30.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627e50
/*
 * Notes:
 * Advances the per-channel and overall elapsed timers on an animation/effect track state structure in CRenderTrackUpdater::StepTrack, then dispatches timeline and track processing callbacks.
 * 
 * Parameters & Struct Layout:
 * - this (CRenderTrackUpdater* in ECX): callee-clean ret 0xc.
 * - pTrack (STrackState*): int m_nElapsedTime (+0x120), int m_nChannelATime (+0x124), int m_bChannelAActive (+0x128), int m_nChannelBTime (+0x130), int m_bChannelBActive (+0x134), int m_nChannelCTime (+0x13c), int m_bChannelCActive (+0x140).
 * - nDelta (int): time delta increment in ticks/milliseconds.
 * - nFlags (int): processing flags forwarded to UpdateTimeline and ProcessTrack.
 * 
 * Algorithm & Side Effects:
 * - For each of the three track channels (A, B, C), adds nDelta to the channel timer if its active flag is non-zero, or resets the channel timer to 0 if inactive.
 * - Adds nDelta to pTrack->m_nElapsedTime.
 * - Invokes UpdateTimeline(pTrack->m_nElapsedTime, nDelta, nFlags) followed by ProcessTrack(pTrack, nDelta, nFlags).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 holds zero in EAX across all three conditional checks/resets, caches pTrack in ESI, nDelta in EDI, this in EBP, and nFlags in EBX, and reloads pTrack->m_nElapsedTime into EAX for UpdateTimeline.
 */

#include "je_common.h"

struct STrackState {
    unsigned char m_pad00[0x120];
    int m_nElapsedTime;
    int m_nChannelATime;
    int m_bChannelAActive;
    int m_nPad12C;
    int m_nChannelBTime;
    int m_bChannelBActive;
    int m_nPad138;
    int m_nChannelCTime;
    int m_bChannelCActive;
};

class CRenderTrackUpdater {
public:
    void UpdateTimeline(int nElapsed, int nDelta, int nFlags);
    void ProcessTrack(STrackState* pTrack, int nDelta, int nFlags);

    void StepTrack(STrackState* pTrack, int nDelta, int nFlags);
};

void CRenderTrackUpdater::StepTrack(STrackState* pTrack, int nDelta, int nFlags) {
    if (pTrack->m_bChannelAActive != 0) {
        pTrack->m_nChannelATime += nDelta;
    } else {
        pTrack->m_nChannelATime = 0;
    }

    if (pTrack->m_bChannelBActive != 0) {
        pTrack->m_nChannelBTime += nDelta;
    } else {
        pTrack->m_nChannelBTime = 0;
    }

    if (pTrack->m_bChannelCActive != 0) {
        pTrack->m_nChannelCTime += nDelta;
    } else {
        pTrack->m_nChannelCTime = 0;
    }

    pTrack->m_nElapsedTime += nDelta;
    UpdateTimeline(pTrack->m_nElapsedTime, nDelta, nFlags);
    ProcessTrack(pTrack, nDelta, nFlags);
}
