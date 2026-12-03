// Function: je_anim_00455930
// Address:  0x00455930 (620 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:18.543Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00455930
/*
 * Notes:
 * CVectorInterpolator::sub_00455930 (Animation_Skeleton.cpp) evaluates and updates a time-based 3D vector interpolator and returns the updated Vector3 by hidden sret pointer (__thiscall with 4-byte callee stack cleanup, ret 0x4, local frame 0x40). Struct layout: +0x04 uint8_t m_nInterpType (0=linear, 1=quadratic ease-in t*t, 2=sqrt ease-out, 3=sine ease-in-out (sin(t*pi - pi/2)+1)*0.5), +0x08/+0x0c start day/ms, +0x10/+0x14 end day/ms, +0x1c uint32_t m_bFinished, +0x20 Vector3 m_vStart, +0x2c Vector3 m_vCurrent, +0x38 Vector3 m_vEnd. It queries CTimeManager at g_pEngine+0xd0 (m_nTicksPerDay at +0x38) via GetWorldTime and SubtractTime to compute normalized progress t = elapsedTicks / totalTicks using unsigned-to-float x87 conversion. Edge cases: if totalTicks == 0 or t >= 1.0f, t clamps to 1.0f and m_bFinished is set to 1; if m_nInterpType > 3, the default switch branch spills x87 st(0) across AssertLogger::Report (line 0x2d0) and reloads t. Including case 0: break; triggers MSVC 2003's 4-entry jump table threshold. Finally, it computes m_vCurrent = m_vStart + (m_vEnd - m_vStart) * t via by-value GetStart()/GetEnd() accessors, invokes OnValueUpdated(m_vCurrent), and copies m_vCurrent to the caller's sret buffer.
 */

#include "je_common.h"
#include <math.h>

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

struct CTimeManager {
    uint8_t pad00[0x38];
    uint32_t m_nTicksPerDay;

    void GetWorldTime(uint32_t *outDay, uint32_t *outMs);
    void SubtractTime(uint32_t dayA, uint32_t msA, uint32_t dayB, uint32_t msB, uint32_t *outDay, uint32_t *outMs);
};

struct CEngineApp {
    uint8_t pad00[0xd0];
    CTimeManager *m_pTimeMgr;
};

extern CEngineApp *g_pEngine;
extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];

class CVectorInterpolator {
public:
    uint32_t m_nHeader;
    uint8_t m_nInterpType;
    uint8_t m_pad05[3];
    uint32_t m_nStartDay;
    uint32_t m_nStartMs;
    uint32_t m_nEndDay;
    uint32_t m_nEndMs;
    uint32_t m_nField18;
    uint32_t m_bFinished;
    Vector3 m_vStart;
    Vector3 m_vCurrent;
    Vector3 m_vEnd;

    Vector3 GetStart() const { return m_vStart; }
    Vector3 GetEnd() const { return m_vEnd; }
    void OnValueUpdated(const Vector3 &val);

    Vector3 sub_00455930();
};

Vector3 CVectorInterpolator::sub_00455930() {
    Vector3 result = GetStart();

    uint32_t curDay, curMs;
    uint32_t elapsedDay, elapsedMs;
    uint32_t totalDay, totalMs;

    g_pEngine->m_pTimeMgr->GetWorldTime(&curDay, &curMs);
    g_pEngine->m_pTimeMgr->SubtractTime(curDay, curMs, m_nStartDay, m_nStartMs, &elapsedDay, &elapsedMs);
    g_pEngine->m_pTimeMgr->SubtractTime(m_nEndDay, m_nEndMs, m_nStartDay, m_nStartMs, &totalDay, &totalMs);

    uint32_t ticksPerDay = g_pEngine->m_pTimeMgr->m_nTicksPerDay;
    uint32_t totalTicks = totalDay * ticksPerDay + totalMs;
    float t;
    if (totalTicks == 0 || (t = (float)(elapsedDay * ticksPerDay + elapsedMs) / (float)totalTicks) >= 1.0f) {
        t = 1.0f;
        m_bFinished = 1;
    }

    switch (m_nInterpType) {
    case 0:
        break;
    case 1:
        t = t * t;
        break;
    case 2:
        t = (float)sqrt(t);
        break;
    case 3:
        t = (float)(sin(t * 3.1415927f - 1.5707964f) + 1.0f) * 0.5f;
        break;
    default:
        if (m_nInterpType > 3) {
            g_pAssertSystem->logger->Report(0x2d0, g_szAssertFile, g_szAssertExpr);
        }
        break;
    }

    result.x += (GetEnd().x - GetStart().x) * t;
    result.y += (GetEnd().y - GetStart().y) * t;
    result.z += (GetEnd().z - GetStart().z) * t;

    m_vCurrent = result;
    OnValueUpdated(m_vCurrent);
    return m_vCurrent;
}
