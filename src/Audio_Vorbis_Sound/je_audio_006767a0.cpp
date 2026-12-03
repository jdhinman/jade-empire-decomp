// Function: je_audio_006767a0
// Address:  0x006767a0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:36:10.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006767a0
/*
 * Notes:
 * Jade Empire Audio_Vorbis_Sound.cpp object init at 0x6767a0 (48 bytes). Constructs a Vorbis sound voice: stores vtable, clears three DWORDs at 0x04/0x08/0x0c (likely format flags, sample rate, channel state), sets 0x10 to -1 as invalid-handle sentinel (loop count / stream index / decode cursor), clears 0x14/0x18/0x1c (probable Ogg/Vorbis decoder pointers: codebook, floor, residue or buffer start/cur/end), and clears 0x20-0x2c tail (output PCM pointer, bytes remaining, Miles voice handle, fade state). Called from CRT init paths, so this is default construction before Open/Load fills real values. For modders: hook here to log voice allocation, force silence by skipping fill, enlarge struct for custom DSP, or reset sentinel to detect use-before-open bugs. Codegen quirk: MSVC2003 /O2 preserves body assignment order, so source must list 0x14-group before 0x04-group despite declaration order.
 */

class AudioVorbisSound6767A0 {
public:
    virtual void Dummy();
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    AudioVorbisSound6767A0();
};
void AudioVorbisSound6767A0::Dummy() {}
AudioVorbisSound6767A0::AudioVorbisSound6767A0() {
    m_14 = 0;
    m_18 = 0;
    m_1c = 0;
    m_04 = 0;
    m_08 = 0;
    m_0c = 0;
    m_10 = -1;
    m_20 = 0;
    m_24 = 0;
    m_28 = 0;
    m_2c = 0;
}
