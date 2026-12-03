// Function: je_render_00603700
// Address:  0x00603700 (1332 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:39.117Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00603700
/*
 * Notes:
 * Purpose: Dispatches animation timeline events from an animation event track (AnimEventTrack) to a receiver (AnimEventReceiver) over the time interval between fStart and fEnd, supporting forward playback, reverse playback, loop wrap-around splitting, and a fire-all flag. ABI & Signature: __cdecl free function taking 5 stack arguments: (AnimEventReceiver *pReceiver [esp+0x14], AnimEventTrack *pTrack [esp+0x18], float fStart [esp+0x1c], float fEnd [esp+0x20], uint32_t nFlags [esp+0x24]). Struct Offsets: AnimEventTrack holds AnimEventEntry *m_pEvents at +0x7c and int32_t m_nEventCount at +0x80. Each AnimEventEntry is 0x28 (40) bytes: float m_fTime at +0x00, char m_szName[32] at +0x04, and int32_t m_nParam at +0x24. AnimEventReceiver dispatches matched events via virtual __thiscall vtable slot 139 (offset +0x22c), OnAnimEvent(const char *szName, int32_t nParam). Flags & Edge Cases: Bit 1 (nFlags & 2) clears bit 1 and recurses with sentinel range [-1e9f, +1e9f] to trigger all events. Bit 0 (nFlags & 1) selects reverse playback: if fStart < fEnd (wrap-around), it splits into [fStart, -1e9f] and [+1e9f, fEnd]; otherwise it iterates backwards (m_nEventCount - 1 down to 0) firing events with m_fTime >= fEnd && m_fTime < fStart. When bit 0 is clear (forward playback), wrap-around (fStart > fEnd) splits into [fStart, +1e9f] and [-1e9f, fEnd]; otherwise it iterates forwards (0 to m_nEventCount - 1) firing events with m_fTime <= fEnd && m_fTime > fStart. Codegen Rationale: MSVC .NET 2003 (/O2 /Ob2 /G7) performs 1-level inlining of the recursive step (producing tail-recursion jumps back to the entry check and 10 specialized event loops, including an unreachable reverse-loop body from constant-folded -1e9f < +1e9f) and binds const AnimEventEntry & inside inline range-check helpers (CheckRev/CheckFwd), which allocates pTrack->m_pEvents in ECX, advances ECX via add ecx, ebx/ebp for the second m_fTime load, and reloads [esi+0x7c] inside the OnAnimEvent dispatch block, matching all 456 instructions and loop-alignment padding exactly.
 */

#include "je_common.h"

struct AnimEventEntry {
    float m_fTime;
    char m_szName[32];
    int32_t m_nParam;
};

struct AnimEventTrack {
    uint8_t m_pad00[0x7c];
    AnimEventEntry *m_pEvents;
    int32_t m_nEventCount;
};

struct AnimEventReceiver {
    virtual void vfn_000();
    virtual void vfn_001();
    virtual void vfn_002();
    virtual void vfn_003();
    virtual void vfn_004();
    virtual void vfn_005();
    virtual void vfn_006();
    virtual void vfn_007();
    virtual void vfn_008();
    virtual void vfn_009();
    virtual void vfn_010();
    virtual void vfn_011();
    virtual void vfn_012();
    virtual void vfn_013();
    virtual void vfn_014();
    virtual void vfn_015();
    virtual void vfn_016();
    virtual void vfn_017();
    virtual void vfn_018();
    virtual void vfn_019();
    virtual void vfn_020();
    virtual void vfn_021();
    virtual void vfn_022();
    virtual void vfn_023();
    virtual void vfn_024();
    virtual void vfn_025();
    virtual void vfn_026();
    virtual void vfn_027();
    virtual void vfn_028();
    virtual void vfn_029();
    virtual void vfn_030();
    virtual void vfn_031();
    virtual void vfn_032();
    virtual void vfn_033();
    virtual void vfn_034();
    virtual void vfn_035();
    virtual void vfn_036();
    virtual void vfn_037();
    virtual void vfn_038();
    virtual void vfn_039();
    virtual void vfn_040();
    virtual void vfn_041();
    virtual void vfn_042();
    virtual void vfn_043();
    virtual void vfn_044();
    virtual void vfn_045();
    virtual void vfn_046();
    virtual void vfn_047();
    virtual void vfn_048();
    virtual void vfn_049();
    virtual void vfn_050();
    virtual void vfn_051();
    virtual void vfn_052();
    virtual void vfn_053();
    virtual void vfn_054();
    virtual void vfn_055();
    virtual void vfn_056();
    virtual void vfn_057();
    virtual void vfn_058();
    virtual void vfn_059();
    virtual void vfn_060();
    virtual void vfn_061();
    virtual void vfn_062();
    virtual void vfn_063();
    virtual void vfn_064();
    virtual void vfn_065();
    virtual void vfn_066();
    virtual void vfn_067();
    virtual void vfn_068();
    virtual void vfn_069();
    virtual void vfn_070();
    virtual void vfn_071();
    virtual void vfn_072();
    virtual void vfn_073();
    virtual void vfn_074();
    virtual void vfn_075();
    virtual void vfn_076();
    virtual void vfn_077();
    virtual void vfn_078();
    virtual void vfn_079();
    virtual void vfn_080();
    virtual void vfn_081();
    virtual void vfn_082();
    virtual void vfn_083();
    virtual void vfn_084();
    virtual void vfn_085();
    virtual void vfn_086();
    virtual void vfn_087();
    virtual void vfn_088();
    virtual void vfn_089();
    virtual void vfn_090();
    virtual void vfn_091();
    virtual void vfn_092();
    virtual void vfn_093();
    virtual void vfn_094();
    virtual void vfn_095();
    virtual void vfn_096();
    virtual void vfn_097();
    virtual void vfn_098();
    virtual void vfn_099();
    virtual void vfn_100();
    virtual void vfn_101();
    virtual void vfn_102();
    virtual void vfn_103();
    virtual void vfn_104();
    virtual void vfn_105();
    virtual void vfn_106();
    virtual void vfn_107();
    virtual void vfn_108();
    virtual void vfn_109();
    virtual void vfn_110();
    virtual void vfn_111();
    virtual void vfn_112();
    virtual void vfn_113();
    virtual void vfn_114();
    virtual void vfn_115();
    virtual void vfn_116();
    virtual void vfn_117();
    virtual void vfn_118();
    virtual void vfn_119();
    virtual void vfn_120();
    virtual void vfn_121();
    virtual void vfn_122();
    virtual void vfn_123();
    virtual void vfn_124();
    virtual void vfn_125();
    virtual void vfn_126();
    virtual void vfn_127();
    virtual void vfn_128();
    virtual void vfn_129();
    virtual void vfn_130();
    virtual void vfn_131();
    virtual void vfn_132();
    virtual void vfn_133();
    virtual void vfn_134();
    virtual void vfn_135();
    virtual void vfn_136();
    virtual void vfn_137();
    virtual void vfn_138();
    virtual void OnAnimEvent(const char *szName, int32_t nParam);
};

static __forceinline bool CheckRev(const AnimEventEntry &e, float fStart, float fEnd) {
    return e.m_fTime >= fEnd && e.m_fTime < fStart;
}
static __forceinline bool CheckFwd(const AnimEventEntry &e, float fStart, float fEnd) {
    return e.m_fTime <= fEnd && e.m_fTime > fStart;
}
void __cdecl sub_00603700(AnimEventReceiver *pReceiver, AnimEventTrack *pTrack, float fStart, float fEnd, uint32_t nFlags);
static __forceinline void __cdecl DispatchStep(AnimEventReceiver *pReceiver, AnimEventTrack *pTrack, float fStart, float fEnd, uint32_t nFlags) {
    if (nFlags & 2) {
        sub_00603700(pReceiver, pTrack, -1000000000.0f, 1000000000.0f, nFlags & ~2u);
        return;
    }
    if (nFlags & 1) {
        if (fStart < fEnd) {
            sub_00603700(pReceiver, pTrack, fStart, -1000000000.0f, nFlags);
            sub_00603700(pReceiver, pTrack, 1000000000.0f, fEnd, nFlags);
            return;
        }
    } else {
        if (fStart > fEnd) {
            sub_00603700(pReceiver, pTrack, fStart, 1000000000.0f, nFlags);
            sub_00603700(pReceiver, pTrack, -1000000000.0f, fEnd, nFlags);
            return;
        }
    }
    if (nFlags & 1) {
        for (int32_t i = pTrack->m_nEventCount - 1; i >= 0; --i) {
            if (CheckRev(pTrack->m_pEvents[i], fStart, fEnd)) {
                pReceiver->OnAnimEvent(pTrack->m_pEvents[i].m_szName, pTrack->m_pEvents[i].m_nParam);
            }
        }
    } else {
        for (int32_t i = 0; i < pTrack->m_nEventCount; ++i) {
            if (CheckFwd(pTrack->m_pEvents[i], fStart, fEnd)) {
                pReceiver->OnAnimEvent(pTrack->m_pEvents[i].m_szName, pTrack->m_pEvents[i].m_nParam);
            }
        }
    }
}
void __cdecl sub_00603700(AnimEventReceiver *pReceiver, AnimEventTrack *pTrack, float fStart, float fEnd, uint32_t nFlags) {
    if (nFlags & 2) {
        DispatchStep(pReceiver, pTrack, -1000000000.0f, 1000000000.0f, nFlags & ~2u);
        return;
    }
    if (nFlags & 1) {
        if (fStart < fEnd) {
            DispatchStep(pReceiver, pTrack, fStart, -1000000000.0f, nFlags);
            DispatchStep(pReceiver, pTrack, 1000000000.0f, fEnd, nFlags);
            return;
        }
    } else {
        if (fStart > fEnd) {
            DispatchStep(pReceiver, pTrack, fStart, 1000000000.0f, nFlags);
            DispatchStep(pReceiver, pTrack, -1000000000.0f, fEnd, nFlags);
            return;
        }
    }
    if (nFlags & 1) {
        for (int32_t i = pTrack->m_nEventCount - 1; i >= 0; --i) {
            if (CheckRev(pTrack->m_pEvents[i], fStart, fEnd)) {
                pReceiver->OnAnimEvent(pTrack->m_pEvents[i].m_szName, pTrack->m_pEvents[i].m_nParam);
            }
        }
    } else {
        for (int32_t i = 0; i < pTrack->m_nEventCount; ++i) {
            if (CheckFwd(pTrack->m_pEvents[i], fStart, fEnd)) {
                pReceiver->OnAnimEvent(pTrack->m_pEvents[i].m_szName, pTrack->m_pEvents[i].m_nParam);
            }
        }
    }
}
