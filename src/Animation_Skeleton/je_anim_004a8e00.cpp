// Function: je_anim_004a8e00
// Address:  0x004a8e00 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:51:49.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8e00
/*
 * Notes:
 * Animation skeleton stride-16 array accessor (Animation_Skeleton.cpp, 33B leaf, called from game 0x4751b0 and anim 0x4a95f0). Layout: +0x294 base pointer to 16-byte elements (Vector4/Quaternion or 4-dword record), +0x298 signed count. Input: this in ECX, idx as INT stack arg (ret 0x4 __thiscall). Behavior: EAX=idx; test+jl rejects idx<0; cmp+jge against count rejects idx>=count; both funnel to shared xor-eax NULL tail. In-range path: shl eax,4 (idx*16) then add base, returning element pointer. Edge cases: negative idx returns NULL (signed check before unsigned bound); idx==count is OOB; count<=0 always NULL; NULL base would crash so callers guarantee allocation. Role: safe bone/frame lookup for 16-byte records; NULL means invalid slot. MSVC .NET 2003 /O2 idiom: signed test first, then bound cmp, single shared null block, pointer arithmetic via shl/add.
 */

struct Elem16 { unsigned a,b,c,d; };
struct S004A8E00 { char pad[0x294]; Elem16* base; int count; Elem16* Get(int idx); };
Elem16* S004A8E00::Get(int idx) { if (idx < 0 || idx >= count) return 0; return &base[idx]; }
