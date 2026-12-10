// Function: je_ai_00445490
// Address:  0x00445490 (744 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:53:56.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00445490
/*
 * Notes:
 * PlayCombatHitSound (0x00445490, __cdecl) resolves and plays the combat hit or block/parry one-shot audio cue on a victim creature, plus an occasional attacker voice event on blocked strikes.
 * 
 * Parameters & Key Offsets:
 * - pVictim (CCreature*): struck creature; vtable+0x28 AsPlayer(), vtable+0x11C GetCombatStyle(), HasStateFlag(0x11) checks block/parry state, GetAppearanceId() returns row index for table 3.
 * - pAttacker (CCreature*): attacking creature; when bAllowTaunt is nonzero and pAttacker->AsPlayer() is non-null on a blocked strike, rolls rand() * (1.0f / 32767.0f) <= 0.1f (10% chance) to trigger voice event 0x1B.
 * - nAttackStyle, nAttackMove (int): indices into CCombatSoundManager (g_pAppManager+0xAC) LookupHitSoundRow.
 * - bAllowTaunt (int): enables the 10% attacker voice trigger on blocked hits.
 * 
 * Algorithm & Side Effects:
 * First checks if pVictim is player-controlled and using special styles 0x2A..0x2D, setting sOverrideSound to "hams", "cb_hit_lmetal_wood", "cb_hit_smetal_gen", or "cb_hit_wood_wood".
 * - Unblocked branch (!HasStateFlag(0x11)): acquires audio throttle slot 4 (g_pAudioSystem+0x468). Looks up the hit-sound row via LookupHitSoundRow(nAttackStyle, nAttackMove) and queries 2DA table 3 ("HitSoundType") for pVictim->GetAppearanceId() (defaulting to 1 on failure). If sOverrideSound is non-empty, plays it via SoundSource_PlayOneShotCue(&sOverrideSound, -1); otherwise fetches column (nHitSoundType + 1) from 2DA table 0x2D's C2DAGrid subobject (+0x1C) and plays sSoundName. Releases throttle slot 4.
 * - Blocked branch (HasStateFlag(0x11)): runs the 10% attacker taunt check, acquires throttle slot 4, reads index 1 from CCombatSoundData::m_aBlockRows (+0x4C, a std::vector<int, CAuroraAllocator<int>> with an 8-byte allocator placing _Myfirst at +0x08), looks up row (m_aBlockRows[1], pVictim->GetCombatStyle()), fetches "sound" from 2DA table 0x2E, plays sSoundName, and releases slot 4.
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7 /EHsc with four SEH unwind states for local CExoStrings and implicit "HitSoundType"/"sound" temporaries, multiple inheritance placing C2DAGrid at +0x1C on C2DATable, and shrink-wrapped push ebx/pop ebx around the sete bl lookup guard.
 */

#include <vector>

template <typename T>
struct CAuroraAllocator : std::allocator<T> {
    int m_nPoolId;
    int m_nAllocTag;
    template <typename U> struct rebind { typedef CAuroraAllocator<U> other; };
    CAuroraAllocator() {}
    template <typename U> CAuroraAllocator(const CAuroraAllocator<U>&) {}
};
extern "C" int rand();

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    ~CExoString();
    CExoString& operator=(const char* pText);
    int GetLength() const;
};

struct CPlayerController {
    void TriggerVoiceEvent(int nEventId);
};

struct CCreature {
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
    virtual CPlayerController* AsPlayer(); // 0x28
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
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual int GetCombatStyle(); // 0x11C

    int HasStateFlag(int nFlag);
    int GetAppearanceId();
    void SoundSource_PlayOneShotCue(const CExoString& sCue, int nParam);
};

struct C2DAGrid {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual int GetStringEntry(int nRow, int nCol, CExoString* pOut); // 0x0C
};

struct C2DABase {
    virtual void VBase00();
    int m_pad04[6]; // 0x04..0x1B
};
struct C2DATable : C2DABase, C2DAGrid {
    using C2DAGrid::GetStringEntry;

    int GetIntEntry(int nRow, const CExoString& sCol, int* pOut);
    int GetStringEntry(int nRow, const CExoString& sCol, CExoString* pOut);
};

struct C2DAManager {
    C2DATable* GetTable(int nIndex);
};

struct CRulesManager {
    C2DAManager* m_p2DAManager;
    C2DAManager* Get2DAManager() { return m_p2DAManager; }
};

struct CSoundThrottle {
    int AcquireSlot(int nCategory, CCreature* pCreature);
    void ReleaseSlot(int nCategory);
};

struct CAudioSystem {
    int m_pad00[282];              // 0x000..0x467
    CSoundThrottle m_SoundThrottle; // 0x468
};

struct CIntArrayList {
    int m_nNum;
    int m_nAllocated;
    int* m_pElements;
};

struct CCombatSoundData {
    int m_pad00[19];            // 0x00..0x4B
    std::vector<int, CAuroraAllocator<int> > m_aBlockRows; // 0x4C (_Myfirst at +0x54!)
};

struct CCombatSoundManager {
    int m_pad00[3];           // 0x00..0x0B
    CCombatSoundData* m_pData; // 0x0C

    int LookupHitSoundRow(int nRow, int nCol);
};

struct CAppManager {
    CCombatSoundManager* GetCombatSound() { return m_pCombatSound; }
    int m_pad00[43];                     // 0x00..0xAB
    CCombatSoundManager* m_pCombatSound; // 0xAC
};

extern CAppManager* g_pAppManager;
extern CRulesManager* g_pRulesManager;
extern CAudioSystem* g_pAudioSystem;

void PlayCombatHitSound(CCreature* pVictim, CCreature* pAttacker, int nAttackStyle, int nAttackMove, int bAllowTaunt)
{
    CExoString sSoundName;
    int nHitSoundType = 0;
    CExoString sOverrideSound;

    if (pVictim->AsPlayer() && pVictim->GetCombatStyle() == 0x2a) {
        sOverrideSound = "hams";
    } else if (pVictim->AsPlayer() && pVictim->GetCombatStyle() == 0x2b) {
        sOverrideSound = "cb_hit_lmetal_wood";
    } else if (pVictim->AsPlayer() && pVictim->GetCombatStyle() == 0x2c) {
        sOverrideSound = "cb_hit_smetal_gen";
    } else if (pVictim->AsPlayer() && pVictim->GetCombatStyle() == 0x2d) {
        sOverrideSound = "cb_hit_wood_wood";
    }

    if (!pVictim->HasStateFlag(0x11)) {
        if (g_pAudioSystem->m_SoundThrottle.AcquireSlot(4, pVictim)) {
            int nSoundRow = g_pAppManager->GetCombatSound()->LookupHitSoundRow(nAttackStyle, nAttackMove);
            if (!g_pRulesManager->Get2DAManager()->GetTable(3)->GetIntEntry(
                    pVictim->GetAppearanceId(), "HitSoundType", &nHitSoundType)) {
                nHitSoundType = 1;
            }

            if (sOverrideSound.GetLength() != 0) {
                pVictim->SoundSource_PlayOneShotCue(sOverrideSound, -1);
            } else {
                C2DATable* pHitTable = g_pRulesManager->Get2DAManager()->GetTable(0x2d);
                if (pHitTable->GetStringEntry(nSoundRow, nHitSoundType + 1, &sSoundName)) {
                    pVictim->SoundSource_PlayOneShotCue(sSoundName, -1);
                }
            }

            g_pAudioSystem->m_SoundThrottle.ReleaseSlot(4);
        }
    } else {
        if (bAllowTaunt != 0 && pAttacker->AsPlayer()) {
            if ((float)rand() * (1.0f / 32767.0f) <= 0.1f) {
                pAttacker->AsPlayer()->TriggerVoiceEvent(0x1b);
            }
        }

        if (g_pAudioSystem->m_SoundThrottle.AcquireSlot(4, pVictim)) {
            CCombatSoundManager* pMgr = g_pAppManager->GetCombatSound();
            int nBlockRow = pMgr->m_pData->m_aBlockRows[1];
            int nRow = pMgr->LookupHitSoundRow(nBlockRow, pVictim->GetCombatStyle());
            if (g_pRulesManager->Get2DAManager()->GetTable(0x2e)->GetStringEntry(
                    nRow, "sound", &sSoundName)) {
                pVictim->SoundSource_PlayOneShotCue(sSoundName, -1);
            }

            g_pAudioSystem->m_SoundThrottle.ReleaseSlot(4);
        }
    }
}
