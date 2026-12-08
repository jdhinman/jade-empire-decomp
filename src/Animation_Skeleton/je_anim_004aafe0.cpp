// Function: je_anim_004aafe0
// Address:  0x004aafe0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T19:57:35.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aafe0
/*
 * Notes:
 * Tiny leaf accessor from Animation_Skeleton.cpp: a __thiscall member returning a boolean view of one 32-bit state word at object offset 0x3c0. No stack arguments, no globals, no stores - the entire body is a single memory compare plus setne. Semantics: true when any bit of the state word is set, false only when the word is exactly zero; it is a read-only flag probe, so it is const-safe and the object must be at least 0x3c4 bytes. The offset 0x3c0 pins the owning class layout, and the xor eax,eax form shows MSVC keeping the zero constant in a register under /G7 rather than using an immediate memory compare.
 */

struct Obj {
    char pad[0x3c0];
    int m_state;   // +0x3c0

    bool IsActive();
};

bool Obj::IsActive() {
    return m_state != 0;
}
