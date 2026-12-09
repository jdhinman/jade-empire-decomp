// Function: je_game_006889c0
// Address:  0x006889c0 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:34:24.933Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006889c0
/*
 * Notes:
 * Role / Subsystem:
 * `CSoundEmitter::ResetDefaults` resets all scalar, vector, attenuation, timing, and state fields of a sound-emitter instance (`CSoundEmitter`) to their default construction values. It is called from the emitter constructor (`0x00689520`, vtable `0x007137D0`) and can reinitialize an emitter instance without reallocating owned subobjects.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CSoundEmitter` (0 stack arguments, leaf `__thiscall`).
 * - Core scheduling/category fields: `+0x34` (`m_nPriority = 10`), `+0x4C` (`m_nCategory = 2`).
 * - Spatial kinematics: `+0xD4..+0xDC` (`m_fPosX/Y/Z = 0.0f`), `+0xE0..+0xE8` (`m_fVelX/Y/Z = 0.0f`), `+0x130..+0x138` (`m_fDirX/Y/Z = 0.0f`), `+0x13C..+0x144` (inner/outer cone angles and volume = `0.0f`).
 * - Channel & playback parameters: `+0xEC` (`m_nChannelId = -1`), `+0xF0..+0xFC` (flags, min/max distance, loop count = `0`), `+0x100` (`m_bStreaming = 0`, 1-byte store), `+0x14C` (`m_nDelayMs = 0`), `+0x158..+0x16C` (active voice, pitch, volume, pan, fade target/rate = `0`), `+0x188` (`m_nFadeState = 0`).
 * - Scaling & grouping: `+0x19C` (`m_fMasterScale = 1.0f`), `+0x1A0` (`m_fAttenuationScale = 1.0f`), `+0x1A4` (`m_nGroupId = -1`).
 * - Timing/enablement: `+0x278` (`m_nStartOffsetMs = 0`), `+0x28C` (`m_nIntervalMs = 1000`), `+0x290` (`m_nElapsedMs = 0`), `+0x294` (`m_bEnabled = 1`).
 * 
 * Algorithm & Compiler Codegen:
 * Straight-line branchless leaf method with zero stack usage. Placing a zero initialization before the two `-1` assignments causes MSVC 7.1 `/O2` to allocate `eax = 0` (`xor eax, eax`) first and `edx = -1` (`or edx, 0xffffffff`) second, then reuse `edx` for `0x3f800000` (`1.0f`) after both `-1` stores complete, matching all 39 instructions exactly.
 */

#include "je_common.h"

struct CSoundEmitter {
    uint8_t m_pad00[0x34];
    int32_t m_nPriority;
    uint8_t m_pad38[0x14];
    int32_t m_nCategory;
    uint8_t m_pad50[0x84];
    float m_fPosX;
    float m_fPosY;
    float m_fPosZ;
    float m_fVelX;
    float m_fVelY;
    float m_fVelZ;
    int32_t m_nChannelId;
    uint32_t m_nFlags;
    float m_fMinDistance;
    float m_fMaxDistance;
    uint32_t m_nLoopCount;
    uint8_t m_bStreaming;
    uint8_t m_pad101[0x2F];
    float m_fDirX;
    float m_fDirY;
    float m_fDirZ;
    float m_fInnerConeAngle;
    float m_fOuterConeAngle;
    float m_fOuterConeVolume;
    uint8_t m_pad148[0x4];
    uint32_t m_nDelayMs;
    uint8_t m_pad150[0x8];
    uint32_t m_nActiveVoice;
    float m_fPitch;
    float m_fVolume;
    float m_fPan;
    float m_fFadeTarget;
    float m_fFadeRate;
    uint8_t m_pad170[0x18];
    uint32_t m_nFadeState;
    uint8_t m_pad18C[0x10];
    float m_fMasterScale;
    float m_fAttenuationScale;
    int32_t m_nGroupId;
    uint8_t m_pad1A8[0xD0];
    uint32_t m_nStartOffsetMs;
    uint8_t m_pad27C[0x10];
    uint32_t m_nIntervalMs;
    uint32_t m_nElapsedMs;
    uint32_t m_bEnabled;

    void ResetDefaults();
};

void CSoundEmitter::ResetDefaults() {
    m_nActiveVoice = 0;
    m_nChannelId = -1;
    m_nGroupId = -1;
    m_fFadeRate = 0.0f;
    m_fFadeTarget = 0.0f;
    m_fPosX = 0.0f;
    m_fPosY = 0.0f;
    m_fPosZ = 0.0f;
    m_fVelX = 0.0f;
    m_fVelY = 0.0f;
    m_fVelZ = 0.0f;
    m_nFlags = 0;
    m_fMinDistance = 0.0f;
    m_fMaxDistance = 0.0f;
    m_nLoopCount = 0;
    m_bStreaming = 0;
    m_fDirX = 0.0f;
    m_fDirY = 0.0f;
    m_fDirZ = 0.0f;
    m_fOuterConeAngle = 0.0f;
    m_fInnerConeAngle = 0.0f;
    m_fOuterConeVolume = 0.0f;
    m_nFadeState = 0;
    m_nDelayMs = 0;
    m_nCategory = 2;
    m_nPriority = 10;
    m_fPitch = 0.0f;
    m_fVolume = 0.0f;
    m_fPan = 0.0f;
    m_fMasterScale = 1.0f;
    m_nStartOffsetMs = 0;
    m_nIntervalMs = 1000;
    m_nElapsedMs = 0;
    m_fAttenuationScale = 1.0f;
    m_bEnabled = 1;
}
