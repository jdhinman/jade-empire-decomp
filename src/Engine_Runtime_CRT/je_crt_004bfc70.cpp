// Function: je_crt_004bfc70
// Address:  0x004bfc70 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:45:45.255Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bfc70
/*
 * Notes:
 * CNWSCreatureAppearance::RegisterSoundEventCallbacks binds ten animation-driven sound and locomotion event callbacks onto a creature's primary animated model instance (`part 0xFF`).
 * 
 * Parameters and object interfaces:
 * - `this` (`CNWSCreatureAppearance*`, ECX): creature appearance controller whose virtual `GetModelHolder()` at vtable `+0xCC` returns a `CAuroraModelHolder*`, forwarded as the callback `pUserData` context.
 * - `CAuroraModelHolder`: virtual `GetAnimModel(int32_t nPartId)` at vtable `+0x0C` returns the `CAuroraAnimModel*` for part `0xFF`.
 * - `CAuroraAnimModel`: virtual `RegisterAnimEventCallback(pfnCallback, sEventName, pUserData, fPriority, bEnabled)` at vtable `+0x64`.
 * 
 * Algorithm and side effects:
 * 1. Retrieves `pModel = GetModelHolder()->GetAnimModel(0xFF)`. If null, returns immediately with no side effects.
 * 2. Registers ten animation event hooks in sequence, each with `pUserData = this`, priority `10.0f` (`0x41200000`), and enabled flag `1`:
 *    - `"Land"` (`0x4bf730`), `"snd_jump"` (`0x4b63c0`), `"Footstep"` (`0x4bf740`), `"snd_attack"` (`0x4ba1d0`), `"snd_swing"` (`0x4b95e0`), `"snd_soundset"` (`0x4b6270`), `"snd_wpn_gnd"` (`0x4b6200`), `"snd_ambient"` (`0x4b62f0`), `"runtranl"` (`0x4b95c0`), and `"runtranr"` (`0x4b95d0`).
 * 
 * Compiler codegen notes:
 * - Declaring ten distinct `extern "C"` callback symbols prevents MSVC 7.1 from CSE-hoisting a single function pointer across calls, matching every `push <addr>` and alternating `eax`/`edx` vtable reload cleanly with zero local stack frame.
 */

typedef signed int int32_t;

class CNWSCreatureAppearance;
typedef void (__cdecl *AnimEventCallback)(void* pUserData);

class CAuroraAnimModel {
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
    virtual void RegisterAnimEventCallback(AnimEventCallback pfnCallback, const char* sEventName, void* pUserData, float fPriority, int32_t bEnabled);
};

class CAuroraModelHolder {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAuroraAnimModel* GetAnimModel(int32_t nPartId);
};

extern "C" {
    void __cdecl OnAnimEventLand(void* pUserData);
    void __cdecl OnAnimEventJumpSound(void* pUserData);
    void __cdecl OnAnimEventFootstep(void* pUserData);
    void __cdecl OnAnimEventAttackSound(void* pUserData);
    void __cdecl OnAnimEventSwingSound(void* pUserData);
    void __cdecl OnAnimEventSoundset(void* pUserData);
    void __cdecl OnAnimEventWeaponGround(void* pUserData);
    void __cdecl OnAnimEventAmbientSound(void* pUserData);
    void __cdecl OnAnimEventRunTransLeft(void* pUserData);
    void __cdecl OnAnimEventRunTransRight(void* pUserData);
}

class CNWSCreatureAppearance {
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
    virtual CAuroraModelHolder* GetModelHolder();

    void RegisterSoundEventCallbacks();
};

void CNWSCreatureAppearance::RegisterSoundEventCallbacks() {
    CAuroraAnimModel* pModel = GetModelHolder()->GetAnimModel(0xFF);
    if (pModel) {
        pModel->RegisterAnimEventCallback(OnAnimEventLand, "Land", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventJumpSound, "snd_jump", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventFootstep, "Footstep", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventAttackSound, "snd_attack", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventSwingSound, "snd_swing", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventSoundset, "snd_soundset", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventWeaponGround, "snd_wpn_gnd", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventAmbientSound, "snd_ambient", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventRunTransLeft, "runtranl", this, 10.0f, 1);
        pModel->RegisterAnimEventCallback(OnAnimEventRunTransRight, "runtranr", this, 10.0f, 1);
    }
}
