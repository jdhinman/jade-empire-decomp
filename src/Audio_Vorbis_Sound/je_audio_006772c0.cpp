// Function: je_audio_006772c0
// Address:  0x006772c0 (538 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:05:00.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006772c0
/*
 * Notes:
 * Audio_Vorbis_Sound.cpp __thiscall playback entry point (VA 0x006772C0, 538 bytes, 168 instructions, ret 0x8) on AudioVorbisSound. Takes (soundId, variationIdx) and plays a 3D Vorbis sound event if audio is enabled and within audible range. Struct offsets: global AudioManager* g_pAudio has enabled flag at +0x260, listener Vector3 position at +0x268, and occlusion flag at +0x2D4; SoundEntry (returned by FindSoundEntry) has soundId at +0x04, playerId at +0x08, variation count at +0x14, 48-byte SoundVariation array at +0x18 (wave data ptr at +0x24 -> AudioWaveData maxDist float at +0x14 and hasMaxDist byte at +0x159), and cached maxDist float at +0x34; AudioVorbisSound has vtable at +0x00 (slot 0 SetMaxDist(float), slot 9 +0x24 occlusion query), voice handle pointer at +0x08, max range float at +0x0C, 3D world position Vector3 at +0x14, and sub-object pointer at +0x30 (vtable slot 10 +0x28). ABI and codegen notes: MSVC .NET 2003 allocates a 0x20-byte frame overlapping two 12-byte Vector3 temporaries across three scopes (initial inline distance cull against entry->m_fMaxDist != 0.0f, scoped Vector3Sub + Vector3Length range cull against m_fMaxRange, and local Vector3 copy passed as (x, z, y) doubles to the null-handle diagnostic logger), reuses the dead first stack arg slot for local float maxDist, and folds the variation index clamp using an explicit -1 check followed by unsigned bounds check. Edge cases: returns early if audio is disabled, sound/player lookup fails, player is invalid or rejects CanPlay, listener distance >= maxDist or >= m_fMaxRange, or AllocateVoice fails; clamps variationIdx == -1 or out-of-range indices to 0 when variationCount > 0; clears occlusion flag if both vfn_24 and m_pSubObj30->vfn_28 return non-zero; logs (x, z, y) if *m_pVoiceHandle == 0 before calling player->Play.
 */

#include "je_common.h"

struct AudioWaveData {
    uint8_t m_pad00[0x14];
    float m_fMaxDist;
    uint8_t m_pad18[0x141];
    uint8_t m_bHasMaxDist;
};

struct SoundVariation {
    uint8_t m_pad00[0x24];
    AudioWaveData* m_pWaveData;
    uint8_t m_pad28[0x08];
};

struct SoundEntry {
    uint32_t m_pad00;
    uint32_t m_nSoundId;
    uint32_t m_nPlayerId;
    uint32_t m_pad0c;
    uint32_t m_pad10;
    int32_t m_nVariationCount;
    SoundVariation* m_pVariations;
    uint32_t m_pad1c[6];
    float m_fMaxDist;
};

struct SoundPlayer {
    int32_t IsValid();
    int32_t CanPlay(uint32_t soundId, int32_t variationIdx);
    void Play(int32_t voiceHandle, uint32_t soundId, int32_t variationIdx, int32_t flag, int32_t* outHandle);
};

struct AudioManager {
    uint8_t m_pad000[0x260];
    int32_t m_bEnabled;
    uint32_t m_pad264;
    Vector3 m_vListenerPos;
    uint8_t m_pad274[0x60];
    int32_t m_bOcclusionEnabled;

    SoundEntry* FindSoundEntry(uint32_t id);
    SoundPlayer* FindSoundPlayer(uint32_t playerId);
    void UpdateAudioState();
    Vector3 GetListenerPos();
};

struct SubObject30 {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual int32_t vfn_28();
};

extern AudioManager* g_pAudio;
extern const char g_szErrorFmt[];
extern float __cdecl Vector3Length(const Vector3* v);
extern Vector3* __cdecl Vector3Sub(Vector3* out, const Vector3& a, const Vector3& b);
extern void __cdecl LogAudioError(const char* fmt, ...);

struct AudioVorbisSound {
    virtual void SetMaxDist(float dist);
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual int32_t vfn_24();

    uint32_t m_pad04;
    int32_t* m_pVoiceHandle;
    float m_fMaxRange;
    uint32_t m_pad10;
    Vector3 m_vPos;
    uint32_t m_pad20[4];
    SubObject30* m_pSubObj30;

    int32_t AllocateVoice();
    void sub_006772c0(uint32_t soundId, int32_t variationIdx);
};

void AudioVorbisSound::sub_006772c0(uint32_t soundId, int32_t variationIdx) {
    int32_t outHandle = 0;
    if (!g_pAudio->m_bEnabled) {
        return;
    }
    SoundEntry* entry = g_pAudio->FindSoundEntry(soundId);
    if (!entry) {
        return;
    }
    if (entry->m_fMaxDist != 0.0f) {
        Vector3 listenerPos = g_pAudio->m_vListenerPos;
        Vector3 diff;
        diff.x = listenerPos.x - m_vPos.x;
        diff.y = listenerPos.y - m_vPos.y;
        diff.z = listenerPos.z - m_vPos.z;
        if (Vector3Length(&diff) >= entry->m_fMaxDist) {
            return;
        }
    }
    SoundPlayer* player = g_pAudio->FindSoundPlayer(entry->m_nPlayerId);
    if (!player) {
        return;
    }
    if (!player->IsValid()) {
        return;
    }
    if (!player->CanPlay(entry->m_nSoundId, variationIdx)) {
        return;
    }
    g_pAudio->UpdateAudioState();
    float maxDist = 0.0f;
    if (entry->m_nVariationCount > 0) {
        int32_t idx = variationIdx;
        if (idx == -1) {
            idx = 0;
        }
        if ((uint32_t)idx >= (uint32_t)entry->m_nVariationCount) {
            idx = 0;
        }
        AudioWaveData* wave = entry->m_pVariations[idx].m_pWaveData;
        if (wave->m_bHasMaxDist) {
            maxDist = wave->m_fMaxDist;
        }
    }
    entry->m_fMaxDist = maxDist;
    SetMaxDist(maxDist);
    {
        Vector3 delta;
        if (Vector3Length(Vector3Sub(&delta, g_pAudio->GetListenerPos(), m_vPos)) >= m_fMaxRange) {
            return;
        }
    }
    if (!AllocateVoice()) {
        return;
    }
    int32_t flag = g_pAudio->m_bOcclusionEnabled;
    if (flag && vfn_24() && m_pSubObj30->vfn_28()) {
        flag = 0;
    }
    if (*m_pVoiceHandle == 0) {
        Vector3 pos = m_vPos;
        LogAudioError(g_szErrorFmt, pos.x, pos.z, pos.y);
    }
    player->Play(*m_pVoiceHandle, entry->m_nSoundId, variationIdx, flag, &outHandle);
}
