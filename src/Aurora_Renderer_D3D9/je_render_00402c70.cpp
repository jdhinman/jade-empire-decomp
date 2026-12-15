// Function: je_render_00402c70
// Address:  0x00402c70 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:35:29.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402c70
/*
 * Notes:
 * Subsystem & Role:
 * Aurora 3D math vector predicate in Aurora_Renderer_D3D9.cpp (CVector3::IsZero). Called by both gameplay and renderer code (4 direct callers across game logic and D3D9 rendering) to test whether a 3D float vector is identically zero.
 * 
 * Parameters & Struct Layout:
 * __thiscall const member function taking no stack arguments (plain ret, this in ECX). Reads three contiguous 32-bit IEEE-754 floats from the CVector3 instance:
 * - +0x0: float x
 * - +0x4: float y
 * - +0x8: float z
 * 
 * Algorithm & Side Effects:
 * Pure read-only predicate with no side effects or memory writes:
 * 1. Compares x == 0.0f; short-circuits to return 0 if not equal (or NaN).
 * 2. Compares y == 0.0f; short-circuits to return 0 if not equal (or NaN).
 * 3. Compares z == 0.0f; returns 1 if equal, otherwise returns 0.
 * 
 * Edge Cases & Codegen Notes:
 * Uses IEEE-754 unordered floating-point comparison (fucompp; fnstsw ax; test ah, 0x44; jp), so both +0.0f and -0.0f evaluate equal to 0.0f while any NaN component returns 0. MSVC 7.1 (/O2) reloads the 0.0f float constant via fld DWORD PTR ds:<addr> for each of the three short-circuit comparisons, matching all 22 instructions and 62 bytes identically.
 */

#include "je_common.h"

class CVector3 {
public:
    float x;
    float y;
    float z;

    int IsZero() const;
};

int CVector3::IsZero() const {
    if (x == 0.0f && y == 0.0f && z == 0.0f) {
        return 1;
    }
    return 0;
}
