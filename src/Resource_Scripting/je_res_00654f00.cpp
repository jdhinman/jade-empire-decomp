// Function: je_res_00654f00
// Address:  0x00654f00 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:43:11.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654f00
/*
 * Notes:
 * Compares two 16-byte BioWare CResRef resource references case-insensitively for Jade Empire Aurora resource scripting subsystem. Thiscall takes this buffer in ECX and other pointer on stack, walks both with shared pointer edx plus diff edi and index esi capped at 16 to stay inside CResRef fixed buffer. Each side uppercases a-z to A-Z by subtracting 0x20 only inside the range, leaving other bytes untouched, then compares. Returns 0 when all bytes match or early null pair matches, 1 on first mismatch, so short names match zero-padded entries and case-only differences are ignored. Used when resolving resrefs from scripts, 2DA lookups and caller paths in game and CRT helpers. Frameless with push esi and push edi plus loop alignment lea keeps hot path tight. Edge cases: embedded null ends early as equal, bytes above 0x7A pass through, high-bit bytes follow signed versus unsigned range semantics split between sides, 16-iteration cap prevents overread.
 */

#include "je_common.h"
struct R16 { char d[16]; int cmp(const R16* o); };
int R16::cmp(const R16* o) {
    for (unsigned i = 0; i < 16; ++i) {
        char t1 = o->d[i];
        int c1 = (t1 >= 'a' && t1 <= 'z') ? t1 - 32 : t1;
        unsigned char t2 = d[i];
        int c2 = (t2 >= 'a' && t2 <= 'z') ? t2 - 32 : t2;
        if (c1 != c2) return 1;
        if (c1 == 0) break;
    }
    return 0;
}
