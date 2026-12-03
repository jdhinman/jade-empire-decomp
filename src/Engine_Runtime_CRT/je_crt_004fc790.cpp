// Function: je_crt_004fc790
// Address:  0x004fc790 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:10.696Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fc790
/*
 * Notes:
 * Purpose: Iterates through `count` entries (at `this+0x00`) using `je_crt_004fc6b0(i, arg)`, testing each non-null item's sub-object at offset `+0x1b8` against `&this->field0c` (`this+0x0c`) via `je_crt_004fbaf0`. Returns 1 immediately upon the first match, or 0 otherwise.
 * 
 * Struct Offsets & ABI:
 * - `Container` (`ecx`/`esi`): `+0x00` signed 32-bit `count`, `+0x0c` `field0c` passed by address as the single stack argument to `je_crt_004fbaf0`.
 * - `Item`: `+0x1b8` pointer `SubObj* sub`.
 * - `__thiscall` (`ret 0x4`): takes one 32-bit stack argument `arg` forwarded to `je_crt_004fc6b0`.
 * 
 * Codegen & Edge Cases:
 * - Initializing `int ret = 0` before the `for` loop and assigning `ret = 1; break;` causes MSVC .NET 2003 (`/O2`) to allocate `ret` in `ebp` (`xor ebp, ebp`), shrink-wrap `push ebx` (`arg`) inside the `count > 0` branch (`jle` early exit skips `ebx` save/restore), and emit three separate `ret 0x4` epilogues (`mov eax, ebp` for `count <= 0` and loop fallthrough, `mov eax, 1` for `break`).
 * - Binding `SubObj* s = item->sub;` before invoking `s->je_crt_004fbaf0(&field0c)` preserves the exact evaluation order (`mov eax, [eax+0x1b8]` before `lea ecx, [esi+0xc]; push ecx; mov ecx, eax`).
 * - Edge cases: when `count <= 0`, the loop is skipped and 0 is returned without touching `arg` or calling either helper; null `Item*` entries from `je_crt_004fc6b0` are safely skipped.
 */

#include "je_common.h"

struct SubObj {
    int je_crt_004fbaf0(void* ctx);
};

struct Item {
    uint8_t pad[0x1b8];
    SubObj* sub;
};

struct Container {
    int count;
    int pad1;
    int pad2;
    int field0c;

    Item* je_crt_004fc6b0(int idx, void* arg);
    int sub_004fc790(void* arg);
};

int Container::sub_004fc790(void* arg) {
    int ret = 0;
    for (int i = 0; i < count; ++i) {
        Item* item = je_crt_004fc6b0(i, arg);
        if (item) {
            SubObj* s = item->sub;
            if (s->je_crt_004fbaf0(&field0c)) {
                ret = 1;
                break;
            }
        }
    }
    return ret;
}
