// Function: je_game_004e2680
// Address:  0x004e2680 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:37:11.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e2680
/*
 * Notes:
 * CGameObject::SoundObject_UpdateSoundSourcePosition() is a thin component-forwarding wrapper defined in cgameobject.h (line 296 / 0x128) in the BioWare Aurora/Odyssey game object subsystem.
 * 
 * Role & Algorithm:
 * - Accepts `this` (`CGameObject*`) in ECX via `__thiscall` with no stack arguments.
 * - Invokes the virtual accessor `AsSoundObject()` at vtable offset +0x88 (slot 34) to retrieve the object's `CSoundObjectData*` component.
 * - If the returned pointer is null, reports an assertion failure through `g_pExoBase->m_pExoDebug->Assert(0x128, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::SoundObject_UpdateSoundSourcePosition() Object does not have soundobject data")` (`g_pExoBase` at 0x76c588, `m_pExoDebug` at +0x8, `Assert` at 0x6531f0).
 * - Calls `AsSoundObject()` a second time and forwards directly to `CSoundObjectData::UpdateSoundSourcePosition()` (0x4e2930), which synchronizes the sound source's 3D world position with the owning game object's current position.
 * 
 * Edge Cases & Compiler Codegen:
 * - Calling `AsSoundObject()` twice is intentional in the original header macro/inline pattern: because `AsSoundObject()` is virtual, MSVC 7.1 cannot CSE the result across the branch, emitting two indirect vtable calls (`call [eax+0x88]` and `call [edx+0x88]`).
 * - When `AsSoundObject()` returns null and `Assert` returns (non-fatal debug log), dereferencing the null pointer in the tail call will fault in `UpdateSoundSourcePosition()`.
 * - Under `/O2 /Oy`, `esi` preserves `this`, and the final call to `UpdateSoundSourcePosition()` is tail-call optimized (`mov ecx, eax; pop esi; jmp`), keeping stack delta at 0.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CSoundObjectData {
public:
    void UpdateSoundSourcePosition();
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
    virtual CSoundObjectData* AsSoundObject();

    void SoundObject_UpdateSoundSourcePosition();
};

void CGameObject::SoundObject_UpdateSoundSourcePosition() {
    if (!AsSoundObject()) {
        g_pExoBase->m_pExoDebug->Assert(
            0x128,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::SoundObject_UpdateSoundSourcePosition() Object does not have soundobject data");
    }
    AsSoundObject()->UpdateSoundSourcePosition();
}
