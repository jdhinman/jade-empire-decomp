// Function: je_game_004d42e0
// Address:  0x004d42e0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:45:13.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d42e0
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Camera & Spatial Orientation Basis (BioWare_GameLogic.cpp).
 * Role: CCameraBasis::SetForwardDirection(Vector3 vDir) normalizes an incoming 3D direction vector to set the object's forward axis and computes the horizontal right axis by crossing forward with the world-up unit vector (0, 0, 1).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CCameraBasis* orientation/camera controller instance.
 *   - +0x30: Vector3 m_vRight (12-byte x/y/z float vector, set to Cross(m_vForward, (0, 0, 1))).
 *   - +0x3c: Vector3 m_vForward (12-byte x/y/z float vector, set to Normalize(vDir)).
 * - vDir (Vector3 passed by value, 12 bytes on stack cleaned via ret 0xc): desired forward direction.
 * 
 * Algorithm & Side Effects:
 * 1. Calls Vector3_Normalize(vDir) (0x5c0b50) and copies the resulting normalized Vector3 into m_vForward (+0x3c).
 * 2. Constructs temporary unit up vector Vector3(0.0f, 0.0f, 1.0f) on the stack, calls Vector3_Cross(m_vForward, vUp) (0x5c0c00), and copies the result into m_vRight (+0x30).
 * 
 * Edge Cases & Modding Notes:
 * - Assumes vDir is non-collinear with world +Z (0, 0, 1); passing a pure vertical vector yields a zero-length m_vRight vector.
 * - Uses BioWare Aurora's Z-up right-handed coordinate convention; useful reference for camera and character facing mods.
 * - Compiler codegen: both Vector3-returning __cdecl calls use hidden sret pointers into the 0x18-byte stack frame, batching stack cleanup into a single add esp, 0x14 and matching all 38 instructions verbatim.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern "C" Vector3 __cdecl Vector3_Normalize(const Vector3& v);
extern "C" Vector3 __cdecl Vector3_Cross(const Vector3& a, const Vector3& b);

class CCameraBasis {
public:
    unsigned char m_pad00[0x30];
    Vector3 m_vRight;
    Vector3 m_vForward;

    void SetForwardDirection(Vector3 vDir);
};

void CCameraBasis::SetForwardDirection(Vector3 vDir) {
    m_vForward = Vector3_Normalize(vDir);
    m_vRight = Vector3_Cross(m_vForward, Vector3(0.0f, 0.0f, 1.0f));
}
