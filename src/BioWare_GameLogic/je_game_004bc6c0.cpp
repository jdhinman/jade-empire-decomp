// Function: je_game_004bc6c0
// Address:  0x004bc6c0 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:36:18.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc6c0
/*
 * Notes:
 * CGameObject::PlayCombatSoundSet (BioWare_GameLogic.cpp, 0x004bc6c0) selects a combat sound-set ID based on active status effects on the object and dispatches it via the inlined `CGameObject::SoundSource_PlaySoundSet` helper (`cgameobject.h` line 0x12e).
 * 
 * Parameters & Key Struct Offsets:
 * - this (CGameObject*): virtual `GetSoundSource()` at vtable +0x88 returns `CSoundSource*`; embedded `CEffectList m_EffectList` at +0x678 provides `HasEffect(int)` (0x58b910).
 * - nSoundType (int, `[esp+0x10]` after `push ebx; push esi; push edi`): requested sound-set ID (specifically handles `4` and `0xd`).
 * - g_pErrorSystem (0x76c588): `m_pLogger` (+0x08) logs the assertion message if `GetSoundSource()` is null.
 * 
 * Algorithm & Side Effects:
 * Initializes `nSoundId = 0`. If `!m_EffectList.HasEffect(0x38)`, switches on `nSoundType`: for `case 4`, sets `nSoundId = 4` if `!m_EffectList.HasEffect(0x27)`; for `case 0xd`, sets `nSoundId = 0xd` if `!m_EffectList.HasEffect(0x27)`. Then calls inlined `SoundSource_PlaySoundSet(nSoundId)`, which asserts `GetSoundSource() != 0` at `cgameobject.h:0x12e` and invokes `GetSoundSource()->PlaySoundSet(nSoundId)` (0x4e35b0).
 * 
 * Compiler Codegen Notes:
 * Using direct `m_EffectList.HasEffect(...)` (without an explicit `CEffectList*` local declared before `nSoundId`) lets MSVC 7.1 (/O2) assign `ebx = nSoundId` and `edi = &m_EffectList`, while `switch (nSoundType)` emits `cmp eax, 4; je` followed by `cmp eax, 0xd; jne` with `case 0xd` before `case 4`, matching all 50 instructions byte-for-byte with `stack_delta == 0`.
 */

class CSoundSource {
public:
    void PlaySoundSet(int nSoundId);
};

class CAssertLogger {
public:
    void Log(int nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    char m_pad00[8];
    CAssertLogger* m_pLogger;
};

extern CErrorSystem* g_pErrorSystem;

class CEffectList {
public:
    int HasEffect(int nEffectId);
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21();
    virtual CSoundSource* GetSoundSource();

    void SoundSource_PlaySoundSet(int nSoundId) {
        if (GetSoundSource() == 0) {
            g_pErrorSystem->m_pLogger->Log(0x12e, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::SoundSource_PlaySoundSet() Object does not have a sound source");
        }
        GetSoundSource()->PlaySoundSet(nSoundId);
    }

    char m_pad04[0x674];
    CEffectList m_EffectList;

    void PlayCombatSoundSet(int nSoundType);
};

void CGameObject::PlayCombatSoundSet(int nSoundType)
{
    int nSoundId = 0;
    if (!m_EffectList.HasEffect(0x38)) {
        switch (nSoundType) {
        case 4:
            if (!m_EffectList.HasEffect(0x27)) {
                nSoundId = 4;
            }
            break;
        case 0xd:
            if (!m_EffectList.HasEffect(0x27)) {
                nSoundId = 0xd;
            }
            break;
        }
    }
    SoundSource_PlaySoundSet(nSoundId);
}
