// Function: je_ui_0043fec0
// Address:  0x0043fec0 (415 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:20:18.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043fec0
/*
 * Notes:
 * CCreatureAnimController::PlayAnimation dispatches an animation request to a creature's embedded animation player (`m_pCreature + 0x528`), validating model availability, transition/ready state resets, blend flags, and console-queued failure reporting.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CCreatureAnimController` (`+0x00` `CGameCreature* m_pCreature`, `+0x04..+0x10` four transition/state counters, `+0x14` `CAnimQueue m_animQueue`).
 * - Args (`ret 0x14`): `sAnimName` (`const char*`), `nPriority` (`int`), `nFlags` (`uint32_t`), `fSpeed` (`float`), `fBlendTime` (`float`).
 * - `m_pCreature`: vtable `+0xCC` returns `CVisualModel*`, `+0x528` embeds `CCreatureAnimPlayer` (`m_nState` at `+0x52C`).
 * 
 * Algorithm & Side Effects:
 * Returns 0 if `GetVisualModel()` is NULL. For non-empty animation names neither ending in `"tran"` nor starting with `"ready"`, clears the four state counters (`+0x04..+0x10`). If `fBlendTime != -1.0f` and `m_animQueue.GetCount() > 1`, sets flag `0x20`. Resets `m_animPlayer.m_nState`, checks `GetAnimManager(0xFF)->IsAnimationBlocked(sAnimName, 0, 0)`, and plays via a scoped 12-byte `CExoAnimString`. If flag `0x3E` is set and playback fails, logs `"Console queued animation failed to play. It probably doesn't exist."` and clears flag `0x3E`.
 * 
 * Compiler Codegen:
 * The named scoped `CExoAnimString` containing a 12-byte `char` buffer triggers MSVC 7.1's `/GS` stack cookie and SEH state `0 -> -1`, while the nested `if` structure shares the single `return 0` tail epilogue.
 */

#include <string.h>

extern "C" int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);
extern void __cdecl DisplayConsoleMessage(const char* sMessage, int nFlags, int nChannel, uint32_t nColorOrDuration);

class CExoAnimString {
public:
    char m_storage[12];

    CExoAnimString(const char* sText);
    ~CExoAnimString();
};

class CVisualAnimManager {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual int IsAnimationBlocked(const char* sAnimName, int nArg1, int nArg2);
};

class CVisualModel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CVisualAnimManager* GetAnimManager(int nLayer);
};

class CCreatureAnimPlayer {
public:
    uint32_t m_nField00;
    uint32_t m_nState;

    void ResetState() { m_nState = 0; }
    int PlayAnimation(const CExoAnimString& sAnimName, int nPriority, uint32_t nFlags, float fSpeed, float fBlendTime);
};

class CGameCreature {
public:
    uint8_t m_pad004[0x524];
    CCreatureAnimPlayer m_animPlayer;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CVisualModel* GetVisualModel();

    int HasAnimFlag(int nFlag);
    void SetAnimFlag(int nFlag, int bValue, int nParam, uint32_t nMask);
};

class CAnimQueue {
public:
    int GetCount();
};

class CCreatureAnimController {
public:
    CGameCreature* m_pCreature;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    CAnimQueue m_animQueue;

    int PlayAnimation(const char* sAnimName, int nPriority, uint32_t nFlags, float fSpeed, float fBlendTime);
};

int CCreatureAnimController::PlayAnimation(const char* sAnimName, int nPriority, uint32_t nFlags, float fSpeed, float fBlendTime) {
    if (m_pCreature->GetVisualModel() != 0) {
        if (sAnimName != 0 && strlen(sAnimName) != 0) {
            if (_strnicmp(sAnimName + strlen(sAnimName) - 4, "tran", 4) != 0 &&
                _strnicmp(sAnimName, "ready", 5) != 0) {
                m_nField08 = 0;
                m_nField10 = 0;
                m_nField0C = 0;
                m_nField04 = 0;
            }
        }

        if (fBlendTime != -1.0f && m_animQueue.GetCount() > 1) {
            nFlags |= 0x20;
        }

        m_pCreature->m_animPlayer.ResetState();
        if (sAnimName == 0 || m_pCreature->GetVisualModel()->GetAnimManager(0xff)->IsAnimationBlocked(sAnimName, 0, 0) == 0) {
            int bPlayed;
            {
                CExoAnimString strAnimName(sAnimName);
                bPlayed = m_pCreature->m_animPlayer.PlayAnimation(strAnimName, nPriority, nFlags, fSpeed, fBlendTime);
            }
            if (m_pCreature->HasAnimFlag(0x3e) != 0 && bPlayed == 0) {
                DisplayConsoleMessage("Console queued animation failed to play. It probably doesn't exist.", 0, 5, 0x40000000);
                m_pCreature->SetAnimFlag(0x3e, 0, -1, 0x40000000);
            }
            return bPlayed;
        }
    }
    return 0;
}
