// Function: je_audio_00676370
// Address:  0x00676370 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:21:13.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676370
/*
 * Notes:
 * CSoundStreamController::ReleaseAudioResources (VA 0x00676370, 73 bytes, Audio_Vorbis_Sound.cpp) tears down four heap-allocated polymorphic audio sub-objects owned by a sound/stream controller and resets all four member pointers to `NULL`.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CSoundStreamController*`): Audio stream/channel controller instance (`__thiscall`, 0 stack args):
 *   - `+0x48`: `CAudioResourceBase* m_pPrimaryDecoder` (polymorphic object with virtual destructor at vtable slot 0).
 *   - `+0x4c`: `CAudioResourceBase* m_pSecondaryDecoder` (polymorphic object with virtual destructor at vtable slot 0).
 *   - `+0x50`: `CAudioResourceBase* m_pPrimaryBuffer` (polymorphic object with virtual destructor at vtable slot 0).
 *   - `+0x54`: `CAudioResourceBase* m_pSecondaryBuffer` (polymorphic object with virtual destructor at vtable slot 0).
 * 
 * Algorithm & Edge Cases:
 * 1. Deletes `m_pSecondaryDecoder` (`+0x4c`) and `m_pPrimaryDecoder` (`+0x48`) via each object's scalar deleting destructor (`vtable[0](1)`), guarded by null checks, then clears both pointers to `NULL`.
 * 2. Deletes `m_pPrimaryBuffer` (`+0x50`) and `m_pSecondaryBuffer` (`+0x54`) via `vtable[0](1)` with null checks, then clears both pointers to `NULL`.
 * 3. Safe to call repeatedly or on partially initialized controllers because every pointer is null-checked before deletion and zeroed afterward.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy`) keeps `0` in `edi` across all four null checks and zero stores, alternates `eax`/`edx` for vtable pointer loads across the four virtual deleting-destructor calls (`push 1; call [reg]`), and hoists the load/compare of `[esi+0x50]` ahead of the zero stores to `[esi+0x4c]` and `[esi+0x48]`.
 */

#include "je_common.h"

class CAudioResourceBase {
public:
    virtual ~CAudioResourceBase();
};

class CSoundStreamController {
public:
    unsigned char m_pad00[0x48];
    CAudioResourceBase* m_pPrimaryDecoder;
    CAudioResourceBase* m_pSecondaryDecoder;
    CAudioResourceBase* m_pPrimaryBuffer;
    CAudioResourceBase* m_pSecondaryBuffer;

    void ReleaseAudioResources();
};

void CSoundStreamController::ReleaseAudioResources() {
    delete m_pSecondaryDecoder;
    delete m_pPrimaryDecoder;
    m_pSecondaryDecoder = 0;
    m_pPrimaryDecoder = 0;
    delete m_pPrimaryBuffer;
    delete m_pSecondaryBuffer;
    m_pPrimaryBuffer = 0;
    m_pSecondaryBuffer = 0;
}
