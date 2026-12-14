// Function: je_render_005c4cc0
// Address:  0x005c4cc0 (442 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:52:02.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c4cc0
/*
 * Notes:
 * QuatFromEuler(float fYawDeg, float fPitchDeg, float fRollDeg) (0x005C4CC0, 442 bytes) is a __cdecl Aurora math library utility that constructs a unit quaternion from three Euler angles in degrees using Z-X-Y intrinsic composition: CQuaternion(g_vAxisZ, fYawDeg * DEG2RAD) * CQuaternion(g_vAxisX, fPitchDeg * DEG2RAD) * CQuaternion(g_vAxisY, fRollDeg * DEG2RAD).
 * 
 * Parameters & Return Value:
 * - Hidden return slot (esp+0x4): pointer to caller-allocated CQuaternion (16 bytes: w, x, y, z).
 * - fYawDeg (esp+0x8): rotation about global Z-axis g_vAxisZ (0x0075D0E4: 0, 0, 1) in degrees.
 * - fPitchDeg (esp+0xc): rotation about global X-axis g_vAxisX (0x0075D0CC: 1, 0, 0) in degrees.
 * - fRollDeg (esp+0x10): rotation about global Y-axis g_vAxisY (0x0075D0D8: 0, 1, 0) in degrees.
 * - Returns the composed CQuaternion by value (pointer returned in eax).
 * 
 * Algorithm & Compiler Codegen:
 * Each degree angle is converted to radians by multiplying by 0.017453292f (0x006E3218, PI/180) and passed to the axis-angle constructor CQuaternion::CQuaternion(CVector3, float) (0x005C3010). MSVC 7.1 evaluates the right-hand operand of the first multiplication first (qX at esp+0x10), then qZ at esp+0x20, computes qZ * qX via the inlined Hamilton product operator* into esp+0x00..0x0c, constructs qY at esp+0x30, and finally computes (qZ * qX) * qY directly onto the x87 FPU stack and stores the four components straight into the hidden return slot without an extra copy. Called by camera and orientation routines including CGameCamera::Update (0x0041D690).
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
    CQuaternion(CVector3 vAxis, float fRadians);
};

static __forceinline CQuaternion operator*(const CQuaternion& a, const CQuaternion& b) {
    return CQuaternion(
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.y * b.z + a.w * b.x + a.x * b.w - a.z * b.y,
        a.w * b.y - a.x * b.z + a.z * b.x + a.y * b.w,
        a.x * b.y + a.w * b.z - a.y * b.x + a.z * b.w
    );
}

extern CVector3 g_vAxisX;
extern CVector3 g_vAxisY;
extern CVector3 g_vAxisZ;

CQuaternion __cdecl QuatFromEuler(float fYawDeg, float fPitchDeg, float fRollDeg) {
    const float kDegToRad = 0.017453292f;
    return CQuaternion(g_vAxisZ, fYawDeg * kDegToRad) *
           CQuaternion(g_vAxisX, fPitchDeg * kDegToRad) *
           CQuaternion(g_vAxisY, fRollDeg * kDegToRad);
}
