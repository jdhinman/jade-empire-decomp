// Function: je_render_00613900
// Address:  0x00613900 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:29.374Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613900
/*
 * Notes:
 * Purpose: Reads or slices a contiguous block of `size` bytes from an abstract stream/buffer object (`Aurora_Renderer_D3D9.cpp`), supporting both memory-backed and `FILE*`-backed streams. Struct layout of `FileStream`: `+0x00` `void* file` (`FILE*`, NULL when memory-backed), `+0x0c` `uint8_t* cursor` (current read pointer in memory buffer), `+0x10` `uint32_t remaining` (bytes remaining in memory buffer), `+0x1c` `uint32_t offset` (cumulative bytes consumed/position). ABI and codegen rationale: `__cdecl` taking `(uint32_t size, FileStream* stream)`. In the memory path (`file == NULL`), capturing `cursor` first and incrementing `cursor += size` before updating `remaining -= size` and `offset += size` causes MSVC 13.10 to load `eax` (`cursor`) before `ecx` (`size`), keep `ecx` live across `sub`/`add`, and emit `lea edx, [eax+ecx*1]` instead of clobbering `ecx`. In the file path, typing the allocated pointer as `uint8_t*` triggers immediate `mov edi, eax` after `je_crt_006b27aa`, freeing `eax` for `stream->file`, and MSVC merges stack cleanup for both `__cdecl` calls into `add esp, 0x14`. Unsigned comparison `fread(...) < size` emits `cmp eax, ebx; jae`. Edge cases: if `fread` returns fewer than `size` bytes (EOF or I/O error), the allocated buffer is freed via `je_crt_006b2306` and `NULL` is returned; no null check is performed on the `je_crt_006b27aa` result or `remaining` underflow in the memory path.
 */

#include "je_common.h"

extern "C" {
void* __cdecl je_crt_006b27aa(uint32_t size);
uint32_t __cdecl je_crt_006b2fce(void* buf, uint32_t elem_size, uint32_t count, void* file);
void __cdecl je_crt_006b2306(void* ptr);
}

struct FileStream {
    void* file;
    uint8_t pad04[8];
    uint8_t* cursor;
    uint32_t remaining;
    uint8_t pad14[8];
    uint32_t offset;
};

void* __cdecl sub_00613900(uint32_t size, FileStream* stream) {
    if (stream->file == 0) {
        uint8_t* ptr = stream->cursor;
        stream->cursor += size;
        stream->remaining -= size;
        stream->offset += size;
        return ptr;
    }
    uint8_t* buf = (uint8_t*)je_crt_006b27aa(size);
    if (je_crt_006b2fce(buf, 1, size, stream->file) < size) {
        je_crt_006b2306(buf);
        buf = 0;
    }
    return buf;
}
