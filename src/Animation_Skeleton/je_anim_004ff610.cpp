// Function: je_anim_004ff610
// Address:  0x004ff610 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:16:13.394Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff610
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraSkeletonController::SetNodeOrientation (VA 0x004ff610, 96 bytes, Animation_Skeleton.cpp) forwards a 4-component orientation/quaternion value to the attached scene node's virtual setter at vtable offset `+0x9c` (slot 39), also passing a 3-component vector constructed from the first three components `(x, y, z)`.
 * 
 * Parameters & Struct Layout (__thiscall, 16-byte struct arg, ret 0x10):
 * - this (ECX): CAuroraSkeletonController instance
 *   - +0x40 (CAuroraSceneNode* m_pSceneNode): target scene node interface pointer.
 * - qRot ([esp+4..+0x13]): 16-byte `Quaternion` (four floats: `x, y, z, w`) passed by value on the caller's stack.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether `m_pSceneNode` (+0x40) is NULL; if so, returns 0 immediately without modifying state.
 * 2. Otherwise constructs a temporary `CVector(qRot.x, qRot.y, qRot.z)` and invokes `m_pSceneNode->SetOrientationAndAxis(qRot, CVector(qRot.x, qRot.y, qRot.z))` via vtable slot 39 (`call DWORD PTR [edx+0x9c]`), where `qRot` is passed by `const Quaternion&` (address of the stack parameter at `[E0+4]`) and `CVector` is passed by value (12 bytes on the stack).
 * 3. Returns 1 on success.
 * 
 * Edge Cases & Invariants:
 * Safely handles an unbound controller (`m_pSceneNode == NULL`) by returning 0. The callee is `__thiscall` and cleans its own 16 bytes of stack arguments (`const Quaternion&` + 12-byte `CVector`).
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2`: allocates a 12-byte local frame (`sub esp, 0xc`) for the temporary `CVector(qRot.x, qRot.y, qRot.z)`, then allocates another 12 bytes (`sub esp, 0xc`) for the by-value argument copy, interleaving loads/stores through ESI/EAX/EDX before pushing `lea eax, [esp+0x20]` (`&qRot`) and dispatching `call DWORD PTR [edx+0x9c]`.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

class CAuroraSceneNode {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void SetOrientationAndAxis(const Quaternion& qRot, CVector vAxis) = 0;
};

class CAuroraSkeletonController {
public:
    unsigned char m_pad00[0x40];
    CAuroraSceneNode* m_pSceneNode;

    int SetNodeOrientation(Quaternion qRot);
};

int CAuroraSkeletonController::SetNodeOrientation(Quaternion qRot) {
    if (m_pSceneNode == 0) {
        return 0;
    }
    m_pSceneNode->SetOrientationAndAxis(qRot, CVector(qRot.x, qRot.y, qRot.z));
    return 1;
}
