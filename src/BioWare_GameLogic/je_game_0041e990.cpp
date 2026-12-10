// Function: je_game_0041e990
// Address:  0x0041e990 (333 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:02:16.171Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e990
/*
 * Notes:
 * CCameraSpringController::StepSpringPosition (0x0041e990, 333 B, BioWare_GameLogic.cpp) advances a 3D damped harmonic spring camera/follow controller by one semi-implicit Euler integration step and returns the updated world-space position by value.
 * 
 * Parameters and key class layout:
 * - Hidden return-value pointer (__$ReturnUdt) for the 12-byte SVector3 result (callee cleans 0x1C bytes via ret 0x1C).
 * - fDeltaTime (float): frame step duration in seconds, clamped to a maximum of 0.05f (20 Hz stability cap, 0x3d4ccccd) into local float fDt.
 * - vTargetPos (SVector3, passed by value): desired equilibrium target position.
 * - fStiffness (float): spring stiffness constant k.
 * - fDamping (float): velocity damping coefficient c.
 * - CCameraSpringController: CSpringAnchor* m_pAnchor at +0x10 (virtual SVector3 GetPosition() const at vtable +0xAC, slot 43) and SVector3 m_vVelocity at +0x2C.
 * 
 * Algorithm & side effects:
 * 1. Queries the current anchor position vPos = m_pAnchor->GetPosition() and clamps fDeltaTime to 0.05f into local fDt.
 * 2. Re-queries the anchor position to compute displacement vDisplacement = m_pAnchor->GetPosition() - vTargetPos.
 * 3. Computes damping force vDampForce = fDamping * m_vVelocity, restoring spring force vSpringForce = -fStiffness * vDisplacement, and net acceleration vAccel = vSpringForce - vDampForce.
 * 4. Integrates velocity in place via m_vVelocity += vAccel * fDt, then integrates position vPos += fDt * m_vVelocity and returns vPos.
 * 
 * Compiler codegen details:
 * - Storing the ternary clamp into a distinct local float fDt (rather than overwriting parameter fDeltaTime directly) causes MSVC 7.1 /O2 to emit the jp branch, coalesced self-copy mov eax,[esp+0x30]/mov [esp+0x30],eax, and exact edx/eax register phase on the second GetPosition() virtual call while keeping all 70 x87 floating-point instructions identical.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    SVector3 operator-(const SVector3& rhs) const
    {
        return SVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    SVector3 operator+(const SVector3& rhs) const
    {
        return SVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    SVector3 operator*(float s) const
    {
        return SVector3(x * s, y * s, z * s);
    }

    SVector3& operator+=(const SVector3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

static inline SVector3 operator*(float s, const SVector3& v)
{
    return SVector3(s * v.x, s * v.y, s * v.z);
}

class CSpringAnchor {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual SVector3 GetPosition() const; // +0xAC (slot 43)
};

class CCameraSpringController {
public:
    uint32_t m_pad00[4];
    CSpringAnchor* m_pAnchor; // +0x10
    uint32_t m_pad14[6];
    SVector3 m_vVelocity;     // +0x2C

    SVector3 StepSpringPosition(float fDeltaTime, SVector3 vTargetPos, float fStiffness, float fDamping);
};

SVector3 CCameraSpringController::StepSpringPosition(float fDeltaTime, SVector3 vTargetPos, float fStiffness, float fDamping)
{
    SVector3 vPos = m_pAnchor->GetPosition();
    float fDt = (fDeltaTime < 0.05f) ? fDeltaTime : 0.05f;

    SVector3 vDisplacement = m_pAnchor->GetPosition() - vTargetPos;
    SVector3 vDampForce = fDamping * m_vVelocity;
    SVector3 vSpringForce = -fStiffness * vDisplacement;
    SVector3 vAccel = vSpringForce - vDampForce;

    m_vVelocity += vAccel * fDt;
    vPos += fDt * m_vVelocity;
    return vPos;
}
