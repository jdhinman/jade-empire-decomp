// Function: je_render_0040ed70
// Address:  0x0040ed70 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:46:33.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0040ed70
/*
 * Notes:
 * Subsystem & Role:
 * CAuroraPickState::Reset() resets a picking/hit-test state structure in Aurora_Renderer_D3D9.cpp back to its default "no hit" state before a new raycast or scene-pick query.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 0 stack arguments, void return, plain ret).
 * - CAuroraPickState layout:
 *   - +0x00: int m_bActive (reset to 0).
 *   - +0x04: int m_nObjectId (reset to -1 / invalid ID).
 *   - +0x50: int m_nHitNodeIndex (reset to -1).
 *   - +0x54: int m_nHitFlags (reset to 0).
 *   - +0x58: int m_nHitCount (reset to 0).
 *   - +0x5c: float m_fClosestDistance (reset to FLT_MAX = 3.402823466e+38f / 0x7f7fffff).
 *   - +0x60: int m_nSelectedId (reset to -1).
 *   - +0x64: int m_nScreenX (reset to 0).
 *   - +0x68: int m_nScreenY (reset to 0).
 * 
 * Algorithm & Side Effects:
 * Clears the active flag, hit flags, hit count, and screen coordinates to 0; invalidates object/node/selection IDs to -1; and resets the closest-hit distance threshold to FLT_MAX. Fields in +0x08..+0x4f (e.g., cached ray/position vectors) are left untouched.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) materializes 0 in EAX (xor eax, eax) and -1 in EDX (or edx, -1) up front and reuses both registers across all integer stores, while storing FLT_MAX directly as a 32-bit immediate (mov dword ptr [ecx+0x5c], 0x7f7fffff) without using the x87 FPU.
 */

class CAuroraPickState {
public:
    void Reset();

    int m_bActive;
    int m_nObjectId;
    unsigned char m_pad08[0x48];
    int m_nHitNodeIndex;
    int m_nHitFlags;
    int m_nHitCount;
    float m_fClosestDistance;
    int m_nSelectedId;
    int m_nScreenX;
    int m_nScreenY;
};

void CAuroraPickState::Reset() {
    m_bActive = 0;
    m_nHitFlags = 0;
    m_nObjectId = -1;
    m_nHitNodeIndex = -1;
    m_nHitCount = 0;
    m_fClosestDistance = 3.402823466e+38f;
    m_nSelectedId = -1;
    m_nScreenX = 0;
    m_nScreenY = 0;
}
