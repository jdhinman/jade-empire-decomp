// Function: je_game_00421ad0
// Address:  0x00421ad0 (472 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:13.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00421ad0
/*
 * Notes:
 * CGameCamera::RotateAroundTarget initiates a smooth orbital camera rotation by fAngle radians around the vertical world up axis centered on the camera's current target position.
 * 
 * Parameters and key fields:
 * - fAngle: rotation angle in radians around g_vUpAxis (0, 0, 1).
 * - this+0x38 (m_pTargetNode): target scene node (vtable +0xac GetPosition).
 * - this+0x3c (m_pCameraNode): camera scene node (vtable +0xac GetPosition).
 * - this+0x48 (m_vTargetPos): cached target world coordinates (CVector3).
 * - this+0xbc (m_fLerpWeight), +0xc0 (m_fLerpTimer): interpolation weight (reset to 1.0f) and timer (reset to 0.0f).
 * - this+0xe0 (m_bRotating): active rotation flag set to 1.
 * - this+0x100 (m_vGoalPos): destination camera world position for the interpolation.
 * 
 * Algorithm and side effects:
 * 1. Sets m_bRotating = 1 and constructs an axis-angle quaternion qRot(g_vUpAxis, fAngle).
 * 2. Computes the camera's current offset from the target: vOffset = m_pCameraNode->GetPosition() - m_vTargetPos.
 * 3. Rotates vOffset by qRot (fast-pathing identity when w == 1.0f || w == -1.0f, otherwise expanding the 9 quaternion products) and adds m_vTargetPos via CVector3::operator+.
 * 4. Overrides vRotated.z with GetCameraGroundHeight(&m_pTargetNode->GetPosition()) + 2.0f so the camera stays 2 meters above the target's ground plane.
 * 5. Stores vRotated into m_vGoalPos, sets m_fLerpWeight = 1.0f, and zeroes m_fLerpTimer.
 * 
 * Compiler codegen notes:
 * Using CVector3::operator+ with m_vTargetPos keeps vRotated.z live through CSE so all 9 quaternion products are precomputed and 5 are spilled into the exact 0x38-byte stack frame before late DCE removes the unused z rotation; splitting vRotated.z += 2.0f matches the final fadd/mov schedule.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion(CVector3 vAxis, float fAngle);

    __forceinline CVector3 RotateVector(const CVector3& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float xw = x * w;
        float yz = z * y;
        float yw = y * w;
        float zw = z * w;
        return CVector3(
            ((xy - zw) * v.y - (zz + yy) * v.x + (xz + yw) * v.z) * 2.0f + v.x,
            ((yz - xw) * v.z - (zz + xx) * v.y + (zw + xy) * v.x) * 2.0f + v.y,
            ((xz - yw) * v.x - (yy + xx) * v.z + (xw + yz) * v.y) * 2.0f + v.z
        );
    }
};

struct CCameraNode {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58(); virtual void Pad5C();
    virtual void Pad60(); virtual void Pad64(); virtual void Pad68(); virtual void Pad6C();
    virtual void Pad70(); virtual void Pad74(); virtual void Pad78(); virtual void Pad7C();
    virtual void Pad80(); virtual void Pad84(); virtual void Pad88(); virtual void Pad8C();
    virtual void Pad90(); virtual void Pad94(); virtual void Pad98(); virtual void Pad9C();
    virtual void PadA0(); virtual void PadA4(); virtual void PadA8();
    virtual CVector3 GetPosition(); // +0xac
};

extern CVector3 g_vUpAxis;

struct CGameCamera {
    unsigned char m_pad00[0x38];
    CCameraNode* m_pTargetNode;     // +0x38
    CCameraNode* m_pCameraNode;     // +0x3c
    unsigned char m_pad40[0x8];
    CVector3 m_vTargetPos;          // +0x48
    unsigned char m_pad54[0x68];
    float m_fLerpWeight;            // +0xbc
    float m_fLerpTimer;             // +0xc0
    unsigned char m_padC4[0x1c];
    int m_bRotating;                // +0xe0
    unsigned char m_padE4[0x1c];
    CVector3 m_vGoalPos;            // +0x100

    float GetCameraGroundHeight(const CVector3* pPos);
    void RotateAroundTarget(float fAngle);
};

void CGameCamera::RotateAroundTarget(float fAngle) {
    m_bRotating = 1;

    CQuaternion qRot(g_vUpAxis, fAngle);
    CVector3 vOffset = m_pCameraNode->GetPosition() - m_vTargetPos;
    CVector3 vRotated = qRot.RotateVector(vOffset) + m_vTargetPos;
    vRotated.z = GetCameraGroundHeight(&m_pTargetNode->GetPosition());
    vRotated.z += 2.0f;

    m_vGoalPos = vRotated;
    m_fLerpWeight = 1.0f;
    m_fLerpTimer = 0.0f;
}
