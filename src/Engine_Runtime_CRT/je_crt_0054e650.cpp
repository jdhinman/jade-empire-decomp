// Function: je_crt_0054e650
// Address:  0x0054e650 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:40:23.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054e650
/*
 * Notes:
 * Message-dispatch helper in the Engine_Runtime_CRT translation unit (sub_0054e650, 26 bytes). It is a non-static __thiscall member function with two stack arguments: arg0 is unused in this path and msg is the message/event identifier. The function returns void; ret 8 cleans both stack slots. If msg equals 1 or equals the address of the module global g_msgAddr (0x75b528), it calls the member helper sub_0054d880 with argument 0 on the same object, leaving this in ECX. The guard is a short-circuit OR: the first test is an immediate compare against 1 and the second loads the global address as an immediate, producing cmp eax,1 / je followed by cmp eax,<addr> / jne. The wrapper is registered as a callback in a class dispatch table and invoked indirectly; it has no locals or stack frame and passes the owning instance straight through to the helper.
 */

#include "je_common.h"

extern int g_msgAddr;   // 0x75B528

struct CBig {
    void Method(int n);
    void Dispatch(int arg0, int msg);
};

void CBig::Dispatch(int arg0, int msg)
{
    if (msg == 1 || msg == (int)&g_msgAddr)
        Method(0);
}
