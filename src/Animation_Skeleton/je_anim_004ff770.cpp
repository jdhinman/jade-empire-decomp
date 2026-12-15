// Function: je_anim_004ff770
// Address:  0x004ff770 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:01:43.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff770
/*
 * Notes:
 * Implements `CSkeletonController::GetRootPosition()` (`__thiscall`, returning a 12-byte `Vec3` by value via hidden `sret` pointer, `ret 0x4`, 45 bytes) in `Animation_Skeleton.cpp`.
 * 
 * Role & Struct Layout:
 * Queries the world-space position of the controller's attached skeleton root node (`m_pRootNode` at `CSkeletonController+0x40`). The target `CSkeletonNode` exposes a polymorphic `GetWorldPosition()` virtual method at vtable slot `+0xac` that also returns a 12-byte 3D vector by value through the hidden `sret` buffer.
 * 
 * Algorithm & Edge Cases:
 * Checks whether `m_pRootNode` (`[ecx+0x40]`) is null. When unbound (`m_pRootNode == NULL`), zero-initializes all three `float` components (`x`, `y`, `z`) of the caller-supplied `sret` buffer at `[esp+0x4]` to `0.0f` (`0x00000000`) and returns the `sret` pointer in `eax`. When bound, forwards the caller's `sret` buffer pointer directly to `m_pRootNode->GetWorldPosition()` (vtable `+0xac`), preserving `esi` across the virtual call and returning the `sret` pointer in `eax` without an intermediate stack copy.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` with `/G7` tuning CSEs the zero constant (`0` / `0.0f` bits) into `edx` (`xor edx, edx`), reusing `edx` for both the null check (`cmp [ecx+0x40], edx`) and all three `sret` component stores, while applying return-value optimization (RVO) on the virtual dispatch branch so the callee writes straight into the caller's `sret` destination.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CSkeletonNode {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual Vec3 GetWorldPosition() = 0; // +0xac
};

class CSkeletonController {
public:
    uint8_t m_pad000[0x40];
    CSkeletonNode* m_pRootNode;

    Vec3 GetRootPosition();
};

Vec3 CSkeletonController::GetRootPosition() {
    if (!m_pRootNode) {
        return Vec3(0.0f, 0.0f, 0.0f);
    }
    return m_pRootNode->GetWorldPosition();
}
