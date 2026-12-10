// Function: je_crt_004e9380
// Address:  0x004e9380 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:58.084Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9380
/*
 * Notes:
 * CHeadTrackingController::SetLookTarget (Engine_Runtime_CRT.cpp, 0x004e9380, 95 bytes) activates or deactivates a creature head-tracking look target based on a priority threshold.
 * 
 * Parameters (thiscall, ret 0xC):
 * - pPos (const SVector3*): World-space look target position (12 bytes).
 * - pDir (const SVector3*): Target orientation/direction vector (12 bytes).
 * - nPriority (int): Priority rank; values strictly less than 30 (0x1E) are accepted, while values >= 30 disable head tracking.
 * 
 * Key struct layout (CHeadTrackingController):
 * - m_vTargetPos (+0x1254): 12-byte SVector3 target position.
 * - m_vTargetDir (+0x1260): 12-byte SVector3 target direction.
 * - m_nPriority (+0x126C): Active look-target priority value.
 * - m_bActive (+0x1270): Boolean active flag (1 when tracking, 0 when disabled).
 * 
 * Algorithm and side effects:
 * Compares nPriority against 30. If nPriority < 30, writes m_nPriority = nPriority, sets m_bActive = 1, and copies both 12-byte vectors *pPos and *pDir into m_vTargetPos and m_vTargetDir. Otherwise clears m_bActive = 0 without touching the stored vectors or priority.
 * 
 * Compiler codegen notes:
 * Keeping the priority check at the top allows MSVC 7.1 /O2 to avoid pushing esi on the fast-path disable branch (>= 30), emitting a minimal 2-instruction else tail.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

class CHeadTrackingController {
public:
    uint32_t m_pad00[0x1254 / 4];
    SVector3 m_vTargetPos;   // +0x1254
    SVector3 m_vTargetDir;   // +0x1260
    int m_nPriority;         // +0x126C
    int m_bActive;           // +0x1270

    void SetLookTarget(const SVector3* pPos, const SVector3* pDir, int nPriority);
};

void CHeadTrackingController::SetLookTarget(const SVector3* pPos, const SVector3* pDir, int nPriority)
{
    if (nPriority < 30) {
        m_nPriority = nPriority;
        m_bActive = 1;
        m_vTargetPos = *pPos;
        m_vTargetDir = *pDir;
    } else {
        m_bActive = 0;
    }
}
