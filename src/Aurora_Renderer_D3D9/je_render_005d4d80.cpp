// Function: je_render_005d4d80
// Address:  0x005d4d80 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:10:28.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4d80
/*
 * Notes:
 * Subsystem & Role:
 * Renderer material/lighting parameter equality operator CMaterialParameters::operator== in Aurora_Renderer_D3D9.cpp. Compares two material parameter blocks for state-change caching / render-batch deduplication by performing short-circuiting equality checks across seven consecutive 3-component float vectors and one trailing 4-component float vector.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CMaterialParameters* containing:
 *   - +0x00, +0x0C, +0x18, +0x24, +0x30, +0x3C, +0x48: seven 12-byte Vector3 color/lighting parameter members compared via free __cdecl operator==(const Vector3&, const Vector3&) at 0x0061D410.
 *   - +0x54: one 16-byte Vector4 parameter member compared via free __cdecl operator==(const Vector4&, const Vector4&) at 0x0061D460.
 * - rhs ([esp+0x0C] after saves): const CMaterialParameters& right-hand operand.
 * 
 * Algorithm & Side Effects:
 * 1. Evaluates rhs.m_vColor0 == m_vColor0 through rhs.m_vColor6 == m_vColor6 sequentially, short-circuiting immediately to return false (xor al, al) on any mismatch.
 * 2. Evaluates rhs.m_vColor7 == m_vColor7 via the 4-component equality helper; returns true (mov al, 1) if all eight vector comparisons succeed, or false otherwise.
 * 
 * Compiler Codegen Notes:
 * Using explicit if (... && ...) { return true; } return false; instead of a direct return expression makes MSVC 7.1 emit the 8-bit mov al, 1 / xor al, al returns rather than 32-bit mov eax, 1 / xor eax, eax, matching all 74 instructions identically.
 */

#include "je_common.h"

extern bool __cdecl operator==(const Vector3& lhs, const Vector3& rhs);
extern bool __cdecl operator==(const Vector4& lhs, const Vector4& rhs);

class CMaterialParameters {
public:
    Vector3 m_vColor0;
    Vector3 m_vColor1;
    Vector3 m_vColor2;
    Vector3 m_vColor3;
    Vector3 m_vColor4;
    Vector3 m_vColor5;
    Vector3 m_vColor6;
    Vector4 m_vColor7;

    bool operator==(const CMaterialParameters& rhs) const;
};

bool CMaterialParameters::operator==(const CMaterialParameters& rhs) const {
    if ((rhs.m_vColor0 == m_vColor0)
        && (rhs.m_vColor1 == m_vColor1)
        && (rhs.m_vColor2 == m_vColor2)
        && (rhs.m_vColor3 == m_vColor3)
        && (rhs.m_vColor4 == m_vColor4)
        && (rhs.m_vColor5 == m_vColor5)
        && (rhs.m_vColor6 == m_vColor6)
        && (rhs.m_vColor7 == m_vColor7)) {
        return true;
    }
    return false;
}
