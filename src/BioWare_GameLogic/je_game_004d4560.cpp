// Function: je_game_004d4560
// Address:  0x004d4560 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:54:17.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d4560
/*
 * Notes:
 * CMotionState::CMotionState() (0x004d4560, 235 bytes) is the default constructor for an internal 0x74-byte movement/steering state structure in BioWare_GameLogic.cpp (instantiated in arrays via the MSVC vector constructor iterator referenced from 0x004d7742).
 * 
 * Layout & Fields:
 * - 0x00..0x47: Six 12-byte CVector3 members (m_vPosition at 0x00, m_vOrientation at 0x0c, m_vVelocity at 0x18, m_vAcceleration at 0x24, m_vTargetPos at 0x30, m_vDesiredVel at 0x3c), each holding three IEEE-754 floats.
 * - 0x48 (uint8_t m_nSubState): uninitialized here, updated during steering evaluation.
 * - 0x49 (uint8_t m_nMode): initialized to 2 (default movement mode).
 * - 0x4c (uint32_t m_nFlags), 0x50 (uint32_t m_nOverride), 0x54 (uint8_t m_bActive): zero-initialized.
 * - 0x58 (int32_t m_nLastIndex): initialized to -1 (0xffffffff, invalid index sentinel).
 * - 0x5c..0x73: Six 32-bit pointer fields (m_pOwner, m_pTarget, m_pController, m_pPathNode, m_pWaypoint, m_pAuxData), all null-initialized.
 * 
 * Algorithm & Codegen Notes:
 * The six CVector3 members are first default-constructed to zero in declaration order (0x00..0x44), then explicitly reset in the constructor body via CVector3(0.0f, 0.0f, 0.0f) temporary assignments interleaved with m_pOwner = 0 before m_vOrientation. MSVC 7.1 (/O2) reuses a single 12-byte stack temporary slot ([esp+0x4..0xc]) across all six assignments, copy-propagating zero from ecx/edx/esi into the destination fields while leaving the non-eliminated writes to the temporary slot intact. Returns this in eax (__thiscall).
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CMotionState {
public:
    CVector3 m_vPosition;       // 0x00
    CVector3 m_vOrientation;    // 0x0c
    CVector3 m_vVelocity;       // 0x18
    CVector3 m_vAcceleration;   // 0x24
    CVector3 m_vTargetPos;      // 0x30
    CVector3 m_vDesiredVel;     // 0x3c
    uint8_t  m_nSubState;       // 0x48
    uint8_t  m_nMode;           // 0x49
    uint8_t  m_pad4A[2];        // 0x4a
    uint32_t m_nFlags;          // 0x4c
    uint32_t m_nOverride;       // 0x50
    uint8_t  m_bActive;         // 0x54
    uint8_t  m_pad55[3];        // 0x55
    int32_t  m_nLastIndex;      // 0x58
    void*    m_pOwner;          // 0x5c
    void*    m_pTarget;         // 0x60
    void*    m_pController;     // 0x64
    void*    m_pPathNode;       // 0x68
    void*    m_pWaypoint;       // 0x6c
    void*    m_pAuxData;        // 0x70

    CMotionState();
};

CMotionState::CMotionState() {
    m_vPosition = CVector3(0.0f, 0.0f, 0.0f);
    m_vVelocity = CVector3(0.0f, 0.0f, 0.0f);
    m_vAcceleration = CVector3(0.0f, 0.0f, 0.0f);
    m_vDesiredVel = CVector3(0.0f, 0.0f, 0.0f);
    m_vTargetPos = CVector3(0.0f, 0.0f, 0.0f);
    m_pOwner = 0;
    m_vOrientation = CVector3(0.0f, 0.0f, 0.0f);
    m_nFlags = 0;
    m_pTarget = 0;
    m_pController = 0;
    m_pAuxData = 0;
    m_pPathNode = 0;
    m_pWaypoint = 0;
    m_nMode = 2;
    m_nOverride = 0;
    m_bActive = 0;
    m_nLastIndex = -1;
}
