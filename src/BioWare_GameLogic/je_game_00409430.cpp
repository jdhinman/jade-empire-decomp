// Function: je_game_00409430
// Address:  0x00409430 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:33:41.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409430
/*
 * Notes:
 * CCameraController::SetTargetAndBlendTime (BioWare_GameLogic.cpp, 0x00409430) copies a 3D target position vector into the controller, clamps a blend/duration float to be non-negative (>= 0.0f), and notifies the global game app to refresh camera/state.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCameraController*): m_vTargetPos (+0xed34, 12-byte CVector3) and m_fBlendTime (+0xed40, float).
 * - pPos (const CVector3*, `[esp+0x4]`): 12-byte source vector copied into `m_vTargetPos`.
 * - fBlendTime (float, `[esp+0x8]`): clamped via `MaxFloat(0.0f, fBlendTime)` before storing into `m_fBlendTime`.
 * - g_pGameApp (0x76c924): calls `UpdateCameraState()` (0x409300) at the end of both clamp branches.
 * 
 * Algorithm & Side Effects:
 * Performs a 12-byte struct copy `m_vTargetPos = *pPos`, assigns `m_fBlendTime = MaxFloat(0.0f, fBlendTime)` (i.e. `(0.0f > fBlendTime) ? 0.0f : fBlendTime`), and invokes `g_pGameApp->UpdateCameraState()`.
 * 
 * Compiler Codegen Notes:
 * Using literal `0.0f` (`.rdata` constant 0x6e2718) instead of an `extern float` eliminates memory aliasing with `m_vTargetPos = *pPos`, allowing MSVC 7.1 (/O2) to hoist `fld 0.0f; fcomp [esp+0x8]` above `push esi` while interleaving the 3-dword vector copy before `fnstsw ax; pop esi; test ah, 0x41; jne`. The ternary `MaxFloat(0.0f, fBlendTime)` preserves `fld/fstp` stores and tail-duplicates `g_pGameApp->UpdateCameraState(); ret 0x8`, matching all 25 instructions byte-for-byte with `stack_delta == 0`.
 */

struct CVector3 {
    float x, y, z;
};

struct CGameApp {
    void UpdateCameraState();
};

extern CGameApp* g_pGameApp;

struct CCameraController {
    char m_pad00[0xed34];
    CVector3 m_vTargetPos;
    float m_fBlendTime;

    void SetTargetAndBlendTime(const CVector3* pPos, float fBlendTime);
};

static inline float MaxFloat(float a, float b) {
    return (a > b) ? a : b;
}

void CCameraController::SetTargetAndBlendTime(const CVector3* pPos, float fBlendTime)
{
    m_vTargetPos = *pPos;
    m_fBlendTime = MaxFloat(0.0f, fBlendTime);
    g_pGameApp->UpdateCameraState();
}
