// Function: je_audio_006763c0
// Address:  0x006763c0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:43.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006763c0
/*
 * Notes:
 * Function Purpose: Default C++ constructor for the Vorbis audio sound instance in Audio_Vorbis_Sound.cpp (at least 0x5c bytes). It initializes the embedded 12-byte string/resource object at offset +0x30 (via constructor je_crt_00653480), copies a 32-bit global default configuration/parameter value into offset +0x2c, resets the string at +0x30 to an empty string literal via je_crt_006537b0, and initializes all remaining 32-bit state fields to default values before returning `this` in EAX.
 * 
 * Struct Layout & Offsets:
 * - +0x00, +0x04, +0x08: zero-initialized 32-bit fields (stream/buffer pointers or counters)
 * - +0x0c: int32_t initialized to -1 (invalid handle/index sentinel)
 * - +0x10, +0x14, +0x18: zero-initialized 32-bit fields
 * - +0x1c: int32_t initialized to -1 (invalid handle/index sentinel)
 * - +0x20, +0x24: zero-initialized 32-bit fields
 * - +0x28: int32_t initialized to -1 (invalid handle/index sentinel)
 * - +0x2c: 32-bit parameter copied from a global variable (`ds:<addr>`) prior to string assignment
 * - +0x30..+0x3b: 12-byte embedded string/object with non-trivial constructor (`je_crt_00653480`), destructor (invoked by EH unwind funclet), and assignment method (`je_crt_006537b0`)
 * - +0x3c, +0x40, +0x48, +0x4c, +0x50, +0x54, +0x58: zero-initialized 32-bit playback/state fields
 * - +0x44: int32_t initialized to -1 (invalid handle/index sentinel)
 * 
 * ABI & Codegen Rationale: Uses standard MSVC .NET 2003 `__thiscall` constructor ABI (`this` in ECX, 0 stack args, returns `this` in EAX). Because the embedded member at +0x30 has a non-trivial destructor and `Assign` can throw under `/EHsc`, the compiler emits an SEH frame (`fs:0x0`), saves `this` to `[esp+0xc]`, advances the unwind state at `[esp+0x1c]` from -1 to 0 immediately after `m_filename`'s constructor returns, and schedules the global read for `+0x2c` before `Assign` to respect potential global aliasing. Subsequent zero stores use `xor edi, edi` and sentinel stores use `or eax, 0xffffffff` in exact declaration/assignment order.
 * 
 * Edge Cases: If `m_filename.Assign("")` throws an exception (e.g., allocation failure), the SEH unwind handler destroys the already-constructed member at `[this+0x30]` before propagating the exception. No fields are read prior to initialization, and the four `-1` sentinel fields distinguish unassigned audio slots/indices from valid index `0`.
 */

#include "je_common.h"

struct AudioVorbisString {
    char* m_data;
    uint32_t m_len;
    uint32_t m_cap;
    AudioVorbisString();
    ~AudioVorbisString();
    void Assign(const char* text);
};

extern uint32_t g_defaultVorbisParam;

struct sub_006763c0 {
    uint32_t m_field00;
    uint32_t m_field04;
    uint32_t m_field08;
    int32_t m_field0c;
    uint32_t m_field10;
    uint32_t m_field14;
    uint32_t m_field18;
    int32_t m_field1c;
    uint32_t m_field20;
    uint32_t m_field24;
    int32_t m_field28;
    uint32_t m_field2c;
    AudioVorbisString m_filename;
    uint32_t m_field3c;
    uint32_t m_field40;
    int32_t m_field44;
    uint32_t m_field48;
    uint32_t m_field4c;
    uint32_t m_field50;
    uint32_t m_field54;
    uint32_t m_field58;

    sub_006763c0();
};

sub_006763c0::sub_006763c0() {
    m_field2c = g_defaultVorbisParam;
    m_filename.Assign("");
    m_field3c = 0;
    m_field50 = 0;
    m_field54 = 0;
    m_field58 = 0;
    m_field00 = 0;
    m_field04 = 0;
    m_field08 = 0;
    m_field10 = 0;
    m_field14 = 0;
    m_field18 = 0;
    m_field20 = 0;
    m_field24 = 0;
    m_field40 = 0;
    m_field48 = 0;
    m_field4c = 0;
    m_field0c = -1;
    m_field1c = -1;
    m_field28 = -1;
    m_field44 = -1;
}
