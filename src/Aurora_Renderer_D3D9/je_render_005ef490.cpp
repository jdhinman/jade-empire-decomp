// Function: je_render_005ef490
// Address:  0x005ef490 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:05:42.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef490
/*
 * Notes:
 * CAurRendererState::SetShaderParam3 is a four-component floating-point parameter setter on the Direct3D 9 Aurora renderer state block (thiscall, 16 bytes of stack arguments cleaned via ret 0x10). It sits in a contiguous family of identical 4-component setters covering offsets +0x320, +0x330, +0x340, +0x350, and +0x360, followed by 2-component (+0x37C) and 1-component (+0x384) setters for shader/material/post-process constants.
 * 
 * Parameters:
 * - this (ECX): Pointer to the CAurRendererState instance.
 * - fX ([esp+0x4]): First component stored at this+0x350.
 * - fY ([esp+0x8]): Second component stored at this+0x354.
 * - fZ ([esp+0xC]): Third component stored at this+0x358.
 * - fW ([esp+0x10]): Fourth component stored at this+0x35C.
 * 
 * Key struct layout:
 * - +0x0350..+0x035F: Vector4 m_vShaderParam3 (x, y, z, w components at +0x350, +0x354, +0x358, +0x35C).
 * 
 * Algorithm & side effects:
 * Copies the four scalar IEEE-754 float arguments directly into m_vShaderParam3 with no validation, clamping, or dirty-flag updates.
 * 
 * Compiler codegen notes:
 * Passing four individual float parameters rather than a by-value Vector4 struct is essential for exact codegen under MSVC 7.1 (/O2 /Oy): by-value struct assignment emits `add ecx, 0x350` followed by base-relative stores, whereas individual scalar assignments emit direct `[ecx+0x350..0x35c]` stores with pipelined EAX/EDX integer register transfers (9 instructions, 43 bytes).
 */

#include "je_common.h"

class CAurRendererState {
public:
    uint8_t m_pad00[0x350];
    Vector4 m_vShaderParam3; // +0x350

    void SetShaderParam3(float fX, float fY, float fZ, float fW);
};

void CAurRendererState::SetShaderParam3(float fX, float fY, float fZ, float fW) {
    this->m_vShaderParam3.x = fX;
    this->m_vShaderParam3.y = fY;
    this->m_vShaderParam3.z = fZ;
    this->m_vShaderParam3.w = fW;
}
