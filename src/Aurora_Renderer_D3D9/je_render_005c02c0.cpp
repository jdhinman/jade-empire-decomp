// Function: je_render_005c02c0
// Address:  0x005c02c0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:59:16.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c02c0
/*
 * Notes:
 * Subsystem & Role: 3x3 basis/matrix constructor CAuroraMatrix3::CAuroraMatrix3 in Aurora_Renderer_D3D9.cpp (VA 0x005c02c0, 71 bytes, __thiscall with ret 0x24). Initializes a 36-byte 3x3 matrix or three-vector frame from three Vector3 arguments passed by value, called from renderer geometry/transform code at 0x005f0540.
 * 
 * Parameters & Layout: Takes three 12-byte POD Vector3 values on the stack: vRow0 at [esp+0x4..0xC], vRow1 at [esp+0x10..0x18], and vRow2 at [esp+0x1C..0x24] (0x24 bytes total, callee-cleaned via ret 0x24). The object consists of three contiguous Vector3 members: m_vRow0 (+0x00), m_vRow1 (+0x0C), and m_vRow2 (+0x18).
 * 
 * Algorithm & Invariants: Performs direct bitwise 32-bit copies of all nine floats into the three Vector3 member slots without normalization, validation, or floating-point operations, preserving raw IEEE-754 bit patterns (including -0.0f or NaN) and returning this in eax.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) lowers each POD 12-byte Vector3 member initialization into three 32-bit mov pairs through edx, advancing the destination pointer ecx with lea ecx, [eax+0xc] for m_vRow1 and lea ecx, [eax+0x18] for m_vRow2 while preserving this in eax as the constructor return value.
 */

#include "je_common.h"

class CAuroraMatrix3 {
public:
    Vector3 m_vRow0;
    Vector3 m_vRow1;
    Vector3 m_vRow2;

    CAuroraMatrix3(Vector3 vRow0, Vector3 vRow1, Vector3 vRow2);
};

CAuroraMatrix3::CAuroraMatrix3(Vector3 vRow0, Vector3 vRow1, Vector3 vRow2)
    : m_vRow0(vRow0)
    , m_vRow1(vRow1)
    , m_vRow2(vRow2) {
}
