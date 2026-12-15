// Function: je_crt_004798e0
// Address:  0x004798e0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:10:00.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004798e0
/*
 * Notes:
 * Role & Subsystem:
 * SSpatialPoseKey::operator== (VA 0x004798e0, 67 bytes) is a __thiscall equality comparator in Engine_Runtime_CRT.cpp that compares two 28-byte spatial pose/state records (each containing two 12-byte 3D vectors and a 32-bit state word) for equality. Its primary caller is 0x0047a910.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): pointer to the left-hand `SSpatialPoseKey`:
 *   - `+0x00`: `Vector3 m_vPosition` (12 bytes)
 *   - `+0x0C`: `Vector3 m_vDirection` (12 bytes)
 *   - `+0x18`: `int m_nStateFlags` (4 bytes)
 * - `other` ([esp+0x4], callee-cleaned via `ret 0x4`): `const SSpatialPoseKey&` right-hand operand.
 * 
 * Algorithm & Side Effects:
 * - Calls cdecl `CompareVector3(&m_vPosition, &other.m_vPosition)` (VA 0x005c2930, `add esp, 8`). Short-circuits to return 0 if unequal.
 * - Calls `CompareVector3(&m_vDirection, &other.m_vDirection)` (VA 0x005c2930). Short-circuits to return 0 if unequal.
 * - Compares `m_nStateFlags == other.m_nStateFlags` (`cmp edx, [edi+0x18]`). Returns 1 if all three match, or 0 otherwise.
 * 
 * Compiler Codegen:
 * Combining all three predicates into a single `if (A && B && C) return 1; return 0;` causes MSVC 7.1 `/O2` to direct all three failure branches to a single shared `pop edi; xor eax, eax; pop esi; ret 0x4` epilogue instead of emitting inline early returns or `sete al`.
 */

#include "je_common.h"

extern "C" int CompareVector3(const Vector3* pLhs, const Vector3* pRhs);

struct SSpatialPoseKey
{
    Vector3 m_vPosition;
    Vector3 m_vDirection;
    int m_nStateFlags;

    int operator==(const SSpatialPoseKey& other) const;
};

int SSpatialPoseKey::operator==(const SSpatialPoseKey& other) const
{
    if (CompareVector3(&m_vPosition, &other.m_vPosition) &&
        CompareVector3(&m_vDirection, &other.m_vDirection) &&
        m_nStateFlags == other.m_nStateFlags)
    {
        return 1;
    }

    return 0;
}
