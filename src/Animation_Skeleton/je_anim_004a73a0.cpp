// Function: je_anim_004a73a0
// Address:  0x004a73a0 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:34:16.044Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a73a0
/*
 * Notes:
 * Per-frame animation event dispatcher (VA 0x004a73a0). Layout and ABI: non-static member, __thiscall (this in ECX), one stack dword argument, ret 0x4, 0x8-byte local frame with two dword slots initialised to -1 in declaration order; the object exposes an enable/validity dword at +0x94 and a secondary dispatch interface at +0xa0 (used as a base pointer held in a callee-saved register across the three later calls). Control flow: return 0 when the +0x94 field is zero; otherwise fill the first slot through an imported __stdcall resource helper and return 0 if it reports failure; then call the object's virtual method with both slots and the address of the module-wide table at 0x4a7000, returning 0 on failure; on success issue three calls on the +0xa0 interface with opcodes 0x9, 0x7 and 0xa, the same this and the second slot, then return 1. Invariants: the resource helper fills the first slot before the dispatch consumes it, so the callee never sees an uninitialised pointer; a failed guard leaves animation state unchanged for that frame, which is why the failure paths return before any opcode is sent. Compiler notes: the tail's push edi is the +0xa0 base kept live across three calls, and the /G7 pass is what reproduces the target's immediate forms exactly.
 */

struct Gen {
    int Meth3(void* a, void* b, void* c);
    int Meth4(int a, void* b, void* c, void* d);
};

extern "C" int __stdcall ResFunc(void*);

extern char g_animTable[];

struct ThisClass {
    char _p0[0x94];
    int f94;
    char _p1[0x8];
    int Foo(int arg);
};

int ThisClass::Foo(int arg) {
    int locA = -1;
    int locB = -1;
    if (f94 == 0) return 0;
    if (!ResFunc(&locA)) return 0;
    Gen* gThis = reinterpret_cast<Gen*>(this);
    if (gThis->Meth3(&locB, &locA, g_animTable) == 0) return 0;
    Gen* gA0 = reinterpret_cast<Gen*>(reinterpret_cast<char*>(this) + 0xa0);
    gA0->Meth4(0x9, this, &locB, g_animTable);
    gA0->Meth4(0x7, this, &locB, g_animTable);
    gA0->Meth4(0xa, this, &locB, g_animTable);
    return 1;
}
