// Function: je_anim_0045f1e0
// Address:  0x0045f1e0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:51:33.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045f1e0
/*
 * Notes:
 * Animation skeleton indexed slot getter (Animation_Skeleton.cpp, 27B leaf). Struct layout: +0 items (void** array of slot payloads/pointers), +4 n1 and +8 n2 whose sum is the valid index bound (BioWare-style split count/base or count+extra). Input: this in ECX, idx as single UINT stack arg (ret 0x4 __thiscall). Behavior: bound=n1+n2 (EDX), idx loaded from [esp+4] into EAX; unsigned cmp eax,edx, jae to OOB path returning NULL (xor eax,eax); else ECX reloaded from [ecx] (array base) and EAX=[base+idx*4]. Edge cases: idx==bound is OOB (jae, not ja); bound==0 always returns NULL; n1+n2 wraps modulo 2^32. Role: safe bone/slot lookup used by je_game_00460300; NULL signals invalid slot so callers must null-check. MSVC .NET 2003 /O2 codegen idiom: bound computed in EDX via mov+add, idx in EAX, single unsigned cmp with forward jae, two ret-0x4 tails; if/else source form (not early-return) is what pins this exact block order.
 */

struct S0045F1E0 { void** items; unsigned n1; unsigned n2; void* Get(unsigned idx); };
void* S0045F1E0::Get(unsigned idx) { unsigned bound = n1 + n2; if (idx < bound) return items[idx]; else return 0; }
