// Function: je_render_005c7c40
// Address:  0x005c7c40 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:20:30.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7c40
/*
 * Notes:
 * Role & Subsystem:
 * Direct3D 9 vertex/index buffer usage flag translator in Aurora_Renderer_D3D9.cpp. Called by buffer creation wrappers immediately before invoking IDirect3DDevice9::CreateVertexBuffer (vtable +0x68) and CreateIndexBuffer to convert internal engine buffer flags into a D3DUSAGE bitmask.
 * 
 * Parameters & Return Value:
 * - Calling convention: __cdecl (1 stack argument at [esp+0x4], caller cleans stack, returns uint32_t in EAX).
 * - nBufferFlags (uint32_t): internal Aurora/renderer buffer creation bitmask (only the low 8 bits are inspected).
 * - Returns: D3DUSAGE bitmask suitable for Direct3D 9 buffer creation APIs.
 * 
 * Flag Mapping & Edge Cases:
 * - Bit 1 (0x02) -> D3DUSAGE_DYNAMIC (0x00000200).
 * - Bit 3 (0x08) -> D3DUSAGE_NPATCHES (0x00000100).
 * - Bit 6 (0x40) -> D3DUSAGE_WRITEONLY (0x00000008).
 * - Bit 7 (0x80) -> D3DUSAGE_DYNAMIC (0x00000200).
 * All other bits are ignored; passing 0 returns 0. Both 0x02 and 0x80 map to D3DUSAGE_DYNAMIC (idempotent bitwise OR).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) loads only the low byte into CL (`mov cl, BYTE PTR [esp+4]`), turns the first `|= 0x200` on a zero-initialized accumulator into `mov eax, 0x200`, folds subsequent single-byte OR masks into compact `or ah, 0x1` / `or al, 0x8` / `or ah, 0x2` instructions, and tests bit 7 (0x80) using the byte sign flag (`test cl, cl; jns`).
 */

#include "je_common.h"

static const uint32_t kD3DUsageWriteOnly = 0x00000008;
static const uint32_t kD3DUsageNPatches  = 0x00000100;
static const uint32_t kD3DUsageDynamic   = 0x00000200;

uint32_t ConvertBufferUsageFlagsToD3D(uint32_t nBufferFlags) {
    uint32_t nD3DUsage = 0;

    if (nBufferFlags & 0x02) {
        nD3DUsage |= kD3DUsageDynamic;
    }
    if (nBufferFlags & 0x08) {
        nD3DUsage |= kD3DUsageNPatches;
    }
    if (nBufferFlags & 0x40) {
        nD3DUsage |= kD3DUsageWriteOnly;
    }
    if (nBufferFlags & 0x80) {
        nD3DUsage |= kD3DUsageDynamic;
    }

    return nD3DUsage;
}
