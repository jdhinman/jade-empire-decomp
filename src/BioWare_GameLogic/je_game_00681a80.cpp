// Function: je_game_00681a80
// Address:  0x00681a80 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:19:20.471Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681a80
/*
 * Notes:
 * CMinigameEntity::SetYawAngle (0x00681a80, 148 B) updates the yaw orientation of a minigame entity (such as the flyer/shooter craft) and synchronizes its underlying Aurora scene node quaternion.
 * 
 * Struct layout & fields:
 * - `CMinigameEntity` (`this` in `esi`): `m_pNode` (+0x3fc, `CAurNode*` scene node interface with virtual `SetOrientation(CQuaternion)` at vtable offset +0x24), `m_vEulerAngles` (+0x41c, 12-byte `CVector` storing pitch/yaw/roll Euler angles), and `m_fYawAngle` (+0x20e48, `float`).
 * - `CQuaternion`: 16-byte quaternion (`x, y, z, w`) with a user-defined default constructor `CQuaternion() {}`.
 * - `EulerToQuat(float fX, float fY, float fZ)` (`0x005c4cc0`): converts three separate Euler angle floats into a `CQuaternion` returned by value via hidden return pointer.
 * 
 * Algorithm & side effects:
 * 1. Stores `fAngle` into `m_fYawAngle` (+0x20e48).
 * 2. Constructs `CVector(0.0f, fAngle, 0.0f)` and assigns it to `m_vEulerAngles` (+0x41c), zeroing pitch and roll while setting yaw to `fAngle`.
 * 3. Converts `(m_vEulerAngles.x, m_vEulerAngles.y, m_vEulerAngles.z)` to a quaternion via `EulerToQuat` and passes the resulting `CQuaternion` by value to `m_pNode->SetOrientation(...)` (vtable +0x24), discarding the returned previous/applied `CQuaternion`.
 * 
 * Codegen notes:
 * Defining a default constructor `CQuaternion() {}` makes `CQuaternion` a non-POD UDT, which triggers MSVC 7.1's exact hidden-return-slot reuse (`sub esp, 0x20`), `ecx = esp` 16-byte argument copy, and `m_pNode` reload from `[esi+0x3fc]` prior to the virtual call.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    CQuaternion() {}
    float x;
    float y;
    float z;
    float w;
};

extern "C" CQuaternion EulerToQuat(float fX, float fY, float fZ);

struct CAurNode {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual CQuaternion SetOrientation(CQuaternion qOrient); // +0x24
};

struct CMinigameEntity {
    unsigned char m_pad00[0x3fc];
    CAurNode* m_pNode;              // +0x3fc
    unsigned char m_pad400[0x1c];
    CVector m_vEulerAngles;         // +0x41c
    unsigned char m_pad428[0x20a20];
    float m_fYawAngle;              // +0x20e48

    void SetYawAngle(float fAngle);
};

void CMinigameEntity::SetYawAngle(float fAngle) {
    m_fYawAngle = fAngle;
    m_vEulerAngles = CVector(0.0f, fAngle, 0.0f);
    m_pNode->SetOrientation(EulerToQuat(m_vEulerAngles.x, m_vEulerAngles.y, m_vEulerAngles.z));
}
