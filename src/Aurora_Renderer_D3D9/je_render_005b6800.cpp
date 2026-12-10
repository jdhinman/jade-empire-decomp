// Function: je_render_005b6800
// Address:  0x005b6800 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:03:52.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6800
/*
 * Notes:
 * ParseAxisAngleToQuat (0x005B6800) parses a whitespace-separated axis-angle text string (`"%f %f %f %f"`) into a unit quaternion, returning the identity quaternion when the parsed axis vector is zero.
 * 
 * Parameters (cdecl):
 * - szText ([esp+4]): const char* null-terminated string containing four floating-point numbers (`x y z angle`).
 * - pOutQuat ([esp+8]): CQuat4* output pointer receiving the resulting `(w, x, y, z)` quaternion.
 * 
 * Key Types & Callees:
 * - CAxisVec3: 12-byte `(float x, y, z)` vector with default constructor zero-initializing all three components.
 * - CQuat4: 16-byte `(float w, x, y, z)` quaternion with component constructor `CQuat4(float fw, float fx, float fy, float fz)` and axis-angle constructor `CQuat4(CAxisVec3 vAxis, float fAngle)` (0x005C3010).
 * - sscanf (0x006B29DB): parses `"%f %f %f %f"` into `&vAxis.x, &vAxis.y, &vAxis.z, &fAngle`.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs `vAxis = (0, 0, 0)` and invokes `sscanf(szText, "%f %f %f %f", &vAxis.x, &vAxis.y, &vAxis.z, &fAngle)`.
 * 2. Compares `vAxis.x == 0.0f && vAxis.y == 0.0f && vAxis.z == 0.0f` via x87 `fucompp; fnstsw ax; test ah, 0x44; jp`.
 * 3. If the axis is all zeros, writes the identity quaternion `CQuat4(1.0f, 0.0f, 0.0f, 0.0f)` to `*pOutQuat`; otherwise constructs `CQuat4(vAxis, fAngle)` and copies all four components into `*pOutQuat`.
 * 
 * Compiler Codegen Notes:
 * Declaring `CAxisVec3 vAxis;` with a zeroing default constructor before `float fAngle;` produces the exact 36-byte stack frame (`sub esp, 0x24`), zero-initializes `vAxis` after pushing the `sscanf` arguments, and places the temporary `CQuat4` results at `[esp+0x4..0x10]` and `[esp+0x14..0x20]`.
 */

#include "je_common.h"
#include <stdio.h>

struct CAxisVec3 {
    float x;
    float y;
    float z;

    CAxisVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuat4 {
    float w;
    float x;
    float y;
    float z;

    CQuat4(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
    CQuat4(CAxisVec3 vAxis, float fAngle);
};

void ParseAxisAngleToQuat(const char* szText, CQuat4* pOutQuat) {
    CAxisVec3 vAxis;
    float fAngle;

    sscanf(szText, "%f %f %f %f", &vAxis.x, &vAxis.y, &vAxis.z, &fAngle);
    if (vAxis.x == 0.0f && vAxis.y == 0.0f && vAxis.z == 0.0f) {
        *pOutQuat = CQuat4(1.0f, 0.0f, 0.0f, 0.0f);
    } else {
        *pOutQuat = CQuat4(vAxis, fAngle);
    }
}
