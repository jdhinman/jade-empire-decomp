// Function: je_game_0046f050
// Address:  0x0046f050 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:21:47.330Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f050
/*
 * Notes:
 * CGameObject::VisualEffect_Create (VA 0x0046f050, 110 bytes, BioWare_GameLogic.cpp) is a convenience wrapper on `CGameObject` that validates the object owns a visual effect manager and forwards creation parameters to `CVisualEffectManager::CreateVisualEffect`.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CGameObject` instance with virtual `GetVisualEffectManager()` at vtable +0x84.
 * - `a1..a9` (stack +0x04..+0x24, `ret 0x24`): Nine 32-bit visual effect creation parameters (effect ID, target/source hooks, duration, scale, flags, etc.) forwarded verbatim.
 * - `g_pExoBase->m_pExoDebug` (+0x08): Assertion logger invoked if `GetVisualEffectManager()` returns null.
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual `GetVisualEffectManager()` (vtable +0x84). If null, triggers `CExoDebug::Assert(0x133, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::VisualEffect_Create() Object does not have a visual effect manager")` (0x6531f0).
 * 2. Calls virtual `GetVisualEffectManager()` a second time and delegates all nine arguments to `CVisualEffectManager::CreateVisualEffect` (0x4e3db0), returning its result in EAX.
 * 
 * Modding & Codegen Notes:
 * Hooking this wrapper lets combat/VFX mods intercept or customize all object-attached visual effects. MSVC 7.1 interleaves the 9 stack argument loads and pushes across `edx`/`eax`/`ecx` in reverse order before the second virtual call.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CVisualEffectManager {
public:
    int CreateVisualEffect(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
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
    virtual CVisualEffectManager* GetVisualEffectManager();

    int VisualEffect_Create(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
};

int CGameObject::VisualEffect_Create(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9) {
    if (!GetVisualEffectManager()) {
        g_pExoBase->m_pExoDebug->Assert(
            0x133,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::VisualEffect_Create() Object does not have a visual effect manager");
    }
    return GetVisualEffectManager()->CreateVisualEffect(a1, a2, a3, a4, a5, a6, a7, a8, a9);
}
