// Function: je_game_0049b770
// Address:  0x0049b770 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:36.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b770
/*
 * Notes:
 * Purpose: Script VM command handler in BioWare_GameLogic.cpp that pops two 32-bit parameters from the active script virtual machine stack, allocates an 8-byte GameEntry object, stores the first parameter at offset +0x0, and invokes GameEntry::Apply with the second parameter before returning 0 (success).
 * 
 * Struct offsets & callees: Dereferences the global engine/app manager pointer and reads ScriptVM* at offset +0x9c. Calls ScriptVM::PopFirst (je_crt_006948f0) and ScriptVM::PopSecond (je_crt_00694970) via __thiscall (ecx = vm) into two 4-byte stack locals ([esp+0x4] and [esp+0x8] after saving esi). Allocates 8 bytes via operator new (je_crt_006b27aa), constructs GameEntry via GameEntry::GameEntry() (je_crt_00459390), writes the first popped value to GameEntry+0x0, and calls GameEntry::Apply (je_crt_00459400) with the second value.
 * 
 * ABI & codegen rationale: Compiled as a __thiscall member function taking two unused 32-bit dispatch arguments (commandId, paramCount), matching the callee-cleanup ret 0x8 epilogue. Under MSVC .NET 2003 /EHsc, new GameEntry() with a potentially throwing external constructor automatically emits the fs:0x0 SEH frame, saves the raw allocation pointer at [esp+0xc] for cleanup on throw, sets the EH state to 0 around GameEntry::GameEntry(), and resets it to -1 just before GameEntry::Apply(). Using two separate if (!vm->Pop...(...)) return -100; statements preserves the exact inline error-epilogue layout and jne branch after the second pop.
 * 
 * Edge cases: Returns -100 (0xffffff9c, standard BioWare VM stack-pop error code) immediately if either pop fails, avoiding allocation. If operator new returns null, the constructor is skipped (eax = 0) and writing to GameEntry+0x0 would dereference null, matching the original binary.
 */

#include "je_common.h"

struct ScriptVM {
    int32_t PopFirst(int32_t* outValue);
    int32_t PopSecond(int32_t* outValue);
};

struct AppManager {
    uint8_t pad_00[0x9c];
    ScriptVM* vm;
};

struct GameEntry {
    int32_t primary;
    int32_t secondary;

    GameEntry();
    void Apply(int32_t param);
};

extern AppManager* g_appManager;

class ScriptCommandHandler {
public:
    int32_t sub_0049b770(int32_t commandId, int32_t paramCount);
};

int32_t ScriptCommandHandler::sub_0049b770(int32_t commandId, int32_t paramCount) {
    ScriptVM* vm = g_appManager->vm;
    int32_t first;
    int32_t second;
    if (!vm->PopFirst(&first)) {
        return -100;
    }
    if (!vm->PopSecond(&second)) {
        return -100;
    }
    GameEntry* entry = new GameEntry();
    entry->primary = first;
    entry->Apply(second);
    return 0;
}
