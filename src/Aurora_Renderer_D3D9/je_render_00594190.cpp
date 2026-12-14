// Function: je_render_00594190
// Address:  0x00594190 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:59:51.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594190
/*
 * Notes:
 * Role & Subsystem: Shader/renderer constant-offset to compact slot-index mapper (modeled as CShaderConstantMapper::MapConstantOffsetToSlot in Aurora_Renderer_D3D9.cpp), called by three D3D9 shader setup/binding routines (0x00594520, 0x00594c4e, 0x00595340).
 * 
 * Parameters & Calling Convention:
 * - Calling convention: __thiscall (or __stdcall with 1 32-bit signed integer argument at [esp+0x4], callee cleans 4 bytes via ret 0x4; this pointer in ECX is unused).
 * - Input: nOffset (signed 32-bit int) — constant/register offset identifier.
 * - Return value: compact 0-based slot index in EAX (0 for unrecognized offsets).
 * 
 * Algorithm & Mapping Table:
 * 1. Contiguous range [0x30, 0x4F] maps linearly to [12, 43] via nOffset - 0x24 (36).
 * 2. 4-byte-strided offsets in [0x00, 0x2C] map to nOffset / 4, checked in three explicit groups:
 *    - High block: 0x20->8, 0x24->9, 0x28->10, 0x2C->11.
 *    - Mid block: 0x18->6, 0x1C->7.
 *    - Low block: 0x00->0, 0x04->1, 0x08->2, 0x0C->3, 0x10->4, 0x14->5.
 * 3. Any other value (including negative values, non-4-byte-aligned values below 0x30, or values > 0x4F) returns 0.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Pure, leaf, stateless function with zero stack frame and zero memory writes.
 * - MSVC 7.1 (/O2) preserves the exact sequential if-return order (preventing jump-table generation) and lowers the final (nOffset == 0x14) ? 5 : 0 check into a branchless setne/sub/and sequence in ECX.
 */

#include "je_common.h"

class CShaderConstantMapper {
public:
    int MapConstantOffsetToSlot(int nOffset);
};

int CShaderConstantMapper::MapConstantOffsetToSlot(int nOffset) {
    if (nOffset >= 0x30 && nOffset <= 0x4f) {
        return nOffset - 0x24;
    }
    if (nOffset == 0x20) {
        return 8;
    }
    if (nOffset == 0x24) {
        return 9;
    }
    if (nOffset == 0x28) {
        return 10;
    }
    if (nOffset == 0x2c) {
        return 11;
    }
    if (nOffset == 0x18) {
        return 6;
    }
    if (nOffset == 0x1c) {
        return 7;
    }
    if (nOffset == 0x00) {
        return 0;
    }
    if (nOffset == 0x04) {
        return 1;
    }
    if (nOffset == 0x08) {
        return 2;
    }
    if (nOffset == 0x0c) {
        return 3;
    }
    if (nOffset == 0x10) {
        return 4;
    }
    if (nOffset == 0x14) {
        return 5;
    }
    return 0;
}
