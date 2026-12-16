// Function: je_crt_00413880
// Address:  0x00413880 (1326 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:04:52.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00413880
/*
 * Notes:
 * Subsystem & Purpose: BioWare Odyssey/Aurora combat camera system (CCameraCombat::SetCameraOrientation, VA 0x00413880, 1,326 bytes). Smoothly interpolates the combat camera's look-at target using a 3-tier exponential damping factor (0.05 during zoom-smoothing, 0.15 during normal combat, 0.25 during immunity/special states), manages a 60-frame smoothing countdown when zoom returns to 1.0, repositions the camera look-hook transform via CCombatMoveCamera::GetCameraHookPosition, and slerps the camera object's orientation toward the composed pitch/yaw offset and look-at quaternion. Calling Convention & Registers: MSVC __thiscall (this in ECX -> saved in ESI; 8 stack dwords = 0x20 bytes, ret 0x20: Vector vCameraPos at +0x80, Vector vDesiredLookAt at +0x8c, float fDeltaTime at +0x98, CPlayerCreature* pTarget at +0x9c -> saved in EBX; void return). Local stack frame is 0x6c bytes; EBP holds zero across the entire routine (xor ebp, ebp). Struct Layouts & Callees: CCameraCombat fields: m_pCameraObject (+0x10; virtual SetOrientation at +0xa0, GetOrientation at +0xb0, GetTransform at +0x180 returning CAurTransform* whose virtual SetPosition(Vector) is at +0x40), m_fYaw (+0x20), m_fPitch (+0x24), m_pDefaultTarget (+0x40), m_vSavedLookAt (+0x6c), m_pMoveCamera (+0xc4; CCombatMoveCamera::GetCameraHookPosition(CPlayerCreature*, int) at 0x00412f00 returning Vector via sret with ret 0xc), m_fZoomFactor (+0xe0), m_vCurrentLookAt (+0xe8), m_bSmoothing (+0x100), and m_nSmoothFrames (+0x104). CPlayerCreature holds Vector m_vOrientation (+0x50), HasImmunity(int) (0x004b81f0, checked for types 0x1b and 7), and IsInSpecialState() (0x004b8fd0). Math callees: VectorLength (0x005c0960), Vector::Normalize (0x005c0a70), _CIpow (0x006b3710), QuaternionLookAt (0x005dfbe0), QuaternionFromEuler (0x005c4cc0), QuaternionSlerp (0x005c1180), and QuaternionNormalize (0x005c10d0). Edge Cases & Invariants: Contains an original BioWare null-dereference bug in the pTarget == 0 else-branch: after calling GetCameraHookPosition(m_pDefaultTarget, 0), the code reads vForward = pTarget->m_vOrientation, which MSVC folds to a constant read from address 0x50 (mov ecx, 0x50). MSVC .NET 2003 Codegen Rationale: Compiled under /O2 /Ob2 /Oi /Oy /GS /EHsc /G7 (evidenced by add [esi+0x104], -1). Three critical idioms unlock the exact 367/367 match: (1) true signatures GetCameraHookPosition(pObj, 0) (2 args, ret 0xc) and SetPosition(Vector) (1 arg, ret 0xc) so push ebp is arg2 of GetCameraHookPosition and hoists above je L225; (2) calling m_pCameraObject->GetTransform()->SetPosition(...) directly in both branches so MSVC head-merges GetTransform() and preserves exact register allocation and quaternion multiply ordering; and (3) splitting float fPow = (float)pow(...); float fLerp = 1.0f - fPow; to match L199-L202 fsubr scheduling.
 */

#include <math.h>

typedef int BOOL;

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();
};

inline Vector operator-(const Vector& a, const Vector& b)
{
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vector operator+(const Vector& a, const Vector& b)
{
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector operator*(const Vector& v, float s)
{
    return Vector(v.x * s, v.y * s, v.z * s);
}

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {}
    Quaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

    __forceinline Quaternion operator*(const Quaternion& q1) const
    {
        return Quaternion(
            q1.w * w - q1.x * x - q1.y * y - q1.z * z,
            ((q1.w * x + q1.z * y) + q1.x * w) - q1.y * z,
            q1.w * y + (q1.x * z + (q1.y * w - q1.z * x)),
            q1.y * x + q1.z * w - q1.x * y + q1.w * z
        );
    }
};

extern "C" float __cdecl VectorLength(const Vector* pv);
extern "C" Quaternion __cdecl QuaternionLookAt(const Vector* pvForward, const Vector* pvUp);
extern "C" Quaternion __cdecl QuaternionFromEuler(float fPitch, float fYaw, float fRoll);
extern "C" Quaternion __cdecl QuaternionSlerp(Quaternion qFrom, const Quaternion* pqTo, float fT);
extern "C" Quaternion __cdecl QuaternionNormalize(Quaternion q);

extern Vector g_vWorldUp;

class CPlayerCreature {
public:
    unsigned char m_pad00[0x50];
    Vector m_vOrientation; // +0x50

    BOOL HasImmunity(int nType);
    BOOL IsInSpecialState();
};

class CAurTransform {
public:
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
    virtual void SetPosition(Vector vPos); // +0x40
};

class CAurObject {
public:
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
    virtual Quaternion SetOrientation(Quaternion q); // +0xa0
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual Quaternion GetOrientation(); // +0xb0
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual CAurTransform* GetTransform(); // +0x180
};

class CCombatMoveCamera {
public:
    Vector GetCameraHookPosition(CPlayerCreature* pObj, int bUseObjectZ);
};

class CCameraCombat {
public:
    unsigned char m_pad00[0x10];
    CAurObject* m_pCameraObject;       // +0x10
    unsigned char m_pad14[0x0c];
    float m_fYaw;                      // +0x20
    float m_fPitch;                    // +0x24
    unsigned char m_pad28[0x18];
    CPlayerCreature* m_pDefaultTarget; // +0x40
    unsigned char m_pad44[0x28];
    Vector m_vSavedLookAt;             // +0x6c
    unsigned char m_pad78[0x4c];
    CCombatMoveCamera* m_pMoveCamera;  // +0xc4
    unsigned char m_padC8[0x18];
    float m_fZoomFactor;               // +0xe0
    unsigned char m_padE4[0x04];
    Vector m_vCurrentLookAt;           // +0xe8
    unsigned char m_padF4[0x0c];
    BOOL m_bSmoothing;                 // +0x100
    int m_nSmoothFrames;               // +0x104

    void SetCameraOrientation(Vector vCameraPos, Vector vDesiredLookAt, float fDeltaTime, CPlayerCreature* pTarget);
};

void CCameraCombat::SetCameraOrientation(Vector vCameraPos, Vector vDesiredLookAt, float fDeltaTime, CPlayerCreature* pTarget)
{
    Vector vForward;

    if ((m_fZoomFactor > 1.0f || m_bSmoothing != 0) && !pTarget->HasImmunity(0x1b) && !pTarget->HasImmunity(7)) {
        m_vCurrentLookAt = (vDesiredLookAt - m_vCurrentLookAt) * 0.05f + m_vCurrentLookAt;
        if (m_bSmoothing == 0) {
            m_nSmoothFrames = 0x3c;
        }
        m_bSmoothing = 1;
    } else if (!pTarget->HasImmunity(0x1b) && !pTarget->HasImmunity(7) && !pTarget->IsInSpecialState()) {
        m_vCurrentLookAt = (vDesiredLookAt - m_vCurrentLookAt) * 0.15f + m_vCurrentLookAt;
    } else {
        m_vCurrentLookAt = (vDesiredLookAt - m_vCurrentLookAt) * 0.25f + m_vCurrentLookAt;
        m_bSmoothing = 0;
        m_nSmoothFrames = 0;
    }

    if (m_bSmoothing != 0 && m_fZoomFactor == 1.0f) {
        Vector vDiff = vDesiredLookAt - m_vCurrentLookAt;
        float fLen = VectorLength(&vDiff);
        m_nSmoothFrames--;
        if (fLen < 0.1f || m_nSmoothFrames <= 0) {
            m_bSmoothing = 0;
            m_nSmoothFrames = 0;
        }
    }

    vDesiredLookAt = m_vCurrentLookAt;
    m_vSavedLookAt = m_vCurrentLookAt;
    vForward = vDesiredLookAt - vCameraPos;
    vForward.Normalize();

    float fPow = (float)pow(0.5, (double)(fDeltaTime * 100.0f));
    float fLerp = 1.0f - fPow;

    if (pTarget != 0) {
        m_pCameraObject->GetTransform()->SetPosition(m_pMoveCamera->GetCameraHookPosition(pTarget, 0));
    } else {
        m_pCameraObject->GetTransform()->SetPosition(m_pMoveCamera->GetCameraHookPosition(m_pDefaultTarget, 0));
        vForward = pTarget->m_vOrientation;
    }

    Quaternion qLookAt = QuaternionLookAt(&vForward, &g_vWorldUp);
    Quaternion qTarget = QuaternionFromEuler(m_fPitch, m_fYaw, 0.0f) * qLookAt;
    m_pCameraObject->SetOrientation(
        QuaternionNormalize(
            QuaternionSlerp(m_pCameraObject->GetOrientation(), &qTarget, fLerp)
        )
    );
}
