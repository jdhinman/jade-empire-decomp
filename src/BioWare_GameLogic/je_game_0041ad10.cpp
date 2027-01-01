// Function: je_game_0041ad10
// Address:  0x0041ad10 (508 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:22:36.475Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041ad10
/*
 * Notes:
 * CScriptedCamera::RollCamera(float fAngle, float fDuration, int bWait, int nEaseMode) is the cutscene camera roll action. this is ECX, four stack arguments, ret 0x10, frame 0x40. It always samples pitch, yaw, and roll from the scene-node orientation at +0x38 through GetOrientation at vtable +0x2C. When fDuration is <= 0 it builds a local rotation from the current quaternion, the roll angle, and zero pitch/yaw, multiplies the quaternions, and writes the result through SetOrientation at vtable +0x24. Otherwise it stores duration at +0x174, angular rate angle/duration at +0x178, ease mode at +0x17C, remaining time at +0x180, acceleration angle/(duration*duration*0.25) at +0x184, and elapsed 0 at +0x188. If bWait is set it waits on camera flag 0x10, then copies flags from +0xD0 to +0xCC and ORs 0x10 into the live flags. Quaternion components are stored w,x,y,z. The multiply is the Hamilton product; the x component begins with a.z*b.y. Modders changing roll timing must keep the 0.25 ease scale and the flag 0x10 wait path. The parenthesized first product is required for the original instruction schedule of the immediate-orientation path.
 */

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {}
    Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

__forceinline Quaternion operator*(const Quaternion& a, const Quaternion& b) {
    return Quaternion(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        (a.z * b.y) + a.x * b.w + a.w * b.x - a.y * b.z,
        a.y * b.w - a.z * b.x + a.x * b.z + a.w * b.y,
        a.z * b.w + a.y * b.x - a.x * b.y + a.w * b.z
    );
}

extern "C" {
    float GetQuaternionPitch(const Quaternion& q);
    float GetQuaternionYaw(const Quaternion& q);
    float GetQuaternionRoll(Quaternion q);
    Quaternion CreateLocalRotation(Quaternion qBase, float fPitch, float fRoll, float fYaw);
}

struct CCameraNode {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual Quaternion SetOrientation(Quaternion qRot); // +0x24
    virtual void VFunc10();
    virtual Quaternion GetOrientation();                // +0x2C
};

class CScriptedCamera {
public:
    unsigned char m_pad00[0x38];
    CCameraNode* m_pSceneNode;    // +0x38
    unsigned char m_pad3C[0x90];
    unsigned int m_nPrevFlags;    // +0xCC
    unsigned int m_nFlags;        // +0xD0
    unsigned char m_padD4[0xA0];
    float m_fRollDuration;        // +0x174
    float m_fRollRate;            // +0x178
    int m_nRollEaseMode;          // +0x17C
    float m_fRollRemaining;       // +0x180
    float m_fRollAccel;           // +0x184
    float m_fRollElapsed;         // +0x188

    void WaitForCameraFlag(int nFlag);
    void RollCamera(float fAngle, float fDuration, int bWait, int nEaseMode);
};

void CScriptedCamera::RollCamera(float fAngle, float fDuration, int bWait, int nEaseMode) {
    GetQuaternionPitch(m_pSceneNode->GetOrientation());
    GetQuaternionYaw(m_pSceneNode->GetOrientation());
    GetQuaternionRoll(m_pSceneNode->GetOrientation());

    Quaternion qCurrent = m_pSceneNode->GetOrientation();
    if (fDuration <= 0.0f) {
        m_pSceneNode->SetOrientation(qCurrent * CreateLocalRotation(qCurrent, 0.0f, fAngle, 0.0f));
    } else {
        m_fRollDuration = fDuration;
        m_fRollRate = fAngle / fDuration;
        m_nRollEaseMode = nEaseMode;
        m_fRollRemaining = fDuration;
        m_fRollAccel = fAngle / (fDuration * fDuration * 0.25f);
        m_fRollElapsed = 0.0f;
        if (bWait) {
            WaitForCameraFlag(0x10);
        }
        m_nPrevFlags = m_nFlags;
        m_nFlags |= 0x10;
    }
}
