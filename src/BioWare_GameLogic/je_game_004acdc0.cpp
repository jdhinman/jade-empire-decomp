// Function: je_game_004acdc0
// Address:  0x004acdc0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:45:18.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004acdc0
/*
 * Notes:
 * CGameObject::SoundSource_SetSoundSet is a __thiscall sound-source wrapper method in BioWare_GameLogic.cpp (originally inline in cgameobject.h line 299 / 0x12b; 70 bytes, VA 0x004acdc0, taking uint32_t nSoundSetId with ret 0x4). It assigns a sound-set identifier to a game object's attached CSoundObjectData component after verifying the object supports sound-source data.
 * 
 * Execution flow and key offsets:
 * - Invokes virtual slot 34 (vtable offset +0x88, `GetSoundObjectData()`) on `this`.
 * - If the returned CSoundObjectData* is null, loads global `g_pExoBase` (0x0076c588), reads `CExoDebug* m_pExoDebug` at offset +0x08, and calls `CExoDebug::Assert` (0x006531f0) with line 0x12b (299), source path `"c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h"`, and message `"CGameObject::SoundSource_SetSoundSet() Object does not have soundobject data"`.
 * - Invokes `GetSoundObjectData()` a second time and forwards `nSoundSetId` to `CSoundObjectData::SetSoundSet(uint32_t)` (0x004e29c0). Note that in release builds if `Assert` continues on a null pointer, the second call will still dereference the null return value.
 * 
 * MSVC 7.1 (/O2) codegen: For `GetSoundObjectData()->SetSoundSet(nSoundSetId)`, MSVC evaluates the stack argument first (`mov edx, [esp+0x8]; push edx`) before dispatching the virtual `GetSoundObjectData()` call and moving EAX into ECX for `SetSoundSet`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CSoundObjectData {
public:
    void SetSoundSet(uint32_t nSoundSetId);
};

class CGameObject {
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual CSoundObjectData* GetSoundObjectData();

    void SoundSource_SetSoundSet(uint32_t nSoundSetId);
};

void CGameObject::SoundSource_SetSoundSet(uint32_t nSoundSetId) {
    if (!GetSoundObjectData()) {
        g_pExoBase->m_pExoDebug->Assert(
            0x12b,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::SoundSource_SetSoundSet() Object does not have soundobject data"
        );
    }

    GetSoundObjectData()->SetSoundSet(nSoundSetId);
}
