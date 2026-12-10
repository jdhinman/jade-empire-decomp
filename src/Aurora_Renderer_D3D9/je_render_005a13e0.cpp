// Function: je_render_005a13e0
// Address:  0x005a13e0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:58:32.951Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a13e0
/*
 * Notes:
 * CPositionTrack::GetCurrentTransform (VA 0x005a13e0, 111 bytes, Aurora_Renderer_D3D9.cpp) samples the current animation keyframe's 3D position from a packed float array and outputs an identity orientation quaternion.
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CPositionTrack` instance (`m_pOwner` at +0x04 pointing to `CNodeOwner` with `int m_nCurrentFrame` at +0x174; `float* m_pKeyFloats` at +0x80 storing packed `(x, y, z)` triplets).
 * - `pOutPos` (stack +0x04): Output `Vector3*` receiving the sampled position.
 * - `pOutOri` (stack +0x08, `ret 0x8`): Output `CNodeQuat*` receiving the identity quaternion `(1.0f, 0.0f, 0.0f, 0.0f)`.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nIdx = m_pOwner->m_nCurrentFrame * 3` (`lea eax, [eax+eax*2]`) and copies the 12-byte `Vector3` at `m_pKeyFloats + nIdx` into `*pOutPos`.
 * 2. Constructs a temporary `CNodeQuat(1.0f, 0.0f, 0.0f, 0.0f)` on the 16-byte stack frame and copies all four components into `*pOutOri`.
 * 
 * Modding & Codegen Notes:
 * Indexing a flat `float* m_pKeyFloats` with explicit `m_nCurrentFrame * 3` reproduces MSVC 7.1's exact `mov ecx, [ecx+0x80]; lea eax, [eax+eax*2]; lea edx, [ecx+eax*4]` sequence and locks the `eax/ecx/edx` scratch register phase across all 28 instructions.
 */

#include "je_common.h"

struct CNodeQuat {
    float w, x, y, z;

    CNodeQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
};

struct CNodeOwner {
    unsigned char m_pad00[0x174];
    int m_nCurrentFrame;
};

class CPositionTrack {
public:
    unsigned char m_pad00[0x04];
    CNodeOwner* m_pOwner;
    unsigned char m_pad08[0x78];
    float* m_pKeyFloats;

    void GetCurrentTransform(Vector3* pOutPos, CNodeQuat* pOutOri);
};

void CPositionTrack::GetCurrentTransform(Vector3* pOutPos, CNodeQuat* pOutOri) {
    int nIdx = m_pOwner->m_nCurrentFrame * 3;
    *pOutPos = *(Vector3*)(m_pKeyFloats + nIdx);
    *pOutOri = CNodeQuat(1.0f, 0.0f, 0.0f, 0.0f);
}
