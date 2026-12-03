// Function: je_game_004f50d0
// Address:  0x004f50d0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:15.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f50d0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall forwarding method (sub_004f50d0, VA 0x004F50D0, 87 bytes, ret 0x10) taking four 32-bit stack arguments. Struct/vtable offsets: invokes virtual slot +0x88 (34th virtual entry, 0-indexed) on `this` (saved in `esi`) to retrieve a target subsystem pointer (`AudioChannel *`). If null (`test eax, eax; jne`), it loads `g_pAssertSystem`, reads the logger pointer at offset `+0x08` (`[ecx+0x8]`), and calls `AssertLogger::Report` (`je_res_006531f0`) with line `0x129` (297), file path string, and expression string. ABI/codegen rationale: MSVC 2003 (`/O2 /Oy`) evaluates and pushes the five `__thiscall` arguments right-to-left (`0`, `a4`, `a3`, `a2`, `a1`) before calling `vtable[+0x88]` a second time (`mov ecx, esi; call [eax+0x88]`), passes the returned pointer in `ecx` to `je_audio_00676f70`, pops `esi`, and cleans `0x10` bytes. Edge case: a null pointer from the first `vtable+0x88` call logs the assertion but does not early-return, re-querying `vtable+0x88` before dispatching.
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

struct AudioChannel {
    void Dispatch(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];

struct GameLogicObj {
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
    virtual AudioChannel *GetAudioChannel();

    void sub_004f50d0(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
};

void GameLogicObj::sub_004f50d0(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (GetAudioChannel() == 0) {
        g_pAssertSystem->logger->Report(0x129, g_szAssertFile, g_szAssertExpr);
    }
    GetAudioChannel()->Dispatch(a1, a2, a3, a4, 0);
}
