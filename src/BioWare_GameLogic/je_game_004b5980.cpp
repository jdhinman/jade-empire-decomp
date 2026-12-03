// Function: je_game_004b5980
// Address:  0x004b5980 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:58.382Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b5980
/*
 * Notes:
 * Purpose: Member teardown/cleanup routine on a BioWare game-logic audio container (CAudioBank, __thiscall with `this` in ECX, 0 stack arguments) that stops and releases two dynamic arrays of 0x5c-byte sound channel objects (calling `je_audio_00676460` with flag 1 on each active entry) and frees two auxiliary heap buffers.
 * 
 * Struct Layout:
 * - +0x00: `uint32_t m_flags` (untouched by this routine)
 * - +0x04: `CSoundChannel* m_pPrimaryChannels` (array of `0x5c`-byte objects with non-virtual destructor)
 * - +0x08: `CSoundChannel* m_pSecondaryChannels` (second array of `0x5c`-byte objects)
 * - +0x0c: `uint32_t m_nSecondaryCount` (unsigned element count for `+0x08`, uses `jbe`/`jb`)
 * - +0x10: `uint32_t m_nPrimaryCount` (unsigned element count for `+0x04`, uses `jbe`/`jb`)
 * - +0x14: `uint32_t* m_pPrimaryIds` (auxiliary heap buffer freed via guarded `delete[]`)
 * - +0x18: `uint32_t* m_pSecondaryIds` (auxiliary heap buffer freed via guarded `delete[]`)
 * 
 * ABI & Codegen Rationale:
 * - Each channel array is guarded with `if (ptr != 0)`, iterates `0 .. count-1` with an unsigned loop counter (`uint32_t`) and stride `0x5c` invoking the 1-arg `__thiscall` stop method (`push 1`), then invokes C++ `delete[]`.
 * - Because `CSoundChannel` declares a non-virtual non-trivial destructor, MSVC .NET 2003 emits an inline null check (reloading the pointer after the potentially aliasing member calls), reads the leading array-cookie element count at `[eax-4]`, passes `(&~CSoundChannel, count, 0x5c, ptr)` to `__ehvec_dtor` (`je_crt_006b2816`, `__stdcall`, callee-cleanup), and passes `ptr - 4` to `operator delete[]` (`je_crt_006b2306`, `__cdecl`, `add esp, 4`). Because `__ehvec_dtor` handles exception safety internally, `/EHsc` does not emit an SEH frame in this function.
 * - Matching the exact byte size of the first `delete[]` block naturally produces the 2-byte `mov edi, edi` loop alignment NOP before the second loop.
 * 
 * Edge Cases & Modding Notes:
 * - Safe when any of the four pointers is NULL; if a channel array pointer is non-NULL with count 0, the stop loop is skipped via `jbe` while `delete[]` still destroys the allocated array using its hidden cookie at `[ptr-4]`.
 * - This routine does NOT null out any of the four pointers or zero the counts; callers must either be destroying the parent object or reset those fields afterward to avoid double-free hazards.
 */

#include "je_common.h"

struct CSoundChannel {
    uint8_t data[0x5c];
    ~CSoundChannel();
    void Stop(int32_t flag);
};

struct CAudioBank {
    uint32_t m_flags;
    CSoundChannel *m_pPrimaryChannels;
    CSoundChannel *m_pSecondaryChannels;
    uint32_t m_nSecondaryCount;
    uint32_t m_nPrimaryCount;
    uint32_t *m_pPrimaryIds;
    uint32_t *m_pSecondaryIds;

    void sub_004b5980();
};

void CAudioBank::sub_004b5980()
{
    if (m_pPrimaryChannels != 0)
    {
        for (uint32_t i = 0; i < m_nPrimaryCount; ++i)
        {
            m_pPrimaryChannels[i].Stop(1);
        }
        delete[] m_pPrimaryChannels;
    }
    if (m_pSecondaryChannels != 0)
    {
        for (uint32_t i = 0; i < m_nSecondaryCount; ++i)
        {
            m_pSecondaryChannels[i].Stop(1);
        }
        delete[] m_pSecondaryChannels;
    }
    if (m_pPrimaryIds != 0)
    {
        delete[] m_pPrimaryIds;
    }
    if (m_pSecondaryIds != 0)
    {
        delete[] m_pSecondaryIds;
    }
}
