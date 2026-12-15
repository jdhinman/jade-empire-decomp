// Function: je_game_00444b10
// Address:  0x00444b10 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:30:45.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444b10
/*
 * Notes:
 * Role & Subsystem:
 * Wrapper method CGameObject::SoundSource_PlayOneShotCue (originally defined inline in c:\backup\bioware\jadepc\warriors\cgameobject.h at line 298, emitted in BioWare_GameLogic.cpp). Plays a one-shot audio cue on a game object's attached CSoundSource component, asserting in debug/release-assert builds that the object actually owns sound object data.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CGameObject* with virtual method table containing GetSoundSource() at vtable offset +0x88 (slot index 34).
 * - nCueId ([ESP+0x04], int): identifier/pointer of the one-shot sound cue passed through to CSoundSource::PlayOneShotCue.
 * - nFlags ([ESP+0x08], int): playback parameter/flags passed through to CSoundSource::PlayOneShotCue.
 * - Global g_pExoBase (0x76c588): pointer to CExoBase, with m_pExoDebug (CExoDebug*) at offset +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes the virtual method GetSoundSource() via `[this->vtable + 0x88]`.
 * 2. If GetSoundSource() returns NULL, invokes `g_pExoBase->m_pExoDebug->Assert(298, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::SoundSource_PlayOneShotCue() Object does not have soundobject data")` (0x6531f0).
 * 3. Calls GetSoundSource() a second time and forwards (nCueId, nFlags) to `CSoundSource::PlayOneShotCue` (0x6772c0), returning its result in EAX.
 * 
 * Edge Cases & Codegen Details:
 * - If GetSoundSource() returns NULL and Assert returns rather than aborting, the subsequent call to PlayOneShotCue receives a NULL `this` pointer in ECX.
 * - Compiled with MSVC 7.1 (/O2): uses __thiscall (ret 0x8), saves ESI for `this`, and evaluates the arguments for PlayOneShotCue right-to-left (`push edx`, `push eax`) prior to the second virtual call to `GetSoundSource()` before transferring EAX to ECX.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    void* m_pExoAliasList;
    void* m_pExoResMan;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CSoundSource {
public:
    int PlayOneShotCue(int nCueId, int nFlags);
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

    int SoundSource_PlayOneShotCue(int nCueId, int nFlags);
};

int CGameObject::SoundSource_PlayOneShotCue(int nCueId, int nFlags) {
    if (!GetSoundSource()) {
        g_pExoBase->m_pExoDebug->Assert(
            298,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::SoundSource_PlayOneShotCue() Object does not have soundobject data"
        );
    }
    return GetSoundSource()->PlayOneShotCue(nCueId, nFlags);
}
