// Function: je_game_00456360
// Address:  0x00456360 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:39:50.854Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00456360
/*
 * Notes:
 * Stat-dump helper from the BioWare_GameLogic TU. A class (CStats here) keeps three dword fields at +4/+8/+0xC, each holding either a float value or zero meaning 'unset'; the function compares each field as a float against a shared zero global and, when non-zero, forwards it to a sink object's thiscall method together with a forwarded int key and a literal name (STAT_MAX, STAT_CUR, PACKETS). The sink method (sub_652710) takes (int key, int value, const char* name) with ret 0xC and stores the value in an entry looked up by key/name. Calling convention: __thiscall, this in ECX, two stack args (sink pointer at [esp+4], key at [esp+8]), ret 8, always returns 1. x87 detail: the compare is fucompp + fnstsw/test ah,0x44, so unordered also counts as 'not equal'; the raw bit pattern is passed by taking the address of a local float, which is why the target spills the operand to the stack before both the compare and the push.
 */

#include "je_common.h"

struct CSink {
    int Report(int a3, int value, const char* name);
};

struct CStats {
    int   m_0;        // +0x0
    float m_statMax;  // +0x4
    float m_statCur;  // +0x8
    float m_packets;  // +0xc
    int Method(CSink* sink, int a3);
};

extern float g_zero;

int CStats::Method(CSink* sink, int a3)
{
    { float f = m_statMax; if (f != g_zero) sink->Report(a3, *(int*)&f, "STAT_MAX"); }
    { float f = m_statCur; if (f != g_zero) sink->Report(a3, *(int*)&f, "STAT_CUR"); }
    { float f = m_packets; if (f != g_zero) sink->Report(a3, *(int*)&f, "PACKETS"); }
    return 1;
}
