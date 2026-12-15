// Function: je_crt_00500f10
// Address:  0x00500f10 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:28:21.646Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500f10
/*
 * Notes:
 * CAuroraSpatialNode::SetWorldPosition (0x00500f10) forwards a 3D vector to an attached polymorphic visual/spatial sub-object at offset +0x90 by copying the input Vector3 onto the stack and invoking virtual method slot 120 (+0x1E0).
 * 
 * Subsystem & Layout:
 * Part of the Aurora engine runtime spatial/game-object layer (called from 0x004cf500, 0x004d07b0, and 0x004d61e0).
 * - +0x90 m_pVisualObject (CAuroraVisualObject*): nullable pointer to an attached polymorphic visual/scene object implementing SetPositionVector at vtable offset +0x1E0 (slot 120).
 * 
 * Parameters & Return:
 * - this (ECX): CAuroraSpatialNode* owner instance
 * - vPosition ([esp+0x4], __thiscall, ret 0x4): const Vector3& (12-byte x/y/z coordinate vector)
 * - Returns void.
 * 
 * Algorithm & Side Effects:
 * Guards against NULL m_pVisualObject; when non-NULL, copies the three 32-bit components of vPosition into a 12-byte stack temporary vTemp and dispatches m_pVisualObject->SetPositionVector(1, &vTemp), passing flag 1 (immediate/update) and a pointer to the local copy so the callee cannot alias or mutate the caller's vector.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) reserves 0xC bytes on the stack upfront (sub esp, 0xc), checks [ecx+0x90] for NULL, and interleaves the three 32-bit dword copies of vTemp with pushing &vTemp (writing vTemp.y to [esp+0x8] after the first push adjusts ESP by -4), then pushes 1 and calls [edx+0x1e0].
 */

#include "je_common.h"

class CAuroraVisualObject {
public:
    virtual void VSlot000() = 0; virtual void VSlot001() = 0; virtual void VSlot002() = 0; virtual void VSlot003() = 0;
    virtual void VSlot004() = 0; virtual void VSlot005() = 0; virtual void VSlot006() = 0; virtual void VSlot007() = 0;
    virtual void VSlot008() = 0; virtual void VSlot009() = 0; virtual void VSlot010() = 0; virtual void VSlot011() = 0;
    virtual void VSlot012() = 0; virtual void VSlot013() = 0; virtual void VSlot014() = 0; virtual void VSlot015() = 0;
    virtual void VSlot016() = 0; virtual void VSlot017() = 0; virtual void VSlot018() = 0; virtual void VSlot019() = 0;
    virtual void VSlot020() = 0; virtual void VSlot021() = 0; virtual void VSlot022() = 0; virtual void VSlot023() = 0;
    virtual void VSlot024() = 0; virtual void VSlot025() = 0; virtual void VSlot026() = 0; virtual void VSlot027() = 0;
    virtual void VSlot028() = 0; virtual void VSlot029() = 0; virtual void VSlot030() = 0; virtual void VSlot031() = 0;
    virtual void VSlot032() = 0; virtual void VSlot033() = 0; virtual void VSlot034() = 0; virtual void VSlot035() = 0;
    virtual void VSlot036() = 0; virtual void VSlot037() = 0; virtual void VSlot038() = 0; virtual void VSlot039() = 0;
    virtual void VSlot040() = 0; virtual void VSlot041() = 0; virtual void VSlot042() = 0; virtual void VSlot043() = 0;
    virtual void VSlot044() = 0; virtual void VSlot045() = 0; virtual void VSlot046() = 0; virtual void VSlot047() = 0;
    virtual void VSlot048() = 0; virtual void VSlot049() = 0; virtual void VSlot050() = 0; virtual void VSlot051() = 0;
    virtual void VSlot052() = 0; virtual void VSlot053() = 0; virtual void VSlot054() = 0; virtual void VSlot055() = 0;
    virtual void VSlot056() = 0; virtual void VSlot057() = 0; virtual void VSlot058() = 0; virtual void VSlot059() = 0;
    virtual void VSlot060() = 0; virtual void VSlot061() = 0; virtual void VSlot062() = 0; virtual void VSlot063() = 0;
    virtual void VSlot064() = 0; virtual void VSlot065() = 0; virtual void VSlot066() = 0; virtual void VSlot067() = 0;
    virtual void VSlot068() = 0; virtual void VSlot069() = 0; virtual void VSlot070() = 0; virtual void VSlot071() = 0;
    virtual void VSlot072() = 0; virtual void VSlot073() = 0; virtual void VSlot074() = 0; virtual void VSlot075() = 0;
    virtual void VSlot076() = 0; virtual void VSlot077() = 0; virtual void VSlot078() = 0; virtual void VSlot079() = 0;
    virtual void VSlot080() = 0; virtual void VSlot081() = 0; virtual void VSlot082() = 0; virtual void VSlot083() = 0;
    virtual void VSlot084() = 0; virtual void VSlot085() = 0; virtual void VSlot086() = 0; virtual void VSlot087() = 0;
    virtual void VSlot088() = 0; virtual void VSlot089() = 0; virtual void VSlot090() = 0; virtual void VSlot091() = 0;
    virtual void VSlot092() = 0; virtual void VSlot093() = 0; virtual void VSlot094() = 0; virtual void VSlot095() = 0;
    virtual void VSlot096() = 0; virtual void VSlot097() = 0; virtual void VSlot098() = 0; virtual void VSlot099() = 0;
    virtual void VSlot100() = 0; virtual void VSlot101() = 0; virtual void VSlot102() = 0; virtual void VSlot103() = 0;
    virtual void VSlot104() = 0; virtual void VSlot105() = 0; virtual void VSlot106() = 0; virtual void VSlot107() = 0;
    virtual void VSlot108() = 0; virtual void VSlot109() = 0; virtual void VSlot110() = 0; virtual void VSlot111() = 0;
    virtual void VSlot112() = 0; virtual void VSlot113() = 0; virtual void VSlot114() = 0; virtual void VSlot115() = 0;
    virtual void VSlot116() = 0; virtual void VSlot117() = 0; virtual void VSlot118() = 0; virtual void VSlot119() = 0;
    virtual void SetPositionVector(int32_t bImmediate, const Vector3* pPosition) = 0;
};

class CAuroraSpatialNode {
public:
    uint8_t m_pad00[0x90];
    CAuroraVisualObject* m_pVisualObject;

    void SetWorldPosition(const Vector3& vPosition);
};

void CAuroraSpatialNode::SetWorldPosition(const Vector3& vPosition) {
    if (m_pVisualObject != 0) {
        Vector3 vTemp = vPosition;
        m_pVisualObject->SetPositionVector(1, &vTemp);
    }
}
