// Function: je_audio_004b5dd0
// Address:  0x004b5dd0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:31:35.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_004b5dd0
/*
 * Notes:
 * sub_004b5dd0 (VA 0x004b5dd0, Audio_Vorbis_Sound) is a 4-byte __thiscall accessor that returns a pointer to an embedded sub-object at offset +0x48. Sitting in the Vorbis audio TU, it plausibly exposes an embedded stream-info or decoder-state block (libvorbis' vorbis_info/OggVorbis_File structs are commonly embedded by value in a sound object). The VorbisStreamInfo type and its fields are placeholders: only the +0x48 offset is certain. Check callers to see which fields they read through the result. Modding cautions: if this is live decoder state, modifying it while the sound is streaming will corrupt decoding; change audio parameters only while the stream is stopped, or through the engine's own API. The pointer is valid only for the sound object's lifetime and must not be freed. ABI: __thiscall, this in ECX, no stack arguments, plain ret, pointer in EAX.
 */

struct VorbisStreamInfo {
    uint32_t m_channels;
    uint32_t m_sampleRate;
};

class CJadeVorbisSound {
public:
    VorbisStreamInfo* GetStreamInfo();

private:
    uint8_t m_pad00[0x48];
    VorbisStreamInfo m_info;
};

VorbisStreamInfo* CJadeVorbisSound::GetStreamInfo()
{
    return &m_info;
}
