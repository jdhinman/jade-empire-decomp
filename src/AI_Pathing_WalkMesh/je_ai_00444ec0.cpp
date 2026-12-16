// Function: je_ai_00444ec0
// Address:  0x00444ec0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:41:10.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00444ec0
/*
 * Notes:
 * Subsystem & Purpose: SHitTrackSlot::Reset (sub_00444ec0, VA 0x00444ec0, 42 bytes) in AI_Pathing_WalkMesh.cpp resets a single 0x20-byte combat hit-tracking / melee collision slot (part of the 55-slot CHitTrackTable / CCombatCollisionSystem array used by je_ai_00444ef0, je_game_00446f70, and je_game_00447410) back to its empty/inactive state. It clears both attacker and target CObjectId handles to the global invalid object ID sentinel (g_oidInvalid), zeroes the attack ID, hit window, active flag, and processed flag, resets the style ID to -1 (0xFFFFFFFF), and restores the special/ready byte flag at +0x14 to 1.
 * 
 * Calling Convention & Register Mapping: __thiscall member function (this in ECX, 0 stack arguments, plain ret, void return). EAX loads g_oidInvalid for the first assignment (+0x00) and is then cleared via xor eax, eax to serve as the shared zero source for the four 32-bit zero stores (+0x08, +0x10, +0x18, +0x1C); EDX reloads g_oidInvalid for the second assignment (+0x04).
 * 
 * Struct Layout & Offsets (SHitTrackSlot, 0x20 bytes): +0x00 CObjectId m_oidAttacker (4B), +0x04 CObjectId m_oidTarget (4B), +0x08 uint32_t m_nAttackId (0), +0x0C int32_t m_nStyleId (-1), +0x10 uint32_t m_nHitWindow (0), +0x14 uint8_t m_bIsSpecial (1, followed by 3 bytes of natural alignment padding), +0x18 uint32_t m_bActive (0), and +0x1C uint32_t m_bProcessed (0).
 * 
 * Edge Cases & Modding Notes: No null check is performed on this; callers index directly into the fixed slot array. Because CObjectId::operator= writes m_nId via the same uint32_t type as g_oidInvalid, MSVC cannot assume this does not alias g_oidInvalid and reloads g_oidInvalid into EDX before writing +0x04. Modders extending SHitTrackSlot beyond 0x20 bytes must update the table stride in RegisterNpcHitTrack (0x444ef0) and UpdateCollisions (0x446f70) as well as this reset helper.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, plain scalar assignment (`m_oidAttacker = g_oidInvalid; m_oidTarget = g_oidInvalid;`) lets C2 schedule `xor eax, eax` ahead of `mov DWORD PTR [ecx+0x4], edx` to hide load latency (causing a 1-instruction transposition at insn 3). Giving CObjectId its authentic inline `CObjectId& operator=(const CObjectId& rhs) { m_nId = rhs.m_nId; return *this; }` keeps `mov DWORD PTR [ecx+0x4], edx` strictly before `xor eax, eax`, producing a 12/12 instruction, 100% byte-identical full-TU match.
 */

struct CObjectId {
    uint32_t m_nId;
    inline CObjectId& operator=(const CObjectId& rhs) { m_nId = rhs.m_nId; return *this; }
};

extern CObjectId g_oidInvalid;

struct SHitTrackSlot {
    CObjectId m_oidAttacker;
    CObjectId m_oidTarget;
    uint32_t m_nAttackId;
    int32_t m_nStyleId;
    uint32_t m_nHitWindow;
    uint8_t m_bIsSpecial;
    uint32_t m_bActive;
    uint32_t m_bProcessed;

    void Reset();
};

void SHitTrackSlot::Reset() {
    m_oidAttacker = g_oidInvalid;
    m_oidTarget = g_oidInvalid;
    m_nAttackId = 0;
    m_nStyleId = -1;
    m_nHitWindow = 0;
    m_bIsSpecial = 1;
    m_bActive = 0;
    m_bProcessed = 0;
}
