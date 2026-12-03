// Function: je_render_005f4760
// Address:  0x005f4760 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:43:44.898Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4760
/*
 * Notes:
 * Renderer conditional-init helper in Aurora_Renderer_D3D9 (thiscall, 0 stack args, frameless, 84 bytes). Flow: (1) ext_f(4, g_val) - cdecl telemetry/log hook, tag 4 with a global dword; caller cleans 8 bytes. (2) Guard on two state fields of this: f54==0 and f58==2 (offsets +0x54/+0x58, likely mode/state pair where 2 is the armed state); this arrives in ECX and is parked in callee-saved ESI across the ext_f call. (3) Object load pair: ECX=global g_g2, EAX=g_g2->f5e8 at +0x5E8 (large renderer globals block, object pointer), EDX=its vtable - a COM-style interface. The vtable slot 0xE4 (entry 57) is invoked as __stdcall with (obj, 0xE, 1); callee cleans 12 bytes, so no add esp between the calls. (4) The slot's integer result (fresh in EAX) is passed as the first arg to cdecl dbg(result, file, 0x6F=111) - a file/line-tagged logger; caller cleans 12. (5) g_flag=1 completion dword. Key codegen insight: the object temp is single-use (dies at the indirect call), so C2 keeps it in EAX rather than a callee-saved reg, and capturing the slot result lets the logger reuse EAX post-call with no reload - which is why the binary shows push eax for both calls. Struct map: G2 { +0x5E8 void* f5e8 }, This54 { +0x54 i32 f54; +0x58 i32 f58 }. For modding: this is a gated device/state callback site - the slot-0xE4 call with (0xE,1) and its logged result are the natural hook/log points for tracing renderer init transitions.
 */

#include "je_common.h"

typedef int (__stdcall* SlotE4)(void*, int, int);

extern uint32_t g_val;
struct G2 {
    uint8_t raw[0x5e8];
    void* f5e8;
};
extern G2* g_g2;
extern uint32_t g_flag;
extern char g_src[];

extern "C" void ext_f(int n, void* v);
extern "C" void dbg(void* a, void* file, int line);

struct This54 {
    uint8_t raw[0x54];
    int32_t f54;
    int32_t f58;

    void sub_005f4760();
};

void This54::sub_005f4760()
{
    ext_f(4, (void*)g_val);
    if (f54 == 0 && f58 == 2)
    {
        void* a = g_g2->f5e8;
        int rr = ((SlotE4)(*(void***)a)[0xe4 / 4])(a, 0xe, 1);
        dbg((void*)rr, (void*)g_src, 0x6f);
        g_flag = 1;
    }
}
