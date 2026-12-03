// Function: je_crt_004f7250
// Address:  0x004f7250 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:14.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f7250
/*
 * Notes:
 * Purpose: sub_004f7250 (je_crt_004f7250, 164 bytes, Engine_Runtime_CRT.cpp) is the virtual destructor (__thiscall, this in ECX, 0 stack args, called from je_crt_004f8eb0) of a polymorphic engine object that performs body cleanup via je_crt_004f6930 and tears down five embedded subsystem members plus its polymorphic base class.
 * 
 * Struct Layout & Offsets:
 * - +0x000 (0x68 bytes): BaseObject polymorphic base class (vtable pointer at +0x000), destroyed last via je_crt_004d8da0.
 * - +0x068 (0x120 bytes): AiComponent embedded member, destroyed via je_ai_004dd620.
 * - +0x188 (0x184 bytes): GameComponent embedded member, destroyed via je_game_004e2a50.
 * - +0x30c (0x64 bytes): AudioComponent embedded member, destroyed via je_audio_006766e0.
 * - +0x370 (0x1c bytes): DynamicBuffer embedded member with a heap buffer pointer at +0x370; its inline destructor checks for non-null and frees the pointer using __cdecl je_crt_006b2306.
 * - +0x38c: RenderComponent embedded member, destroyed first among members via je_render_005a1a50.
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /EHsc), the destructor establishes a standard fs:0x0 SEH frame with six unwind states (5 down to 0, then -1), spills this (ESI) to [esp+0x4], resets [esi] to the derived vtable, and calls je_crt_004f6930 at state 5 with ECX still holding this. Members then unwind in reverse declaration order (+0x38c at state 4, inlined +0x370 at state 3, +0x30c at state 2, +0x188 at state 1, +0x68 at state 0, base at state -1). C++ linkage on FreeBuffer ensures the compiler preserves EH state 3 across the conditional free.
 * 
 * Edge Cases: When the buffer pointer at +0x370 is NULL, je_crt_006b2306 is bypassed and teardown proceeds directly to +0x30c. Because the vtable at +0x000 is reset before calling je_crt_004f6930, any virtual calls during cleanup bind to this class rather than derived overrides.
 */

#include "je_common.h"

void __cdecl FreeBuffer(void* p);

struct BaseObject {
    uint8_t m_baseData[0x64];
    virtual ~BaseObject();
};

struct AiComponent {
    uint8_t m_data[0x120];
    ~AiComponent();
};

struct GameComponent {
    uint8_t m_data[0x184];
    ~GameComponent();
};

struct AudioComponent {
    uint8_t m_data[0x64];
    ~AudioComponent();
};

struct DynamicBuffer {
    void* m_pData;
    uint8_t m_extra[0x18];
    ~DynamicBuffer() {
        if (m_pData) {
            FreeBuffer(m_pData);
        }
    }
};

struct RenderComponent {
    uint8_t m_data[0x4];
    ~RenderComponent();
};

struct sub_004f7250 : public BaseObject {
    AiComponent m_ai;
    GameComponent m_game;
    AudioComponent m_audio;
    DynamicBuffer m_buffer;
    RenderComponent m_render;

    void Cleanup();
    virtual ~sub_004f7250();
};

sub_004f7250::~sub_004f7250() {
    Cleanup();
}
