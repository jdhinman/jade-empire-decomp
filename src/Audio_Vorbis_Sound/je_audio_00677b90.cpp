// Function: je_audio_00677b90
// Address:  0x00677b90 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:26:42.779Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677b90
/*
 * Notes:
 * Subsystem & Role: Audio subsystem destructor (`CAudioSoundTrack::~CAudioSoundTrack`, in `Audio_Vorbis_Sound.cpp`, called from `0x0066d600` and `0x0066e720`). Releases two heap-allocated audio component objects owned by the track wrapper.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, 0 stack arguments):
 *   - `+0x00`: `CAudioDecoder* m_pDecoder` — owned pointer to a subobject with a non-virtual destructor at `0x0067dc20`.
 *   - `+0x04`: `CAudioStreamBuffer* m_pStreamBuffer` — owned pointer to a subobject with a non-virtual destructor at `0x00679410`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pDecoder` (`[esi]`) into `edi`; if non-null, invokes its destructor (`0x0067dc20`, `__thiscall`) followed by `operator delete` (`0x006b2306`, `__cdecl`, cleaning 4 bytes via `add esp, 4`).
 * 2. Loads `m_pStreamBuffer` (`[esi+0x4]`) into `esi` (reusing `esi` once `this` is no longer live); if non-null, invokes its destructor (`0x00679410`, `__thiscall`) followed by `operator delete` (`0x006b2306`).
 * 
 * Edge Cases & Codegen:
 * Both deletions are null-safe (standard C++ `delete` semantics) and do not zero the member pointers because the enclosing object is being destroyed. Because neither owned class declares a virtual destructor, MSVC 7.1 (`/O2`) inlines the null checks, direct destructor calls, and `operator delete` calls directly without generating scalar-deleting destructor thunks.
 */

#include "je_common.h"

class CAudioDecoder {
public:
    ~CAudioDecoder();
};

class CAudioStreamBuffer {
public:
    ~CAudioStreamBuffer();
};

class CAudioSoundTrack {
public:
    CAudioDecoder* m_pDecoder;
    CAudioStreamBuffer* m_pStreamBuffer;

    ~CAudioSoundTrack();
};

CAudioSoundTrack::~CAudioSoundTrack() {
    delete m_pDecoder;
    delete m_pStreamBuffer;
}
