// Function: je_render_005fa100
// Address:  0x005fa100 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:07:14.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fa100
/*
 * Notes:
 * CAurPart::ApplyLocalTransform (Aurora_Renderer_D3D9.cpp, 57 bytes, __thiscall) applies a renderable part's local translation, quaternion orientation, and uniform scale to the currently active D3D9 renderer matrix stack.
 * 
 * Struct Layout (CAurPart / scene node in ECX):
 * - +0x00: vtable pointer; virtual slot +0x74 (index 29, IsTransformLocked) returns non-zero when the position/orientation transform should be bypassed.
 * - +0x04: m_nPartFlags (int).
 * - +0x08: m_vPosition (Vector3, 12 bytes).
 * - +0x14: m_qOrientation (Quaternion, 16 bytes).
 * - +0x24: m_fScale (float, uniform scale; IEEE-754 1.0f = 0x3f800000).
 * 
 * Algorithm & Side Effects:
 * 1. Calls vtable+0x74 on `this`. When 0, calls Aurora_MultiplyTransformMatrix(&m_vPosition, &m_qOrientation) (VA 0x005c7df0), which builds a 4x4 transform matrix from the vector/quaternion pair and multiplies it onto the active D3D9 matrix stack selected by the matrix mode global.
 * 2. Bit-compares `m_fScale` against `0x3f800000` (1.0f). If unequal, calls Aurora_ScaleMatrix(m_fScale, m_fScale, m_fScale) (VA 0x005c79b0) to apply uniform scaling.
 * 
 * Codegen Details:
 * - Integer bit comparison avoids x87 FPU compare overhead (1.0f has a unique IEEE-754 bit pattern) and emits `cmp dword ptr [esi+0x24], 0x3f800000`.
 * - Passing `m_fScale` three times by value to the __cdecl scale helper causes MSVC 7.1 /O2 to load `[esi+0x24]` into `eax` and push via `eax/ecx/edx` with caller cleanup (`add esp, 0xc`), matching all 24 instructions with stack_delta 0.
 */

#include "je_common.h"

extern "C" void __cdecl Aurora_MultiplyTransformMatrix(const Vector3* pPosition, const Quaternion* pOrientation);
extern "C" void __cdecl Aurora_ScaleMatrix(float fScaleX, float fScaleY, float fScaleZ);

class CAurPart {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual int IsTransformLocked();

    void ApplyLocalTransform();

    int m_nPartFlags;
    Vector3 m_vPosition;
    Quaternion m_qOrientation;
    float m_fScale;
};

void CAurPart::ApplyLocalTransform() {
    if (!IsTransformLocked()) {
        Aurora_MultiplyTransformMatrix(&m_vPosition, &m_qOrientation);
    }
    if (*reinterpret_cast<unsigned int*>(&m_fScale) != 0x3f800000u) {
        Aurora_ScaleMatrix(m_fScale, m_fScale, m_fScale);
    }
}
