// Function: je_render_0059d000
// Address:  0x0059d000 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T19:54:04.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d000
/*
 * Notes:
 * sub_0059d000 is a tiny Aurora renderer bookkeeping accessor: it advances a 32-bit counter stored at this+0x54 and returns the updated value. It is __thiscall (this in ECX), takes one stack argument it ignores, and cleans that argument itself, hence ret 0x4. Six renderer callers (je_render_005eeac0, 005f2d30, 0060c230, 006228a0, 00628910, 00628c60) use it to advance render-state or resource counters on an Aurora object; the exact field offset 0x54 fixes the layout of that object. The C++ idiom return ++m_count; inside a member function reproduces the read-modify-write exactly: MSVC 13.10 emits the memory-destination add and then reloads the field for the return value, so no temporary register survives and the three-instruction body is fully determined by the struct layout plus the unused parameter.
 */

struct Counter {
    char pad[0x54];
    int m_count;

    int Bump(int unused);
};

int Counter::Bump(int unused) {
    return ++m_count;
}
