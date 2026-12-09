// Function: je_crt_0045bdc0
// Address:  0x0045bdc0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:12:14.929Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bdc0
/*
 * Notes:
 * Function: CProjectileMotionState::Reset()
 * Subsystem: Gameplay / Movement & Projectile Motion State
 * 
 * Role: Resets all scalar state fields, target object ID, and five 3D Vector fields of a CProjectileMotionState object to their default inactive values (0 for counters/vectors, g_nInvalidObjectId for m_oidTarget, and 1 for m_bEnabled).
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CProjectileMotionState (0x90 bytes):
 *   - +0x04, +0x08, +0x0c: int m_nStateA, m_nStateB, m_nFlag0C (0).
 *   - +0x10..+0x18: int m_nCounter10..m_nCounter18 (0).
 *   - +0x1c: unsigned int m_oidTarget (set to g_nInvalidObjectId at 0x0075b394).
 *   - +0x20..+0x34: int m_nFlags20, m_nParam24..m_nParam34 (0).
 *   - +0x3c, +0x48, +0x54, +0x6c, +0x78: five 12-byte Vector members (m_vStartPos, m_vDirection, m_vEndPos, m_vVelocity, m_vAcceleration), assigned Vector(0.0f, 0.0f, 0.0f) in exact order (+0x3c, +0x54, +0x48, +0x6c, +0x78).
 *   - +0x84: int m_bEnabled (1).
 *   - +0x88, +0x8c: int m_nMode, m_nSubMode (0).
 * 
 * Algorithm & Side Effects:
 * Straight-line branchless reset of all state fields with zero function calls.
 * 
 * Compiler Notes:
 * MSVC 7.1 allocates a shared 12-byte stack temporary [esp+4..0xc] for the five Vector(0.0f, 0.0f, 0.0f) rvalues, emitting dead zero-stores into the stack slot while directly storing zero from esi into each Vector member and keeping 0 in eax for all scalar fields.
 */

extern const unsigned int g_nInvalidObjectId;

struct Vector {
    float x;
    float y;
    float z;
    Vector(float fx = 0.0f, float fy = 0.0f, float fz = 0.0f) : x(fx), y(fy), z(fz) {}
};

class CProjectileMotionState {
public:
    unsigned int m_nField00;
    int m_nStateA;
    int m_nStateB;
    int m_nFlag0C;
    int m_nCounter10;
    int m_nCounter14;
    int m_nCounter18;
    unsigned int m_oidTarget;
    int m_nFlags20;
    int m_nParam24;
    int m_nParam28;
    int m_nParam2C;
    int m_nParam30;
    int m_nParam34;
    int m_nPad38;
    Vector m_vStartPos;
    Vector m_vDirection;
    Vector m_vEndPos;
    Vector m_vReserved60;
    Vector m_vVelocity;
    Vector m_vAcceleration;
    int m_bEnabled;
    int m_nMode;
    int m_nSubMode;

    void Reset();
};

void CProjectileMotionState::Reset() {
    m_nStateA = 0;
    m_nStateB = 0;
    m_oidTarget = g_nInvalidObjectId;
    m_vStartPos = Vector(0.0f, 0.0f, 0.0f);
    m_vEndPos = Vector(0.0f, 0.0f, 0.0f);
    m_vDirection = Vector(0.0f, 0.0f, 0.0f);
    m_vVelocity = Vector(0.0f, 0.0f, 0.0f);
    m_vAcceleration = Vector(0.0f, 0.0f, 0.0f);
    m_nCounter10 = 0;
    m_nCounter14 = 0;
    m_nCounter18 = 0;
    m_nParam24 = 0;
    m_nParam28 = 0;
    m_nParam2C = 0;
    m_nParam30 = 0;
    m_nParam34 = 0;
    m_nFlags20 = 0;
    m_bEnabled = 1;
    m_nMode = 0;
    m_nFlag0C = 0;
    m_nSubMode = 0;
}
