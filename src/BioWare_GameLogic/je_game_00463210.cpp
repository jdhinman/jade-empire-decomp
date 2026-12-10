// Function: je_game_00463210
// Address:  0x00463210 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:17:03.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00463210
/*
 * Notes:
 * Resets the camera orbit/tracking controller state structure (`CCameraOrbitState`) to its default baseline parameters, called during constructor initialization (`0x004633b0`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CCameraOrbitState*`): Camera/movement state object with vtable at `+0x00`.
 * - `+0x10` (`m_nStateA`), `+0x14` (`m_nStateB`), `+0x1C` (`m_nStateC`), `+0x20` (`m_nStateD`): Scalar tracking counters/flags cleared to zero.
 * - `+0x24` (`m_vOrigin`), `+0x84` (`m_vForward`), `+0x90` (`m_vUp`): Three 12-byte 3D vectors (`float x, y, z`) reset to `(0.0f, 0.0f, 0.0f)`.
 * - `+0x3C` (`m_fRangeLimit`): Maximum orbit/tracking distance or angle limit initialized to `540.0f` (`0x44070000`).
 * - `+0x9C` (`m_nFlagsA`), `+0xA0` (`m_nFlagsB`): Additional state flags cleared to zero.
 * 
 * Algorithm & Codegen Notes:
 * Assigning `m_nStateA = 0`, `m_nStateB = 0`, and `m_fRangeLimit = 540.0f` prior to the three `COrbitVec3(0.0f, 0.0f, 0.0f)` temporary assignments allows MSVC 7.1 `/O2` to CSE zero into `EAX`/`ESI` and propagate `ESI` directly into the three vector fields while scheduling the three 12-byte stack temporary zero stores around `m_fRangeLimit = 540.0f`. Modders adjusting default camera range or orbit limits can patch the `540.0f` constant stored at `[this+0x3C]`.
 */

#include "je_common.h"

struct COrbitVec3 {
    float x, y, z;
    inline COrbitVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CCameraOrbitState {
public:
    unsigned char m_pad00[0x10];
    int m_nStateA;
    int m_nStateB;
    unsigned char m_pad18[0x4];
    int m_nStateC;
    int m_nStateD;
    COrbitVec3 m_vOrigin;
    unsigned char m_pad30[0xc];
    float m_fRangeLimit;
    unsigned char m_pad40[0x44];
    COrbitVec3 m_vForward;
    COrbitVec3 m_vUp;
    int m_nFlagsA;
    int m_nFlagsB;

    void ResetState();
};

void CCameraOrbitState::ResetState() {
    m_nStateA = 0;
    m_nStateB = 0;
    m_fRangeLimit = 540.0f;
    m_vOrigin = COrbitVec3(0.0f, 0.0f, 0.0f);
    m_vForward = COrbitVec3(0.0f, 0.0f, 0.0f);
    m_vUp = COrbitVec3(0.0f, 0.0f, 0.0f);
    m_nFlagsB = 0;
    m_nFlagsA = 0;
    m_nStateC = 0;
    m_nStateD = 0;
}
