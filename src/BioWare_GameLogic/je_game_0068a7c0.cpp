// Function: je_game_0068a7c0
// Address:  0x0068a7c0 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:41:11.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a7c0
/*
 * Notes:
 * CMGKamikaze::Spawn (0x0068a7c0, 157 bytes, mgenemy.cpp) spawns a Kamikaze enemy entity in the Flyer minigame, validating non-zero movement speed, delegating base initialization to CMGEnemy::SpawnBase, and initializing Kamikaze-specific flight parameters.
 * 
 * Parameters & Key Fields:
 * - this (CMGKamikaze*): Flyer minigame Kamikaze enemy inheriting from CMGEnemy:
 *   - m_nParam150 (+0x150, int): Initialized from nParam4.
 *   - m_nState154 (+0x154, int): Cleared to 0.
 *   - m_nParam158 (+0x158, int): Initialized from nParam5.
 *   - m_nState15C (+0x15c, int) and m_nState160 (+0x160, int): Cleared to 0.
 *   - m_fAngularRate (+0x164, float): Set to fTurnRate * PI (3.1415927f).
 * - nParam0..nParam6 (7 args, ret 0x1c): Spawn parameters including fSpeed and fTurnRate.
 * - g_pExoBase (0x0076c588): Provides m_pDebugLog (+0x08) for logging the zero-speed assertion at mgenemy.cpp line 539 (0x21b).
 * 
 * Algorithm & Side Effects:
 * 1. Checks fSpeed == 0.0f via fucompp / fnstsw ax / test ah, 0x44; jp; if zero, logs a diagnostic message via CDebugLog::LogAssert (0x005a3290).
 * 2. Calls CMGEnemy::SpawnBase(nParam0, nParam1, fSpeed, fTurnRate, nParam6) (0x0068a4b0).
 * 3. If base spawn succeeds, initializes the Kamikaze fields (+0x150..+0x164) and returns 1; otherwise returns 0.
 * 
 * Compiler & Codegen Notes:
 * - Saves only esi (this) with zero local stack frame and interleaves the x87 fmul/fstp with the integer field stores.
 */

#include "je_common.h"

class CDebugLog {
public:
    void LogAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CDebugLog* m_pDebugLog;
};

extern CExoBase* g_pExoBase;

class CMGEnemy {
public:
    int SpawnBase(int nParam0, int nParam1, float fSpeed, float fTurnRate, int nParam6);
};

class CMGKamikaze : public CMGEnemy {
public:
    unsigned char m_pad00[0x150];
    int m_nParam150;
    int m_nState154;
    int m_nParam158;
    int m_nState15C;
    int m_nState160;
    float m_fAngularRate;

    int Spawn(int nParam0, int nParam1, float fSpeed, float fTurnRate, int nParam4, int nParam5, int nParam6);
};

int CMGKamikaze::Spawn(int nParam0, int nParam1, float fSpeed, float fTurnRate, int nParam4, int nParam5, int nParam6) {
    if (fSpeed == 0.0f) {
        g_pExoBase->m_pDebugLog->LogAssert(0x21b, ".\\mgenemy.cpp", "CMGKamikaze::Spawn(): Kamikaze with 0 speed.");
    }
    if (SpawnBase(nParam0, nParam1, fSpeed, fTurnRate, nParam6) != 0) {
        m_nParam158 = nParam5;
        m_nState154 = 0;
        m_fAngularRate = fTurnRate * 3.1415927f;
        m_nState15C = 0;
        m_nState160 = 0;
        m_nParam150 = nParam4;
        return 1;
    }
    return 0;
}
