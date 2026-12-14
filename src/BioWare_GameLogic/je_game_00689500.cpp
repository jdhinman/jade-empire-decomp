// Function: je_game_00689500
// Address:  0x00689500 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:49:06.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00689500
/*
 * Notes:
 * Applies a multiplicative scalar factor to a BioWare game-logic audio/media playback controller (CBinkMoviePlayer::SetVolumeScale) and synchronizes both the primary and effective float gain fields.
 * 
 * Parameters and struct layout:
 * - this (ECX): pointer to the playback/controller object.
 * - fScale ([esp+0x4]): single-precision floating-point multiplier applied to the current value.
 * - Offset +0x0C (m_fCurrentVolume): primary float state scaled in place by fScale.
 * - Offset +0x154 (m_fEffectiveVolume): secondary/effective float field updated with the newly scaled result.
 * - Offset +0x1A0 (m_fVolumeScale): stores the raw fScale parameter directly via integer register copy.
 * 
 * Algorithm and codegen:
 * - Loads fScale onto the x87 FPU stack (fld [esp+0x4]) and simultaneously copies its raw 32-bit representation into EAX for storing into m_fVolumeScale (+0x1A0) without an FPU store.
 * - Multiplies st(0) by m_fCurrentVolume (+0x0C), writes the chained assignment result to m_fCurrentVolume via fst (retaining st(0)) and then to m_fEffectiveVolume (+0x154) via fstp, returning with ret 0x4 (__thiscall).
 * - No branches, calls, or NaN/range clamping are performed; callers are responsible for passing valid non-negative scale factors.
 */

class CBinkMoviePlayer {
public:
    unsigned char m_pad00[0xC];
    float m_fCurrentVolume;
    unsigned char m_pad10[0x144];
    float m_fEffectiveVolume;
    unsigned char m_pad158[0x48];
    float m_fVolumeScale;

    void SetVolumeScale(float fScale);
};

void CBinkMoviePlayer::SetVolumeScale(float fScale)
{
    m_fVolumeScale = fScale;
    m_fEffectiveVolume = m_fCurrentVolume = m_fCurrentVolume * fScale;
}
