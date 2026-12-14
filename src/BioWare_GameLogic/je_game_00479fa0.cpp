// Function: je_game_00479fa0
// Address:  0x00479fa0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:41:24.990Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479fa0
/*
 * Notes:
 * Role & Subsystem: Simple 3D vector setter on a BioWare Aurora game entity/creature object (modeled as CCreatureTransform::SetTargetPosition in BioWare_GameLogic.cpp) that stores a by-value Vector3 into offset +0x1D0.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 12-byte Vector3 passed by value at [esp+0x4..+0xC]; callee cleans 12 bytes via ret 0xC).
 * - +0x1D0 (12 B): m_vTargetPosition (Vector3: x at +0x1D0, y at +0x1D4, z at +0x1D8).
 * 
 * Algorithm & Side Effects:
 * 1. Loads x and y from the stack argument into EAX and EDX, advances ECX by 0x1D0, and writes x (+0x0) and y (+0x4).
 * 2. Loads z from [esp+0xC] into EAX, writes z (+0x8), and returns via ret 0xC.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Pure leaf setter with zero branches, zero stack frame, and zero callee-saved registers.
 * - MSVC 7.1 (/O2) copies the 12-byte struct using three 32-bit integer moves (EAX/EDX) rather than x87 float loads/stores, avoiding NaN normalization overhead.
 */

#include "je_common.h"

class CCreatureTransform {
public:
    unsigned char m_pad000[0x1D0];
    Vector3 m_vTargetPosition;

    void SetTargetPosition(Vector3 vPos);
};

void CCreatureTransform::SetTargetPosition(Vector3 vPos) {
    m_vTargetPosition = vPos;
}
