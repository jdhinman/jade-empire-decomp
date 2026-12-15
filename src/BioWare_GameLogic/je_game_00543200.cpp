// Function: je_game_00543200
// Address:  0x00543200 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:26:58.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543200
/*
 * Notes:
 * Role & Subsystem:
 * CGameObject::SoundSource_PlayStyleSwitchSound is an inline/header-defined audio forwarding wrapper on CGameObject (c:\backup\bioware\jadepc\warriors\cgameobject.h, line 300) compiled into BioWare_GameLogic.cpp. It validates that the game object has an attached CSoundSource and triggers the combat style-switch sound effect.
 * 
 * Parameters & Layout:
 * - this (ECX): CGameObject* (__thiscall, callee-cleaned 4 bytes).
 *   - Vtable slot 34 (offset +0x88): virtual CSoundSource* GetSoundSource().
 * - nStyleId ([esp+0x4]): int combat style identifier forwarded to CSoundSource::PlayStyleSwitchSound.
 * - g_pExoBase (global pointer): holds CExoDebug* m_pDebug at offset +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Calls this->GetSoundSource(); if NULL, logs/triggers an assertion failure via g_pExoBase->m_pDebug->Assert(300, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::SoundSource_PlayStyleSwitchSound() ").
 * 2. Re-fetches this->GetSoundSource() and calls PlayStyleSwitchSound(nStyleId, 1, 10) on the returned CSoundSource*.
 * 
 * Compiler Codegen Notes:
 * Writing GetSoundSource()->PlayStyleSwitchSound(nStyleId, 1, 10) directly causes MSVC 7.1 (/O2) to push the three stack arguments (0xA, 0x1, nStyleId) before executing the second virtual call DWORD PTR [eax+0x88], then move EAX into ECX for the direct __thiscall to CSoundSource::PlayStyleSwitchSound.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    unsigned char m_pad000[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CSoundSource {
public:
    void PlayStyleSwitchSound(int nStyleId, int bParam1, int nPriority);
};

class CGameObject {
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
    virtual CSoundSource* GetSoundSource();

    void SoundSource_PlayStyleSwitchSound(int nStyleId);
};

void CGameObject::SoundSource_PlayStyleSwitchSound(int nStyleId) {
    if (!GetSoundSource()) {
        g_pExoBase->m_pDebug->Assert(
            300,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::SoundSource_PlayStyleSwitchSound() ");
    }
    GetSoundSource()->PlayStyleSwitchSound(nStyleId, 1, 10);
}
