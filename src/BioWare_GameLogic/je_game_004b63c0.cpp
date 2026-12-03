// Function: je_game_004b63c0
// Address:  0x004b63c0 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:27.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b63c0
/*
 * Notes:
 * BioWare_GameLogic.cpp __cdecl audio trigger callback (VA 0x004B63C0, 151 bytes, plain ret). Despite the default heuristic hint, neither ECX nor EDX is read on entry; the function ignores its first two 32-bit stack arguments ([entry+0x4] and [entry+0x8]) and loads an AudioOwner pointer from the third stack parameter ([entry+0xc], accessed at [esp+0x28] after the 12-byte fs:0x0 SEH frame, 12-byte local frame, and saved ESI). It constructs a 12-byte RAII SoundName string/tag object on the stack from a global C-string literal (je_crt_006534b0), activating MSVC /EHsc unwind state 0 so the destructor (je_render_005a1a50) runs on exceptions. It then queries AudioOwner vtable slot +0x88 (35th virtual function, index 34) to obtain the AudioSystem interface; if null, it reports an assertion at source line 0x12a (298) through the global assertion logger at [g_pAssertSystem+0x8] (je_res_006531f0). Finally, it calls vtable slot +0x88 a second time and passes const SoundName& plus flags=-1 (0xffffffff) to AudioSystem::PlaySound (je_audio_006772c0), then resets the SEH state to -1 and destroys the local SoundName. Edge case: if GetAudio() returns null and the assertion logger returns rather than halting, the second virtual call will pass a null this pointer into PlaySound.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

struct SoundName {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    SoundName(const char *str);
    ~SoundName();
};

struct AudioSystem {
    void PlaySound(const SoundName &name, int32_t flags);
};

struct AudioOwner {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual AudioSystem *GetAudio();
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szSoundName[];
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];

void sub_004b63c0(uint32_t unused0, uint32_t unused1, AudioOwner *owner) {
    SoundName name(g_szSoundName);
    if (owner->GetAudio() == 0) {
        g_pAssertSystem->logger->Report(0x12a, g_szAssertFile, g_szAssertExpr);
    }
    owner->GetAudio()->PlaySound(name, -1);
}
