// Function: je_game_00494a00
// Address:  0x00494a00 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:49.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494a00
/*
 * Notes:
 * Purpose: Script VM command handler in BioWare_GameLogic.cpp that pops an engine structure (type 0) and a 32-bit integer from the script virtual machine stack and stores the integer at offset 0xf0 of the target object, returning 0 on success or -100 (0xffffff9c) on stack pop failure.
 * Struct offsets: Global manager pointer (g_pApp) at +0x9c holds ScriptVM*; TargetObj at +0xf0 holds an int32_t field.
 * ABI & codegen rationale: Modeled as a non-static member method CNWVirtualMachineCommands::sub_00494a00(int32_t nCommandId, int32_t nParameters) using implicit __thiscall (ret 0x8 for two unused stack args; ECX unused). Nesting positive if (vm->PopStructure(0, &obj)) and if (vm->PopInt(&val)) causes MSVC 2003 (/O2) to emit both test eax, eax / je branches targeting a single trailing mov eax, 0xffffff9c epilogue rather than duplicating an inline error return. Caching g_pApp->vm in a local keeps it in ESI across both calls, and declaring TargetObj* obj before int32_t val yields the exact [esp+0x4] and [esp+0x8] local slots.
 * Edge cases: If PopStructure fails, PopInt is not invoked and -100 is returned; if PopInt fails, obj is untouched and -100 is returned; if both succeed with obj == NULL, the +0xf0 write is skipped and 0 is returned.
 */

#include "je_common.h"

struct TargetObj {
    uint8_t pad[0xf0];
    int32_t field_f0;
};

struct ScriptVM {
    int32_t PopStructure(int32_t type, TargetObj** out);
    int32_t PopInt(int32_t* out);
};

struct GlobalApp {
    uint8_t pad[0x9c];
    ScriptVM* vm;
};

extern GlobalApp* g_pApp;

struct CNWVirtualMachineCommands {
    int32_t sub_00494a00(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_00494a00(int32_t nCommandId, int32_t nParameters) {
    TargetObj* obj;
    int32_t val;
    ScriptVM* vm = g_pApp->vm;
    if (vm->PopStructure(0, &obj)) {
        if (vm->PopInt(&val)) {
            if (obj != 0) {
                obj->field_f0 = val;
            }
            return 0;
        }
    }
    return -100;
}
