// Function: je_game_004634b0
// Address:  0x004634b0 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:40:50.837Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004634b0
/*
 * Notes:
 * Time-scaled 3D delta helper on the AI/creature update path (single caller at 0x00464aa0, callee 0x00463290). Calling convention is __thiscall with three stack arguments and ret 0xc: argument 1 is the destination Vector3, argument 2 is the previous sample, argument 3 is the current sample. Object layout inferred from the code: vptr at +0x0, the second virtual slot (vtable +0x4) returns an owner object, the owner's +0x524 field points to a time source whose float lives at +0x30. When the owner lookup returns null the scale falls back to the literal 25.0f, which is why the target contains both a mov-immediate store of 0x41c80000 and a constant-pool fld of the same value. The scale is then divided by the float returned from the thiscall helper at 0x00463290, an animation/frame-rate resolver with its own defaults, and that quotient multiplies the three components of the previous sample. The scale is deliberately re-read through a second pair of virtual calls instead of being reused, so a correct reconstruction must call the accessor twice; caching it in one variable removes two virtual calls and breaks the match. The current sample is multiplied by the fresh scale, and the three differences current*scale - previous*quotient are written component-wise. Codegen notes for future edits: keep the two vectors as named locals and do the subtraction after both products; fusing multiply and subtract in one expression makes c2 hoist the destination pointer, store each component immediately and collapse the FMUL/FSTP stack discipline, which drops the match to 70%.
 */

#include "je_common.h"

struct CTimeSource {
    uint8_t m_pad00[0x30];
    float m_fValue;
};

struct COwner {
    virtual void Slot0(void);
    virtual COwner* GetOwner(void);

    uint8_t m_pad00[0x520];
    CTimeSource* m_pTime;

    float GetFrequency(void);
    void ScaleDelta(Vector3* pOut, Vector3* pA, Vector3* pB);
};

static float GetTimeScale(COwner* pObj)
{
    if (pObj->GetOwner() != 0) {
        return pObj->GetOwner()->m_pTime->m_fValue;
    }
    return 25.0f;
}

void COwner::ScaleDelta(Vector3* pOut, Vector3* pA, Vector3* pB)
{
    float fScale = GetTimeScale(this);
    float fInv = fScale / GetFrequency();

    Vector3 vDelta;
    vDelta.x = pA->x * fInv;
    vDelta.y = pA->y * fInv;
    vDelta.z = pA->z * fInv;

    float fScale2 = GetTimeScale(this);

    Vector3 vScaled;
    vScaled.x = pB->x * fScale2;
    vScaled.y = pB->y * fScale2;
    vScaled.z = pB->z * fScale2;

    pOut->x = vScaled.x - vDelta.x;
    pOut->y = vScaled.y - vDelta.y;
    pOut->z = vScaled.z - vDelta.z;
}
