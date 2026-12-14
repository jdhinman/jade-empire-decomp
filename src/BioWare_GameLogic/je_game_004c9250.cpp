// Function: je_game_004c9250
// Address:  0x004c9250 (467 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:27:58.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c9250
/*
 * Notes:
 * OnCreatureAnimEvent(void* pModel, const char* szAnimName, CNWSCreature* pCreature) is an animation event callback that handles combat dodge ("cddg") completion and "Evade" start events for a CNWSCreature. If pCreature is null, it returns immediately. When the creature is in state 0 (m_nState at +0x588) with combat flag 0x1b set (m_aFlags at +0x678) and szAnimName starts with "done" (_strnicmp length 4) and contains "cddg" at offset len-6 or len-7, it re-verifies the evade state, clears combat flag 0x1b (duration 2.0f), and if GetController() (vtable slot 10, +0x28) is non-null, clears flag 0x28 and queries g_pGameApp->m_pWorld->GetNavSystem()->CheckClearance(m_vPosition, 5.0f, &m_vFacing, 0, &vResult, 0, 1, 1, 0) (m_vPosition at +0x44, m_vFacing at +0x400). If clearance fails, it calls ApplyEvadeOffset(&vResult, 1). Independently, if szAnimName starts with "Evade" (length 5), it sets combat flag 0x1b (value 1, param 2, duration 2.0f) and, if m_pCombatData->m_nPendingEvade (+0x358 -> +0x330) is non-zero, calls GetController()->ResetEvade(0) when a controller exists and clears m_nPendingEvade.
 */

#include <string.h>

extern "C" int _strnicmp(const char* s1, const char* s2, size_t n);

struct Vector {
    float x;
    float y;
    float z;
};

class CNavSystem {
public:
    int CheckClearance(Vector vPos, float fRadius, Vector* pDir, int nArg4, Vector* pOutPos, int nArg6, int nArg7, int nArg8, int nArg9);
};

class CWorldManager {
public:
    CNavSystem* GetNavSystem();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CCreatureController {
public:
    void ResetEvade(int nMode);
};

struct CCombatData {
    unsigned char m_pad00[0x330];
    int m_nPendingEvade;
};

class CCreatureFlags {
public:
    int HasFlag(int nFlag);
};

class CNWSCreature {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual CCreatureController* GetController();

    unsigned char m_pad04[0x40];
    Vector m_vPosition;
    unsigned char m_pad50[0x308];
    CCombatData* m_pCombatData;
    unsigned char m_pad35c[0xa4];
    Vector m_vFacing;
    unsigned char m_pad40c[0x17c];
    int m_nState;
    unsigned char m_pad58c[0xec];
    CCreatureFlags m_aFlags;

    void SetCombatFlag(int nFlag, int bEnable, int nParam, float fDuration);
    void ApplyEvadeOffset(Vector* pOffset, int bFlag);
};

void OnCreatureAnimEvent(void* pModel, const char* szAnimName, CNWSCreature* pCreature) {
    if (!pCreature) {
        return;
    }
    if (pCreature->m_nState == 0 && pCreature->m_aFlags.HasFlag(0x1b)) {
        if (_strnicmp(szAnimName, "done", 4) == 0) {
            if (_strnicmp(szAnimName + strlen(szAnimName) - 6, "cddg", 4) == 0 ||
                _strnicmp(szAnimName + strlen(szAnimName) - 7, "cddg", 4) == 0) {
                if (pCreature->m_nState == 0 && pCreature->m_aFlags.HasFlag(0x1b)) {
                    pCreature->SetCombatFlag(0x1b, 0, -1, 2.0f);
                    if (pCreature->GetController() != 0) {
                        pCreature->SetCombatFlag(0x28, 0, -1, 2.0f);
                        Vector vResult;
                        vResult.x = 0.0f;
                        vResult.y = 0.0f;
                        vResult.z = 0.0f;
                        CWorldManager* pWorld = g_pGameApp->m_pWorld;
                        if (!pWorld->GetNavSystem()->CheckClearance(
                                pCreature->m_vPosition, 5.0f, &pCreature->m_vFacing, 0, &vResult, 0, 1, 1, 0)) {
                            pCreature->ApplyEvadeOffset(&vResult, 1);
                        }
                    }
                }
            }
        }
    }
    if (_strnicmp(szAnimName, "Evade", 5) == 0) {
        pCreature->SetCombatFlag(0x1b, 1, 2, 2.0f);
        if (pCreature->m_pCombatData->m_nPendingEvade != 0) {
            if (pCreature->GetController() != 0) {
                pCreature->GetController()->ResetEvade(0);
            }
            pCreature->m_pCombatData->m_nPendingEvade = 0;
        }
    }
}
