// Function: je_render_005b6900
// Address:  0x005b6900 (288 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:46:44.146Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6900
/*
 * Notes:
 * ParseOrientationKeyRow parses an ASCII MDL orientation keyframe row containing either 5 floats (linear key: `time, ax, ay, az, angle`) or 13 floats (Bezier key: `time` plus three axis-angle quadruples) and converts each axis-angle quadruple in place to a quaternion `(x, y, z, w)`.
 * 
 * Parameters and struct layout:
 * - `sLine` (`const char*`, `[esp+0x4]`): ASCII keyframe text line.
 * - `pOut` (`SOrientationKeyRow*`, `[esp+0x8]`): output buffer holding `float m_fValues[13]` at `+0x00..+0x30` and `int32_t m_nCount` at `+0x34`.
 * - `CQuaternion`: 16-byte quaternion laid out as `(w, x, y, z)` (`FromAxisAngle` at `0x5c3010`).
 * 
 * Algorithm and side effects:
 * 1. Scans up to 13 floating-point values from `sLine` via `sscanf(sLine, "%f %f %f %f %f %f %f %f %f %f %f %f %f", ...)` (`0x6b29db`) and stores the parsed item count in `pOut->m_nCount`.
 * 2. Selects the conversion range `[1, 5)` if `nCount == 5`, `[1, 13)` if `nCount == 13`, or empty `[-1, -1)` otherwise.
 * 3. Loops `i` in steps of 4: copies `(m_fValues[i..i+2])` into function-local `static CVector3 s_vAxis` (`0x76f2d8`, guarded by `0x76f2e4`), invokes `q.FromAxisAngle(s_vAxis, m_fValues[i + 3])`, and writes `(q.x, q.y, q.z, q.w)` back into `m_fValues[i..i+3]`.
 * 
 * Compiler codegen notes:
 * - Declaring `static CVector3 s_vAxis` with a zero-initializing default constructor inside the loop emits MSVC 7.1's exact one-time static init guard (`test BYTE PTR ds:<guard>, bl; jne; or DWORD PTR ds:<guard>, ebx; ...`) and 16-byte stack frame for `CQuaternion q`.
 */

typedef signed int int32_t;

extern "C" int32_t __cdecl sscanf(const char* buffer, const char* format, ...);

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CQuaternion {
public:
    float w;
    float x;
    float y;
    float z;

    void FromAxisAngle(CVector3 vAxis, float fAngle);
};

struct SOrientationKeyRow {
    float m_fValues[13];
    int32_t m_nCount;
};

void __cdecl ParseOrientationKeyRow(const char* sLine, SOrientationKeyRow* pOut) {
    int32_t nCount = sscanf(
        sLine,
        "%f %f %f %f %f %f %f %f %f %f %f %f %f",
        &pOut->m_fValues[0], &pOut->m_fValues[1], &pOut->m_fValues[2], &pOut->m_fValues[3],
        &pOut->m_fValues[4], &pOut->m_fValues[5], &pOut->m_fValues[6], &pOut->m_fValues[7],
        &pOut->m_fValues[8], &pOut->m_fValues[9], &pOut->m_fValues[10], &pOut->m_fValues[11],
        &pOut->m_fValues[12]);

    pOut->m_nCount = nCount;

    int32_t nStart;
    int32_t nEnd;
    if (nCount == 5) {
        nStart = 1;
        nEnd = 5;
    } else if (nCount == 13) {
        nStart = 1;
        nEnd = 13;
    } else {
        nStart = -1;
        nEnd = -1;
    }

    for (int32_t i = nStart; i < nEnd; i += 4) {
        static CVector3 s_vAxis;
        s_vAxis.x = pOut->m_fValues[i];
        s_vAxis.y = pOut->m_fValues[i + 1];
        s_vAxis.z = pOut->m_fValues[i + 2];

        CQuaternion q;
        q.FromAxisAngle(s_vAxis, pOut->m_fValues[i + 3]);
        pOut->m_fValues[i] = q.x;
        pOut->m_fValues[i + 1] = q.y;
        pOut->m_fValues[i + 2] = q.z;
        pOut->m_fValues[i + 3] = q.w;
    }
}
