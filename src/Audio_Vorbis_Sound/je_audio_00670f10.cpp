// Function: je_audio_00670f10
// Address:  0x00670f10 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:22.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00670f10
/*
 * Notes:
 * Single-instruction observer thunk over an audio subsystem global (volume/master-state style). Canonical VC7.1 accessor; hook to trap every read while writers stay unmodified.
 */

#include "je_common.h"

extern uint32_t g_audioVal_670f10;

uint32_t sub_00670f10()
{
    return g_audioVal_670f10;
}
