// Function: je_game_00479f50
// Address:  0x00479f50 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:23:54.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479f50
/*
 * Notes:
 * CGameObject::SoundSource_PlayStyleSwitchSound (originally inline in c:\backup\bioware\jadepc\warriors\cgameobject.h, line 301 / 0x12D, in BioWare_GameLogic.cpp) dispatches a martial-arts style-switch sound request to the game object's attached CSoundSource component.
 * 
 * Class & vtable layout:
 * - CGameObject (__thiscall): virtual method GetSoundSource() at vtable offset +0x88 (slot index 34) returns CSoundSource*.
 * - g_pExoBase (ds:0x0076c588) -> m_pDebug (+0x08) -> CExoDebug::Assert(int nLine, const char* szFile, const char* szMessage) (0x006531f0, __thiscall).
 * - CSoundSource::PlayStyleSwitchSound(uint32_t nStyleId, uint32_t nReserved, int nPriority) (0x004e2cd0, __thiscall, 3 stack args).
 * 
 * Parameters & ABI:
 * - __thiscall (ECX = this, callee cleans 4 bytes via ret 0x4).
 * - nStyleId ([esp+0x8] after push esi): style or sound identifier forwarded to the sound source.
 * 
 * Algorithm & edge cases:
 * 1. Calls virtual GetSoundSource() (+0x88). If it returns null, triggers CExoDebug::Assert(0x12D, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::SoundSource_PlayStyleSwitchSound() ").
 * 2. Does not early-return on assertion failure; invokes GetSoundSource() a second time and forwards (nStyleId, 0, 10) to CSoundSource::PlayStyleSwitchSound.
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) preserves esi (this), pushes the three arguments (10, 0, nStyleId) right-to-left before invoking the second virtual GetSoundSource() call, moves EAX into ECX, and calls 0x004e2cd0.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CSoundSource {
public:
    void PlayStyleSwitchSound(uint32_t nStyleId, uint32_t nReserved, int nPriority);
};

class CGameObject {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual CSoundSource* GetSoundSource();

    void SoundSource_PlayStyleSwitchSound(uint32_t nStyleId);
};

void CGameObject::SoundSource_PlayStyleSwitchSound(uint32_t nStyleId) {
    if (GetSoundSource() == 0) {
        g_pExoBase->m_pDebug->Assert(
            0x12D,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::SoundSource_PlayStyleSwitchSound() ");
    }
    GetSoundSource()->PlayStyleSwitchSound(nStyleId, 0, 10);
}
