// Function: je_render_00632ac0
// Address:  0x00632ac0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:12:29.939Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632ac0
/*
 * Notes:
 * CAurRenderable::GetCameraPlaneDistance() (Aurora_Renderer_D3D9.cpp, __thiscall, 93 bytes) computes the perpendicular (view-plane) distance from this renderable object's world position to the active camera by projecting the displacement vector onto the camera's forward axis and taking the absolute value.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CAurRenderable*`, passed in `ecx`): stores world-space `CAurVector m_vPosition` (`{ float x, y, z; }`) at byte offset `+0x140`.
 * - `g_pActiveCamera` (`0x79e0e0`, `CAurCamera*`): global active camera object storing `CAurVector m_vPosition` at offset `+0x7c` and virtual `CAurVector GetForwardVector()` at vtable offset `+0x34` (index 13).
 * - Returns (`float`, in `st(0)`): `fabsf(DotProduct(m_vPosition - g_pActiveCamera->m_vPosition, g_pActiveCamera->GetForwardVector()))`.
 * 
 * Algorithm & Edge Cases:
 * 1. Computes `vDelta = m_vPosition - g_pActiveCamera->m_vPosition` component-wise into a 12-byte stack temporary at `[esp+0x0]`.
 * 2. Calls `g_pActiveCamera->GetForwardVector()`, passing hidden sret buffer `[esp+0xc]`.
 * 3. Evaluates the dot product `vDelta.z * fwd.z + vDelta.y * fwd.y + vDelta.x * fwd.x` using x87 instructions and applies `fabs`.
 * 4. Assumes `g_pActiveCamera` is non-NULL.
 * 
 * Codegen Notes:
 * Passing the temporary `GetForwardVector()` result by `const CAurVector&` into an inlined `DotProduct` helper causes MSVC 7.1 `/O2 /Oi` to dereference the returned sret pointer in `eax` (`[eax+8]`, `[eax+4]`, `[eax]`) and emit the inline `fabs` instruction in a 0x18-byte stack frame.
 */

#include <math.h>

struct CAurVector {
    float x;
    float y;
    float z;
};

inline float DotProduct(const CAurVector& a, const CAurVector& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

class CAurCamera {
public:
    unsigned char m_pad04[0x78];
    CAurVector m_vPosition;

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
    virtual CAurVector GetForwardVector();
};

extern CAurCamera* g_pActiveCamera;

class CAurRenderable {
public:
    unsigned char m_pad00[0x140];
    CAurVector m_vPosition;

    float GetCameraPlaneDistance();
};

float CAurRenderable::GetCameraPlaneDistance() {
    CAurVector vDelta;
    vDelta.x = m_vPosition.x - g_pActiveCamera->m_vPosition.x;
    vDelta.y = m_vPosition.y - g_pActiveCamera->m_vPosition.y;
    vDelta.z = m_vPosition.z - g_pActiveCamera->m_vPosition.z;
    return (float)fabs(DotProduct(vDelta, g_pActiveCamera->GetForwardVector()));
}
