// Function: je_render_005e0350
// Address:  0x005e0350 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:21:32.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0350
/*
 * Notes:
 * Role and Subsystem:
 * CAurRenderNode::GetColor is a const __thiscall accessor in the Aurora Direct3D 9 / LTI rendering subsystem (Aurora_Renderer_D3D9.cpp, adjacent to ..\commoninclude\Lti\Dx9_State.h code). It returns a 16-byte Vector4 (RGBA color or 4-component shader/transform vector) stored at offset +0x88 of the render object by value.
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): const CAurRenderNode* containing the 16-byte Vector4 field m_vColor at byte offset +0x88 (covering +0x88..+0x97).
 * - Hidden sret pointer ([esp+0x4]): caller-allocated 16-byte destination buffer passed automatically by the MSVC x86 __thiscall ABI for aggregate return types larger than 8 bytes.
 * 
 * Algorithm and Side Effects:
 * Copies the four 32-bit components (x, y, z, w) from this + 0x88 into the caller's hidden sret destination buffer and returns the sret pointer in EAX. The method is pure and has no side effects on the receiver object.
 * 
 * Edge Cases and Compiler Codegen:
 * Both this and the hidden sret pointer are assumed valid by the ABI without null checks. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), returning a 16-byte POD struct by value from a non-zero member offset emits `add ecx, 0x88`, saves ESI as a scratch register, copies the first three dwords via ESI into EDX (aliased from EAX/sret) and the fourth dword via ECX, restores ESI, leaves the sret pointer in EAX, and cleans the 4-byte hidden argument with `ret 0x4`.
 */

#include "je_common.h"

class CAurRenderNode {
public:
    unsigned char m_pad00[0x88];
    Vector4 m_vColor;

    Vector4 GetColor() const;
};

Vector4 CAurRenderNode::GetColor() const {
    return m_vColor;
}
