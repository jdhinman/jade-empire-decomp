// Function: je_anim_0045ebd0
// Address:  0x0045ebd0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:46:15.853Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045ebd0
/*
 * Notes:
 * Animation_Skeleton.cpp container cleanup (thiscall, this in ECX->ESI, 0 stack args, frameless /Oy, no EBP, no stack locals). Layout: +0 IAnimObj** m_arr array of refcounted anim nodes, +4/+8 two int counts summed as total (mov eax,[esi+8]; add eax,[esi+4]), +0xC auxiliary buffer always freed, +0x10 padding unused here, +0x14 optional buffer freed only if non-null then nulled. Logic: if m_arr null skip to tail; hoisted unsigned i in EDI lets compiler push edi once and xor before the count je; if total==0 skip loop but still free array; loop reloads total into EAX each iteration (forgiving stale writes), loads base into ECX then element ECX=[base+i*4], null-checks element, vcall [EDX] with push 1 (Release(1)/destructor-like), increments and jb (unsigned) for total. After loop frees array via cdecl helper (mov ecx,[esi]; push ecx; call; add esp,4), pops EDI after that call, frees +0xC unconditionally, then conditional free of +0x14 with null-store. Used by Animation skeleton teardown (caller je_game_00423e40). MSVC2003 idiom: unsigned index gives jb not jl, do-while avoids top test, hoisted index forces early push/late pop scheduling.
 */

#include "je_common.h"
struct IAnimObj { virtual void Release(int v); };
extern "C" void __cdecl MyFree(void* p);
struct MyAnim { IAnimObj** m_arr; int m_c1; int m_c2; void* m_p1; int m_pad; void* m_p2; void Cleanup(); };
void MyAnim::Cleanup() { if (m_arr) { unsigned int i = 0; if (m_c2 + m_c1 != 0) { do { IAnimObj* p = m_arr[i]; if (p) p->Release(1); ++i; } while (i < (unsigned int)(m_c2 + m_c1)); } MyFree(m_arr); } MyFree(m_p1); if (m_p2) { MyFree(m_p2); m_p2 = 0; } }
