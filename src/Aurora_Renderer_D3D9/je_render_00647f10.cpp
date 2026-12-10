// Function: je_render_00647f10
// Address:  0x00647f10 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:24:07.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647f10
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 Unicode text-wrapping and localization engine (`IsCjkBreakableChar` in `Aurora_Renderer_D3D9.cpp`). Classifies a UTF-16 code unit to determine whether line wrapping may break adjacent to it, supporting CJK ideographs and fullwidth forms while suppressing mid-word breaks on Korean Hangul when Korean-locale flag bit `0x4` is active.
 * 
 * Parameters & Key Struct Offsets:
 * - `ch` (`unsigned short`, passed in `ax` via internal static custom register ABI; `ret`).
 * - `g_nTextLocaleFlags` (`0x7ee680`): global localization bitmask; bit `2` (`0x4`) disables character-level breaking across Korean Hangul ranges so Korean wraps on spaces.
 * 
 * Algorithm & Side Effects:
 * 1. If `(g_nTextLocaleFlags & 0x4) != 0`, returns `false` (`0`) for Hangul Jamo (`0x1100..0x11FF`), Hangul Compatibility Jamo (`0x3130..0x318F`), and Hangul Syllables (`0xAC00..0xD7A3`).
 * 2. Otherwise returns `true` (`1`) if `ch` lies in `0x1100..0x11FF`, `0x3000..0xD7AF` (CJK symbols, kana, CJK Unified Ideographs, Hangul), `0xF900..0xFAFF` (CJK Compatibility Ideographs), or `0xFF00..0xFFDC` (Halfwidth/Fullwidth Forms); else returns `false` (`0`).
 * 3. Pure predicate with no side effects.
 * 
 * Modding & Codegen Notes:
 * Modders translating Jade Empire into Korean, Japanese, or Chinese control Hangul word-wrap vs character-wrap behavior via bit `0x4` of `g_nTextLocaleFlags`. Because the helper is `static` within its translation unit, MSVC 7.1 `/O2` assigns `ch` directly to `ax` (`cmp ax, ...`) with zero stack frame.
 */

extern unsigned int g_nTextLocaleFlags;

static __declspec(noinline) bool IsCjkBreakableChar(unsigned short ch) {
    if ((g_nTextLocaleFlags & 4) != 0) {
        if ((ch >= 0x1100 && ch <= 0x11FF)
            || (ch >= 0x3130 && ch <= 0x318F)
            || (ch >= 0xAC00 && ch <= 0xD7A3)) {
            return false;
        }
    }
    return ((ch >= 0x1100 && ch <= 0x11FF)
        || (ch >= 0x3000 && ch <= 0xD7AF)
        || (ch >= 0xF900 && ch <= 0xFAFF)
        || (ch >= 0xFF00 && ch <= 0xFFDC));
}

bool CanWrapLineAtPosition(const unsigned short* pCur, const unsigned short* pStart) {
    if (pCur == pStart) {
        return false;
    }
    if (IsCjkBreakableChar(*pCur)) {
        return true;
    }
    return IsCjkBreakableChar(pCur[-1]);
}
