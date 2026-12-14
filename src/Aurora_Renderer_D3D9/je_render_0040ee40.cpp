// Function: je_render_0040ee40
// Address:  0x0040ee40 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:37:36.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0040ee40
/*
 * Notes:
 * Role & Subsystem:
 * CRenderVolume::IntersectSegment is a spatial collision-query wrapper method in the Aurora renderer/area-volume subsystem. It guards line-segment intersection queries against an embedded polygon volume with a polymorphic collision-enabled check before delegating the geometric test.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CRenderVolume* with a vtable pointer at offset 0x00 and an embedded CCollisionPolygon member (m_collisionPolygon) at offset 0x198.
 * - Vtable slot 37 (byte offset 0x94): virtual int IsCollisionEnabled(), queried with no stack arguments to determine whether the volume currently participates in segment intersection tests.
 * - Stack arguments (16 bytes total, callee-cleaned via ret 0x10): pStart (const Vector3*), pEnd (const Vector3*), pOutHitPoint (Vector3*), and pOutNormal (Vector3*), forwarded verbatim to the embedded polygon intersection helper.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes the virtual predicate this->IsCollisionEnabled() through vtable offset 0x94.
 * 2. If the predicate returns 0 (false), exits immediately and returns 0 without touching the output pointers or inspecting the polygon vertex array.
 * 3. Otherwise, computes the address of the embedded polygon subobject (&this->m_collisionPolygon at this + 0x198) and calls CCollisionPolygon::TestSegmentIntersection(pStart, pEnd, pOutHitPoint, pOutNormal), returning its integer result directly.
 * Side effects are limited to whatever hit-point or normal outputs the delegated polygon test writes when an intersection occurs.
 * 
 * Edge Cases & Invariants:
 * Inactive or disabled volumes short-circuit in O(1) time before reading polygon geometry. All four pointer arguments are forwarded without null checks in this wrapper; any null-pointer handling is performed by CCollisionPolygon::TestSegmentIntersection.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), __thiscall saves this in ESI, dispatches the vtable call via [eax+0x94], and reuses EAX == 0 directly for the early return (pop esi; ret 0x10) without emitting a redundant xor eax, eax. On the active branch, arguments are loaded from [esp+0x14], [esp+0x10], [esp+0xc], and [esp+0xc] (post-push) and pushed in reverse order before lea ecx, [esi+0x198] and a direct call.
 */

#include "je_common.h"

class CCollisionPolygon {
public:
    int TestSegmentIntersection(const Vector3* pStart, const Vector3* pEnd, Vector3* pOutHitPoint, Vector3* pOutNormal);
};

class CRenderVolume {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual int IsCollisionEnabled();

    uint8_t m_pad04[0x194];
    CCollisionPolygon m_collisionPolygon;

    int IntersectSegment(const Vector3* pStart, const Vector3* pEnd, Vector3* pOutHitPoint, Vector3* pOutNormal);
};

int CRenderVolume::IntersectSegment(const Vector3* pStart, const Vector3* pEnd, Vector3* pOutHitPoint, Vector3* pOutNormal) {
    if (!IsCollisionEnabled()) {
        return 0;
    }
    return m_collisionPolygon.TestSegmentIntersection(pStart, pEnd, pOutHitPoint, pOutNormal);
}
