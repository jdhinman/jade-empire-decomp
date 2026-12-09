// Function: je_render_00647b50
// Address:  0x00647b50 (737 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:16:13.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647b50
/*
 * Notes:
 * Role & Subsystem:
 * Internal Unicode text-layout helper (`IsLineStartProhibitedChar`) in the Aurora renderer text-wrapping subsystem (`Aurora_Renderer_D3D9.cpp`), called by the line-break predicate at 0x00647f80.
 * 
 * Parameters & Global State:
 * - `unsigned short ch` (UTF-16 code unit, passed in `AX` via MSVC 7.1 intra-TU custom register calling convention for a file-local `static` function).
 * - Reads bit 0 of global flag `g_nTextWrapFlags` (VA 0x007ee680), which enables East Asian kinsoku line-start prohibition rules.
 * 
 * Algorithm & Side Effects:
 * Pure side-effect-free predicate. Tests bit 0 of `g_nTextWrapFlags`; if clear, immediately returns `false`. Otherwise checks `ch` linearly against 80 Unicode code points forbidden from beginning a wrapped line: fullwidth/CJK punctuation and closing brackets (U+FF0C..U+FF64, U+FE30..U+FE5E, U+3001..U+301E), ASCII trailing punctuation, typographic dashes/quotes/symbols (U+00B0, U+00B7, U+2013..U+2103, U+FFE0), small hiragana/katakana (U+3041..U+30EE), prolonged sound marks (U+30FC, U+FF70), and halfwidth voicing marks (U+FF9E, U+FF9F).
 * 
 * Edge Cases & Codegen Details:
 * Declaring the function `static __declspec(noinline)` with a same-TU caller causes MSVC 7.1 to promote `ch` into `AX` with a zero-byte stack frame. Returning the 80-way logical-OR chain directly emits `xor eax, eax; ret` / `mov eax, 1; ret` while keeping the early flag-check `return false` inline (`xor al, al; ret`) without tail-merging.
 */

#include "je_common.h"

extern unsigned int g_nTextWrapFlags;

static bool __declspec(noinline) IsLineStartProhibitedChar(unsigned short ch) {
    if ((g_nTextWrapFlags & 1) == 0) {
        return false;
    }

    return (ch == 0xff0c || ch == 0xff0e || ch == 0xff1a || ch == 0xfe30 ||
        ch == 0xfe50 || ch == 0x00b7 || ch == 0xfe56 || ch == 0xff5d ||
        ch == 0x300f || ch == 0xfe5c || ch == 0x201d || ch == 0x003a ||
        ch == 0x005d || ch == 0x2022 || ch == 0x2027 || ch == 0x2026 ||
        ch == 0xfe51 || ch == 0xfe54 || ch == 0xfe57 || ch == 0x3011 ||
        ch == 0x300d || ch == 0xfe5e || ch == 0x301e || ch == 0x003b ||
        ch == 0x007d || ch == 0xff1b || ch == 0xff01 || ch == 0xfe52 ||
        ch == 0xfe55 || ch == 0x3015 || ch == 0x3009 || ch == 0xfe5a ||
        ch == 0x2019 || ch == 0x2032 || ch == 0x0025 || ch == 0x00b0 ||
        ch == 0x2033 || ch == 0x2103 || ch == 0x300b || ch == 0xff05 ||
        ch == 0xff3d || ch == 0xffe0 || ch == 0x2013 || ch == 0x2014 ||
        ch == 0xff61 || ch == 0xff64 || ch == 0x3063 || ch == 0x3083 ||
        ch == 0x3085 || ch == 0x3087 || ch == 0x30c3 || ch == 0x30e3 ||
        ch == 0x30e5 || ch == 0x30e7 || ch == 0x3041 || ch == 0x3043 ||
        ch == 0x3045 || ch == 0x3047 || ch == 0x3049 || ch == 0x308e ||
        ch == 0x30a1 || ch == 0x30a3 || ch == 0x30a5 || ch == 0x30a7 ||
        ch == 0x30a9 || ch == 0x30ee || ch == 0x0022 || ch == 0x0021 ||
        ch == 0x0029 || ch == 0x002c || ch == 0x002e || ch == 0x003f ||
        ch == 0x3001 || ch == 0x3002 || ch == 0x30fc || ch == 0xff09 ||
        ch == 0xff1f || ch == 0xff70 || ch == 0xff9e || ch == 0xff9f);
}

bool CheckLineBreakCandidate(const unsigned short* pCur, const unsigned short* pStart) {
    if (pCur == pStart) {
        return false;
    }
    if (IsLineStartProhibitedChar(*pCur)) {
        return false;
    }
    return true;
}
