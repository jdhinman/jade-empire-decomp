// Function: je_game_004b84a0
// Address:  0x004b84a0 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:09:47.754Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b84a0
/*
 * Notes:
 * CCreature::PlayPeriodicSoundSet (0x004b84a0, 171 bytes, __thiscall, 0 stack args) alternates between playing a creature's primary sound-set entry (1) while a per-creature countdown is positive and playing a secondary sound-set entry (2) when the countdown expires, resetting the countdown to an odd random value in {15, 17, 19, 21, 23}.
 * 
 * Object layout & callees:
 * - CGameObject: vtable slot 34 (+0x88) virtual CSoundSource* GetSoundSource(); inline helper SoundSource_PlaySoundSet(int) asserts at "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h" line 0x12E (302) if GetSoundSource() returns NULL, then calls CSoundSource::PlaySoundSet(int) (0x004e35b0).
 * - CCreature (inherits CGameObject): int m_nSoundSetCounter at +0x720.
 * - CRT helper: rand() (0x006b2cc3).
 * 
 * Algorithm & side effects:
 * 1. If m_nSoundSetCounter > 0, decrements m_nSoundSetCounter by 1 and calls SoundSource_PlaySoundSet(1).
 * 2. Otherwise computes m_nSoundSetCounter = (rand() % 5) * 2 + 15 and calls SoundSource_PlaySoundSet(2).
 * 
 * Compiler codegen:
 * - MSVC 7.1 lowers `(rand() % 5) * 2 + 15` to `cdq; mov ecx, 5; idiv ecx; lea edx, [edx+edx*1+0xf]` and inlines SoundSource_PlaySoundSet (including its cgameobject.h:302 assertion and double virtual dispatch to GetSoundSource) across both branches with tail-duplicated epilogues.
 */

#include "je_common.h"

extern "C" int rand();

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CSoundSource {
    void PlaySoundSet(int nEntryID);
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33();
    virtual CSoundSource* GetSoundSource(); // +0x88 (slot 34)

    void SoundSource_PlaySoundSet(int nEntryID) {
        if (GetSoundSource() == 0) {
            g_pExoBase->m_pDebug->Assert(
                0x12E,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::SoundSource_PlaySoundSet() Object does not have a sound source!");
        }
        GetSoundSource()->PlaySoundSet(nEntryID);
    }
};

struct CCreature : CGameObject {
    uint8_t m_pad04[0x71C];
    int m_nSoundSetCounter; // +0x720

    void PlayPeriodicSoundSet();
};

void CCreature::PlayPeriodicSoundSet() {
    if (m_nSoundSetCounter > 0) {
        --m_nSoundSetCounter;
        SoundSource_PlaySoundSet(1);
    } else {
        m_nSoundSetCounter = (rand() % 5) * 2 + 15;
        SoundSource_PlaySoundSet(2);
    }
}
