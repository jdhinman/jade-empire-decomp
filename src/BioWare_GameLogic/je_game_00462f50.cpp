// Function: je_game_00462f50
// Address:  0x00462f50 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:07:37.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00462f50
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRaySegment::CAuroraRaySegment is a two-vector value constructor in BioWare_GameLogic.cpp (called from game-layer spatial/collision logic at VA 0x00464aa0) that initializes a 24-byte pair of 3D vectors (origin and direction/extent) from two by-value CVector3 arguments.
 * 
 * Parameters & Data Structures:
 * - this (ECX, returned in EAX): Pointer to CAuroraRaySegment (24 bytes):
 *   - +0x00: CVector3 m_vOrigin (float x, y, z)
 *   - +0x0c: CVector3 m_vDirection (float x, y, z)
 * - vOrigin (CVector3, [esp+0x4..0xc]): First 12-byte 3D vector passed by value on the stack.
 * - vDirection (CVector3, [esp+0x10..0x18]): Second 12-byte 3D vector passed by value on the stack.
 * 
 * Algorithm & Side Effects:
 * First runs the default CVector3 constructors for m_vOrigin and m_vDirection, zero-initializing all six 32-bit float fields (+0x00 through +0x14). Then the constructor body assigns m_vOrigin = vOrigin and m_vDirection = vDirection, copying all six 32-bit words from the stack parameters into this, and returns this in EAX.
 * 
 * Edge Cases & Codegen:
 * Because the members are initialized in the body rather than the member initializer list, MSVC 2003 (/O2) preserves the six dead zero stores from the inlined CVector3 default constructors before emitting the two 12-byte struct copies, cleaning 24 bytes of stack arguments via ret 0x18.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CAuroraRaySegment {
public:
    CVector3 m_vOrigin;
    CVector3 m_vDirection;

    CAuroraRaySegment(CVector3 vOrigin, CVector3 vDirection);
};

CAuroraRaySegment::CAuroraRaySegment(CVector3 vOrigin, CVector3 vDirection) {
    m_vOrigin = vOrigin;
    m_vDirection = vDirection;
}
