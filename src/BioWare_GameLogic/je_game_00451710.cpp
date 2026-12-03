// Function: je_game_00451710
// Address:  0x00451710 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:27:00.858Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00451710
/*
 * Notes:
 * Purpose: sub_00451710 (je_game_00451710, BioWare_GameLogic.cpp, 134 bytes) handles an ActionEvent directed at a GameActor and forwards state transitions to the actor's controller subobject. If the event pointer or event->actor (+0x04) is null, or if the actor currently has condition 9 or condition 8 active (queried in order via __thiscall je_game_004b81f0), the handler exits without side effects. Otherwise it inspects the signed 32-bit amount at [event+0x0C]: when amount equals the sentinel -10 (0xFFFFFFF6), it invokes je_crt_00442370(13, 0), je_crt_00442370(2, 0), and je_crt_00440fd0(0, 0) on actor->controller (+0x358); when amount > 0 and the suppression flag at [event+0x38] is zero, it invokes je_crt_004442c0(amount, 1, 0, 0) on actor->controller. Struct layout: ActionEvent { +0x04 GameActor* actor; +0x0C int32_t amount; +0x38 int32_t suppressed; }; GameActor { +0x358 ActorController* controller; }. ABI and codegen rationale: Declared __stdcall with 1 stack parameter (ret 0x4, [esp+0x8] after push edi). Under MSVC .NET 2003 (/O2 /Ob2 /Oy), push esi is deferred past the null-event guard, int32_t return type on HasCondition emits test eax, eax (rather than test al, al), signed int32_t amount emits cmp eax, -10 and test eax, eax / jle, each call on actor->controller reloads mov ecx, [esi+0x358] due to potential memory aliasing across calls, and the small epilogue (pop esi; pop edi; ret 0x4) is duplicated for the -10 path. Edge cases: Non-positive amounts other than -10 (including 0) and suppressed positive events ([event+0x38] != 0) are no-ops. Note that actor->controller (+0x358) is assumed non-null whenever either branch executes, so modded actors triggering this handler must keep +0x358 valid.
 */

#include "je_common.h"

struct ActorController {
    void ApplyStateEffect(int32_t effectId, int32_t param);
    void ResetState(int32_t arg0, int32_t arg1);
    void NotifyPositiveValue(int32_t value, int32_t flag, int32_t arg2, int32_t arg3);
};

struct GameActor {
    uint8_t pad_000[0x358];
    ActorController* controller;

    int32_t HasCondition(int32_t conditionId);
};

struct ActionEvent {
    uint8_t pad_000[0x4];
    GameActor* actor;
    uint8_t pad_008[0x4];
    int32_t amount;
    uint8_t pad_010[0x28];
    int32_t suppressed;
};

void __stdcall sub_00451710(ActionEvent* event) {
    if (event == 0) {
        return;
    }
    GameActor* actor = event->actor;
    if (actor == 0) {
        return;
    }
    if (actor->HasCondition(9) != 0) {
        return;
    }
    if (actor->HasCondition(8) != 0) {
        return;
    }
    int32_t amount = event->amount;
    if (amount == -10) {
        actor->controller->ApplyStateEffect(13, 0);
        actor->controller->ApplyStateEffect(2, 0);
        actor->controller->ResetState(0, 0);
    } else if (amount > 0 && event->suppressed == 0) {
        actor->controller->NotifyPositiveValue(amount, 1, 0, 0);
    }
}
