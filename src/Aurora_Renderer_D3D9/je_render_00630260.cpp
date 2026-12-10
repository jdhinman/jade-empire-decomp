// Function: je_render_00630260
// Address:  0x00630260 (247 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:53:16.251Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630260
/*
 * Notes:
 * CCameraJitter::ComputeJitteredPosition computes a randomly jittered 3D world-space position around the active render camera's origin along its right and up basis vectors (used for camera shake or sub-pixel jitter sampling).
 * 
 * Parameters & Layout:
 * - this (ECX): CCameraJitter* holding CRenderCamera* m_pCamera at +0x04 and output CFloatVec3 m_vJitteredPos at +0x08..+0x10.
 * - fScaleX ([esp+4]): float horizontal jitter scale factor.
 * - fScaleY ([esp+8]): float vertical jitter scale factor.
 * - CRenderCamera holds basis vectors m_vRight (CFloatVec3 at +0x13C), m_vUp (CFloatVec3 at +0x148), and m_vOrigin (CFloatVec3 at +0x184).
 * 
 * Algorithm & Side Effects:
 * 1. Calls CRT rand() twice to generate uniform random offsets in [-0.5, +0.5] using (float)rand() * (1.0f / 32767.0f) - 0.5f, scaled by fScaleX and fScaleY respectively.
 * 2. Multiplies each offset by 0.01f, scales m_pCamera->m_vRight and m_pCamera->m_vUp accordingly, adds both displacements to m_pCamera->m_vOrigin, and stores the resulting 3D vector into m_vJitteredPos.
 * 
 * Codegen Details:
 * Using constructor-return expressions (return CFloatVec3(...)) in operator* and operator+ enables MSVC 7.1 return-value optimization, avoiding redundant struct copies and matching all 62 x87 FPU and stack-slot instructions (sub esp, 0x28) identically.
 */

extern "C" int rand();

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CFloatVec3 operator*(float fScale) const {
        return CFloatVec3(x * fScale, y * fScale, z * fScale);
    }

    CFloatVec3 operator+(const CFloatVec3& rhs) const {
        return CFloatVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

class CRenderCamera {
public:
    uint8_t m_pad00[0x13C];
    CFloatVec3 m_vRight;
    CFloatVec3 m_vUp;
    uint8_t m_pad154[0x30];
    CFloatVec3 m_vOrigin;
};

class CCameraJitter {
public:
    uint32_t m_pad00;
    CRenderCamera* m_pCamera;
    CFloatVec3 m_vJitteredPos;

    void ComputeJitteredPosition(float fScaleX, float fScaleY);
};

void CCameraJitter::ComputeJitteredPosition(float fScaleX, float fScaleY) {
    float fOffsetX = ((float)rand() * (1.0f / 32767.0f) - 0.5f) * fScaleX;
    float fOffsetY = ((float)rand() * (1.0f / 32767.0f) - 0.5f) * fScaleY;

    m_vJitteredPos = m_pCamera->m_vOrigin
        + m_pCamera->m_vRight * (fOffsetX * 0.01f)
        + m_pCamera->m_vUp * (fOffsetY * 0.01f);
}
