// Function: je_game_00498110
// Address:  0x00498110 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:38:45.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498110
/*
 * Notes:
 * Jade Empire: Special Edition BioWare NWScript VM command handler (VA 0x00498110, 129 B, __thiscall, 2 stack args: commandId, paramCount, ret 0x8, MSVC .NET 2003 /O2 /Ob2 /Oy). Initializes two optional int32_t script arguments (`firstParam = 1`, `secondParam = 1`), fetches `BioScriptVM*` from global singleton `g_bioApp->scriptVm` (+0x9c), and pops `firstParam` when `paramCount > 0` and `secondParam` when `paramCount > 1` via callee sub_006948f0. Returns BioWare VM error code `-100` (`0xffffff9c`) on pop failure; otherwise dispatches `g_bioApp->gameManager->ApplyCommand(firstParam, 1, secondParam)` (callee sub_0042ae90 via +0xa0) and returns 0.
 */

#include "je_common.h"

struct BioScriptVM {
    int PopInt(int32_t* outValue);
};

struct BioGameManager {
    void ApplyCommand(int32_t firstArg, int32_t flag, int32_t secondArg);
};

struct BioAppGlobals {
    uint8_t pad00[0x9c];
    BioScriptVM* scriptVm;
    BioGameManager* gameManager;
};

extern BioAppGlobals* g_bioApp;

struct BioScriptCommandHandler {
    int sub_00498110(int32_t commandId, int32_t paramCount);
};

int BioScriptCommandHandler::sub_00498110(int32_t commandId, int32_t paramCount) {
    (void)commandId;
    int32_t firstParam = 1;
    int32_t secondParam = 1;
    BioScriptVM* vm = g_bioApp->scriptVm;
    if (paramCount > 0) {
        if (!vm->PopInt(&firstParam)) {
            return -100;
        }
        if (paramCount > 1) {
            if (!vm->PopInt(&secondParam)) {
                return -100;
            }
        }
    }
    g_bioApp->gameManager->ApplyCommand(firstParam, 1, secondParam);
    return 0;
}
