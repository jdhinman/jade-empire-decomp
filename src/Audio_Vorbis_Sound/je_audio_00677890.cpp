// Function: je_audio_00677890
// Address:  0x00677890 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:37:01.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677890
/*
 * Notes:
 * Purpose: CAudioVorbisSound::sub_00677890 controls playback/pause state for a Vorbis sound object when the global audio manager is enabled. Struct offsets: g_pAudioSystem+0x260 is an int32_t enabled flag (returns immediately if 0). On CAudioVorbisSound (this in ECX): +0x00 is the vtable pointer (slot at +0x08 takes int32_t 0 and returns a stream/handle pointer); +0x04 is an int32_t flag set to (paused == 0) when +0x10 equals -1 (0xFFFFFFFF); +0x10 is an int32_t state/channel index. ABI/codegen: __thiscall with one 32-bit stack arg (ret 0x4). Using int32_t and if (paused == 0) ... else ... causes MSVC 2003 /O2 to emit sete cl for +0x04, share pop esi; ret 0x4 for the early global-disabled return, and duplicate the pop edi; pop esi; ret 0x4 epilogue around je_audio_006765a0 (on handle) and je_audio_00677520(handle) (on this). Edge cases: if GetHandle(0) returns NULL, neither helper is called, though +0x04 may already be updated if +0x10 was -1.
 */

#include "je_common.h"

struct AudioSystem {
    uint8_t pad_0[0x260];
    int32_t m_bEnabled;
};

extern AudioSystem* g_pAudioSystem;

struct VorbisHandle {
    void Start();
};

struct CAudioVorbisSound {
    int32_t m_field_4;
    int32_t m_field_8;
    int32_t m_field_C;
    int32_t m_nState;

    virtual void VFunc0();
    virtual void VFunc1();
    virtual VorbisHandle* GetHandle(int32_t flag);

    void OnHandle(VorbisHandle* handle);
    void sub_00677890(int32_t paused);
};

void CAudioVorbisSound::sub_00677890(int32_t paused) {
    if (g_pAudioSystem->m_bEnabled == 0) {
        return;
    }
    if (m_nState == -1) {
        m_field_4 = (paused == 0);
    }
    VorbisHandle* handle = GetHandle(0);
    if (handle == 0) {
        return;
    }
    if (paused == 0) {
        handle->Start();
    } else {
        OnHandle(handle);
    }
}
