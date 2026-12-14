// Function: je_crt_004ff7a0
// Address:  0x004ff7a0 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:04:39.656Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ff7a0
/*
 * Notes:
 * CGameEntity::GetFacingDirection (VA 0x004ff7a0, Engine_Runtime_CRT.cpp) is a __thiscall (1 hidden sret arg, ret 0x4) entity orientation query that returns the entity's facing vector (+Y basis column of its scene node's orientation quaternion), defaulting to (1, 0, 0) when no scene node is attached.
 * 
 * Struct Layout:
 * - CGameEntity+0x40: ISceneNode* m_pSceneNode.
 * - ISceneNode vtable +0xb0 (slot 44): virtual CQuaternion GetOrientation() (returns 16-byte CQuaternion by value via hidden sret pointer on stack).
 * 
 * Return Value:
 * - Returns CVector by value via hidden sret pointer (esp+0x4, returned in eax):
 *   - If m_pSceneNode == NULL: returns CVector(1.0f, 0.0f, 0.0f).
 *   - Otherwise: retrieves q = m_pSceneNode->GetOrientation() into a 16-byte stack temporary (sub esp, 0x10) and returns q.GetYAxis() = (2*(x*y - w*z), 1 - 2*(x*x + z*z), 2*(x*w + y*z)).
 * 
 * Codegen Notes:
 * Matches 44/44 instructions (sub esp, 0x10, stack_delta=0) on the first pass under MSVC 7.1 (/O2 /Ob2), including xor edx, edx reused for both the null check and zeroing the y/z components of the fallback vector.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    inline CVector GetYAxis() const {
        return CVector(
            2.0f * (x * y - w * z),
            1.0f - 2.0f * (x * x + z * z),
            2.0f * (x * w + y * z)
        );
    }
};

struct ISceneNode {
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
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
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
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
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
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual CQuaternion GetOrientation() = 0;
};

class CGameEntity {
public:
    unsigned char m_pad00[0x40];
    ISceneNode* m_pSceneNode;

    CVector GetFacingDirection() const;
};

CVector CGameEntity::GetFacingDirection() const {
    if (m_pSceneNode == 0) {
        return CVector(1.0f, 0.0f, 0.0f);
    }
    return m_pSceneNode->GetOrientation().GetYAxis();
}
