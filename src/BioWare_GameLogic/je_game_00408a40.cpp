// Function: je_game_00408a40
// Address:  0x00408a40 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:42:52.855Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408a40
/*
 * Notes:
 * Subsystem & Role:
 * BioWare_GameLogic.cpp (`c:\backup\bioware\jadepc\warriors\cgameobject.h`, line 302 / `0x12e`) — `CGameObject::SoundSource_PlaySoundSet(int nSoundSetEntry)`, a forwarding wrapper on `CGameObject` that asserts the object owns a valid `CSoundSource` component and delegates sound-set playback to it.
 * 
 * Parameters & Object Layout:
 * - `this` (ECX, `__thiscall`, cleans 4 bytes via `ret 0x4`): `CGameObject` instance.
 * - `nSoundSetEntry` (`[esp+0x8]` after `push esi`): Sound-set entry index passed to `CSoundSource::PlaySoundSet(int)`.
 * - `CGameObject` vtable slot 34 (`+0x88`): `virtual CSoundSource* GetSoundSource()`.
 * - `g_pExoBase` (`CExoBase*`): Global engine base singleton with `CExoDebug* m_pExoDebug` at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `GetSoundSource()` via vtable slot 34 (`+0x88`).
 * 2. If null, reports an assertion failure via `g_pExoBase->m_pExoDebug->Assert(0x12e, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::SoundSource_PlaySoundSet() Object does not have a sound source")`.
 * 3. Calls `GetSoundSource()->PlaySoundSet(nSoundSetEntry)` (invoking `GetSoundSource()` a second time and passing `nSoundSetEntry` to `CSoundSource::PlaySoundSet`).
 * 
 * Compiler Codegen Notes:
 * Because `GetSoundSource()->PlaySoundSet(nSoundSetEntry)` is written as a chained call rather than caching the pointer in a local, MSVC 7.1 loads `nSoundSetEntry` into EDX and pushes it onto the stack before the second virtual call to `GetSoundSource()`, then moves the returned pointer into ECX for `PlaySoundSet`.
 */

struct CExoDebug {
    void Assert(int nLine, const char* sFileName, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CSoundSource {
    void PlaySoundSet(int nSoundSetEntry);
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

    void SoundSource_PlaySoundSet(int nSoundSetEntry);
};

void CGameObject::SoundSource_PlaySoundSet(int nSoundSetEntry)
{
    if (!GetSoundSource()) {
        g_pExoBase->m_pExoDebug->Assert(
            0x12e,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::SoundSource_PlaySoundSet() Object does not have a sound source"
        );
    }
    GetSoundSource()->PlaySoundSet(nSoundSetEntry);
}
