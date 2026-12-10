// Function: je_render_005e1ea0
// Address:  0x005e1ea0 (318 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:37:46.890Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1ea0
/*
 * Notes:
 * ResolveSphereCollision (0x005e1ea0, 318 bytes) tests whether two collision entities' bounding spheres overlap and, when intersecting, computes and stores each entity's separation/push response vector.
 * 
 * Parameters (cdecl):
 * - pEntityA (CCollisionEntity*): first entity (virtual GetPosition at vtable +0xC0, SVector3 m_vCollisionResponse at +0x60, ComputePushVector at 0x005e16a0).
 * - fRadiusA (float): bounding sphere radius of pEntityA.
 * - pEntityB (CCollisionEntity*): second entity.
 * - fRadiusB (float): bounding sphere radius of pEntityB.
 * 
 * Algorithm and side effects:
 * 1. Computes fCombinedRadius = fRadiusA + fRadiusB and vDiff = pEntityB->GetPosition() - pEntityA->GetPosition() (evaluating pEntityA->GetPosition() first as RHS of SVector3::operator-).
 * 2. Compares vDiff.LengthSq() against fCombinedRadius * fCombinedRadius via fcompp / test ah, 0x1. If vDiff.LengthSq() > fCombinedRadius^2, returns 0 with no side effects.
 * 3. On overlap (<=), sets bCollided = 1, invokes pEntityA->ComputePushVector(pEntityA->GetPosition(), pEntityB->GetPosition(), fRadiusA) (0x005e16a0) and copies the 12-byte result into pEntityA->m_vCollisionResponse (+0x60), then repeats symmetrically for pEntityB with fRadiusB into pEntityB->m_vCollisionResponse (+0x60).
 * 4. Returns 1 on collision or 0 otherwise.
 * 
 * Codegen notes: MSVC 7.1 allocates a 0x28-byte frame holding fCombinedRadius (+0x0C), vDiff (+0x10), subtraction temporary (+0x1C), and GetPosition temporary (+0x28), reusing the same stack temporaries for the two ComputePushVector calls.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3 operator-(const SVector3& rhs) const {
        SVector3 res;
        res.x = x - rhs.x;
        res.y = y - rhs.y;
        res.z = z - rhs.z;
        return res;
    }

    float LengthSq() const {
        return x * x + (y * y + z * z);
    }
};

class CCollisionEntity {
public:
    uint8_t m_pad04[0x5C];
    SVector3 m_vCollisionResponse;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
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
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual SVector3 GetPosition();

    SVector3 ComputePushVector(const SVector3& vSelfPos, const SVector3& vOtherPos, float fRadius);
};

int32_t __cdecl ResolveSphereCollision(CCollisionEntity* pEntityA, float fRadiusA, CCollisionEntity* pEntityB, float fRadiusB) {
    float fCombinedRadius = fRadiusA + fRadiusB;
    SVector3 vDiff;
    vDiff = pEntityB->GetPosition() - pEntityA->GetPosition();

    int32_t bCollided;
    if (vDiff.LengthSq() <= fCombinedRadius * fCombinedRadius) {
        bCollided = 1;
        pEntityA->m_vCollisionResponse = pEntityA->ComputePushVector(pEntityA->GetPosition(), pEntityB->GetPosition(), fRadiusA);
        pEntityB->m_vCollisionResponse = pEntityB->ComputePushVector(pEntityB->GetPosition(), pEntityA->GetPosition(), fRadiusB);
    } else {
        bCollided = 0;
    }
    return bCollided;
}
