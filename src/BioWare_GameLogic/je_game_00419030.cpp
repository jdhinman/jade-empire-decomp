// Function: je_game_00419030
// Address:  0x00419030 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:32:02.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419030
/*
 * Notes:
 * Function: CCameraController::GetTargetFocusPoint(CGameObject* pTarget, int nMode)
 * Subsystem: Gameplay / Camera Target Framing & Focus Point
 * 
 * Role: Computes and returns (via hidden sret Vector) the 3D world-space camera focus point for pTarget, using its head anchor minus a height offset when visible and equipped with a head anchor, or falling back to its positional data plus the height offset.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CCameraController:
 *   - GetHeightOffset(CGameObject*) at 0x00418dc0 (returns float).
 *   - GetHeadAnchorPosition(CGameObject*, int) at 0x00418e80 (returns Vector via hidden sret pointer).
 * - Hidden sret Vector* at [esp+0x2c] (returned in eax).
 * - pTarget (CGameObject*):
 *   - vtable +0x18: virtual int IsVisible().
 *   - vtable +0x74: virtual CPositionalData* GetPositionalData() (Vector m_vPosition at +0x04).
 *   - vtable +0x94: virtual int HasHeadAnchor().
 * - nMode (int): Camera framing mode forwarded to GetHeadAnchorPosition.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local Vector vResult(0.0f, 0.0f, 0.0f).
 * 2. If pTarget->HasHeadAnchor() && pTarget->IsVisible(): fetches vResult = GetHeadAnchorPosition(pTarget, nMode) and subtracts GetHeightOffset(pTarget) from vResult.z.
 * 3. Else if pTarget->GetPositionPtr() (&GetPositionalData()->m_vPosition) is non-NULL: copies *pTarget->GetPositionPtr() into vResult and adds GetHeightOffset(pTarget) to vResult.z.
 * 4. Copies vResult into the hidden sret buffer and returns it in eax.
 * 
 * Compiler Notes:
 * MSVC 7.1 reserves 0x18 bytes for vResult ([esp+0x10..0x18]) plus the temporary sret Vector for GetHeadAnchorPosition ([esp+0x1c..0x24]), keeps vResult.x and vResult.y in ebp and ebx while updating vResult.z in place via fsubr/fadd, and tests &GetPositionalData()->m_vPosition via add eax, 4; je.
 */

struct Vector {
    float x;
    float y;
    float z;
    Vector(float fx = 0.0f, float fy = 0.0f, float fz = 0.0f) : x(fx), y(fy), z(fz) {}
};

struct CPositionalData {
    unsigned char m_pad00[0x4];
    Vector m_vPosition;
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual int IsVisible();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CPositionalData* GetPositionalData();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual int HasHeadAnchor();

    const Vector* GetPositionPtr() {
        return &GetPositionalData()->m_vPosition;
    }
};

class CCameraController {
public:
    float GetHeightOffset(CGameObject* pTarget);
    Vector GetHeadAnchorPosition(CGameObject* pTarget, int nMode);
    Vector GetTargetFocusPoint(CGameObject* pTarget, int nMode);
};

Vector CCameraController::GetTargetFocusPoint(CGameObject* pTarget, int nMode) {
    Vector vResult(0.0f, 0.0f, 0.0f);

    if (pTarget->HasHeadAnchor() && pTarget->IsVisible()) {
        vResult = GetHeadAnchorPosition(pTarget, nMode);
        vResult.z -= GetHeightOffset(pTarget);
    } else if (pTarget->GetPositionPtr()) {
        vResult = *pTarget->GetPositionPtr();
        vResult.z += GetHeightOffset(pTarget);
    }

    return vResult;
}
