// Function: je_audio_00501a00
// Address:  0x00501a00 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:59.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00501a00
/*
 * Notes:
 * Purpose: Non-virtual destructor in Audio_Vorbis_Sound.cpp (sub_00501a00) that tears down an Ogg Vorbis audio sound/stream object. Execution order: (1) calls __cdecl helper je_audio_00501850(&m_vorbisState) on offset +0x20 to release Vorbis stream resources; (2) invokes __thiscall je_audio_00676460(true) on the member at offset +0x60 to flush/reset the buffer; (3) executes `delete m_stream` on the polymorphic pointer at offset +0x00 via its vtable[0] scalar deleting destructor (flag=1); (4) destroys the three non-trivial member subobjects in reverse declaration order: offset +0x60 (je_audio_006766e0), offset +0x54 (je_render_005a1a50), and offset +0x40 (je_render_005a1a50). Struct offsets: +0x00 polymorphic stream pointer (4 B), +0x20 Vorbis state block, +0x40 and +0x54 two instances of the same non-trivial helper class (<=12 B each, spaced by 0x14 and 0x0C), +0x60 decoder/buffer member. ABI & codegen rationale: Under MSVC 2003 /O2 /EHsc, a class destructor with three non-trivial members installs a standard fs:0x0 SEH frame, spills `this` (esi) to [esp+0x8], initializes the EH state to 2 before the potentially-throwing C++ call at +0x20, caches `this+0x60` in edi across `delete m_stream`, and steps the EH state 2 -> 1 -> 0 -> -1 (byte stores for 1 and 0, dword store for -1) as each member destructor runs. The class itself has no vtable because offset +0x00 is loaded and deleted rather than overwritten with a vftable. Edge cases: A null m_stream pointer at +0x00 is safely skipped by the compiler-generated null check before the virtual destructor call, and any exception thrown in the destructor body triggers automatic SEH unwinding of the +0x60, +0x54, and +0x40 subobjects.
 */

#include "je_common.h"

struct VorbisStreamInterface {
    virtual ~VorbisStreamInterface();
};

struct AudioSyncObject {
    uint32_t m_handle;
    ~AudioSyncObject();
};

struct AudioDecoderBuffer {
    uint32_t m_handle;
    void Reset(bool flush);
    ~AudioDecoderBuffer();
};

void __cdecl ClearVorbisStream(void* streamData);

struct sub_00501a00 {
    VorbisStreamInterface* m_stream;
    uint8_t m_pad04[0x1C];
    uint8_t m_vorbisState[0x20];
    AudioSyncObject m_syncA;
    uint8_t m_pad44[0x10];
    AudioSyncObject m_syncB;
    uint8_t m_pad58[0x08];
    AudioDecoderBuffer m_decoderBuffer;

    ~sub_00501a00();
};

sub_00501a00::~sub_00501a00() {
    ClearVorbisStream(m_vorbisState);
    m_decoderBuffer.Reset(true);
    delete m_stream;
}
