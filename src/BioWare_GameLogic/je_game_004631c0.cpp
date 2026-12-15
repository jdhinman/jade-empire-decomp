// Function: je_game_004631c0
// Address:  0x004631c0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:18:02.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004631c0
/*
 * Notes:
 * Role & Subsystem:
 * CreateAuroraSegment is a 3D geometry helper in BioWare_GameLogic.cpp that constructs and returns a 24-byte pair of 3D vectors (CAuroraSegment, holding two CAuroraVec3 members m_vFirst and m_vSecond) by value from a const-reference second vector and a by-value first vector.
 * 
 * Parameters & Layout:
 * - __cdecl free function with hidden 24-byte struct return pointer (sret):
 *   - Hidden sret ([esp+0x04], returned in EAX): CAuroraSegment* destination buffer.
 *     - +0x00..+0x08: CAuroraVec3 m_vFirst (float x, y, z)
 *     - +0x0C..+0x14: CAuroraVec3 m_vSecond (float x, y, z)
 *   - vSecond ([esp+0x08]): const CAuroraVec3& source vector copied into m_vSecond (+0x0C..+0x14).
 *   - vFirst ([esp+0x0C..+0x14]): 12-byte CAuroraVec3 passed by value and copied into m_vFirst (+0x00..+0x08).
 * 
 * Algorithm & Side Effects:
 * Constructs CAuroraSegment(vFirst, vSecond) directly in the caller-supplied sret buffer, default-initializing both CAuroraVec3 members to (0.0f, 0.0f, 0.0f) and then assigning m_vFirst = vFirst and m_vSecond = vSecond, returning the sret pointer in EAX.
 * 
 * Compiler Codegen Notes:
 * Because CAuroraSegment's constructor takes vSecond by value and default-initializes both CAuroraVec3 members before assigning them in the body, MSVC 7.1 (/O2) first loads vSecond's three dwords into ECX/EDX/ESI, zeroes all six dwords of the sret buffer via xor edi, edi + six integer stores (treating 0.0f as 32-bit integer zero), copies vFirst via EDI into [edi+0..+8], and finally stores ECX/EDX/ESI into [eax+0xC..+0x14] with pop edi interleaved.
 */

#include "je_common.h"

struct CAuroraVec3 {
    float x, y, z;
    CAuroraVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CAuroraSegment {
    CAuroraVec3 m_vFirst;
    CAuroraVec3 m_vSecond;

    CAuroraSegment(const CAuroraVec3& vFirst, CAuroraVec3 vSecond)
        : m_vFirst(), m_vSecond()
    {
        m_vFirst = vFirst;
        m_vSecond = vSecond;
    }
};

CAuroraSegment __cdecl CreateAuroraSegment(const CAuroraVec3& vSecond, CAuroraVec3 vFirst) {
    return CAuroraSegment(vFirst, vSecond);
}
