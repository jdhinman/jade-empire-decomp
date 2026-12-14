// Function: je_res_004743f0
// Address:  0x004743f0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:00:20.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_004743f0
/*
 * Notes:
 * Role & Subsystem:
 * TransformAndPackColor (Resource_Scripting.cpp) is a resource/scripting utility function that transforms a 3-component floating-point vector/color in place through a polymorphic interface and forwards the resulting components along with a constant 1.0f alpha/w component to a 4-float helper.
 * 
 * Parameters & Struct Layout:
 * Uses __cdecl (caller cleans stack, plain ret) with two parameters on the stack:
 * - [esp+0x4..0xC] (Vector3 vColor): 12-byte 3-float vector passed by value (x at +0x4, y at +0x8, z at +0xC).
 * - [esp+0x10] (IColorTransform* pTransform): polymorphic object pointer whose vtable slot 4 (+0x10) implements TransformColor(Vector3*).
 * 
 * Algorithm & Side Effects:
 * Invokes pTransform->TransformColor(&vColor) using the address of the by-value parameter copy on the stack, allowing the virtual method to modify vColor in place without affecting the caller's original copy. Then passes (vColor.x, vColor.y, vColor.z, 1.0f) to PackColorRGBA (0x00467800, __cdecl) and returns its result directly in EAX.
 * 
 * Edge Cases & Invariants:
 * Assumes pTransform is non-null; no null check is emitted.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, the compiler avoids x87 FPU loads entirely, transferring the three floats via integer registers (EAX/ECX/EDX) and pushing IEEE-754 1.0f as immediate `push 0x3f800000`, cleaning the 16-byte cdecl argument area via `add esp, 0x10` in 43 bytes.
 */

#include "je_common.h"

class IColorTransform {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void TransformColor(Vector3* pColor) = 0;
};

extern "C" uint32_t __cdecl PackColorRGBA(float fR, float fG, float fB, float fA);

extern "C" uint32_t __cdecl TransformAndPackColor(Vector3 vColor, IColorTransform* pTransform) {
    pTransform->TransformColor(&vColor);
    return PackColorRGBA(vColor.x, vColor.y, vColor.z, 1.0f);
}
