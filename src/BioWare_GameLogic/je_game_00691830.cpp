// Function: je_game_00691830
// Address:  0x00691830 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:27.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00691830
/*
 * Notes:
 * Purpose: Tokenizes a mutable NUL-terminated input C-string (`[esp+0x4]`) using delimiter string `g_szTokenDelim` via `je_crt_006b461d` (`strtok`) and copies each extracted token into a caller-supplied array of fixed 256-byte character buffers (`[esp+0x8]`, `char (*tokens)[256]`) using bounded string copy `je_render_005d5000(dst, tok, 0x100)`. Returns the number of tokens stored in EAX (clamped at 30).
 * 
 * Buffer layout & offsets: Each output slot is `0x100` (256) bytes wide, indexed as `tokens + (idx << 8)` up to `0x1e` (30) entries (total buffer capacity 7680 bytes). No struct fields are accessed; `tokens` is passed directly as a base pointer.
 * 
 * ABI & codegen rationale: `__cdecl` free function (0 callee-popped args, caller cleans stack after each call: `add esp, 0x8` for `je_crt_006b461d` and `add esp, 0xc` for `je_render_005d5000`). Initializing `count = 0` (`xor esi, esi`) before the first `strtok` allows shrink-wrapping `push edi; mov edi, [esp+0x10]` inside the non-null `if (tok != 0)` path so empty/delimiter-only inputs return `0` without touching `edi`. Capturing `int32_t idx = count; count++;` before evaluating `tokens[idx]` prevents MSVC .NET 2003 (`/O2 /G7`) from strength-reducing `tokens` into `add edi, 0x100`, instead emitting `mov ecx, esi; shl ecx, 0x8` before `push 0x100; push eax`, followed by `add ecx, edi; push ecx; add esi, 0x1` and 16-byte loop-header alignment (`mov edi, edi`).
 * 
 * Edge cases: If `input` contains no non-delimiter characters (`tok == NULL`), the function returns 0 immediately without reading `tokens`. If more than 30 tokens are present, `count < 30` (`cmp esi, 0x1e; jge`) skips copying tokens 31+ while continuing to drain `je_crt_006b461d(0, delim)` until `NULL`, leaving internal `strtok` state reset and returning 30. Because `je_crt_006b461d` mutates `input` in place, callers must pass a writable buffer.
 */

#include "je_common.h"

extern "C" char* __cdecl je_crt_006b461d(char* str, const char* delim);
extern "C" void __cdecl je_render_005d5000(char* dst, const char* src, int32_t maxLen);

extern const char g_szTokenDelim[];

int32_t __cdecl sub_00691830(char* input, char (*tokens)[256]) {
    int32_t count = 0;
    char* tok = je_crt_006b461d(input, g_szTokenDelim);
    while (tok != 0) {
        if (count < 30) {
            int32_t idx = count;
            count++;
            je_render_005d5000(tokens[idx], tok, 256);
        }
        tok = je_crt_006b461d(0, g_szTokenDelim);
    }
    return count;
}
