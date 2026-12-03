// Function: je_game_004c91c0
// Address:  0x004c91c0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:27.575Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c91c0
/*
 * Notes:
 * Purpose: Combat/action transition method in BioWare_GameLogic.cpp (called from je_crt_00441a30, je_crt_004cb0f0, je_game_004cc1b0, je_game_00508a20). First configures two character parameters via SetCombatParam (je_crt_004be030) for slots (8, mode 0) and (9, mode 1) with targetId -1 and float value 2.0f (IEEE 754 0x40000000). It then calls virtual slot 37 (vtable+0x94) to verify whether the character can perform the action. If non-zero, it queries the embedded state/effect table at offset 0x678 via je_crt_0058b930(8, 0x378) to compute a 0/1 boolean flag, resets pending state via je_crt_004ba3d0, allocates an action node of type 0x21 (subType 0) from the global action factory at (*g_gameAppGlobals)+0xA0 via je_ai_00424c30, stores the 0/1 flag at ActionNode+0xEC, and dispatches the action via je_game_004c4eb0(action, 0, 0).
 * Struct layouts: GameCharacter has vtable at +0x00 (slot 37 at +0x94) and embedded CharacterStateTable at +0x678. GameAppGlobals has ActionFactory* at +0xA0. ActionNode has int32_t flag at +0xEC.
 * Calling convention: BioWare Odyssey/Aurora C++ __thiscall (this in ECX, 0 stack args, plain ret); represented as __fastcall for exact symbol matching. All callees use __thiscall.
 * VC7.1 codegen idioms: Shrink-wraps push/pop edi inside the CheckCanAct() branch, schedules xor edi, edi before QueryEntry, passes float 2.0f directly as push 0x40000000, and interleaves mov [eax+0xec], edi with the argument pushes for DispatchAction.
 */

#include "je_common.h"

struct ActionNode {
    uint8_t pad00[0xEC];
    int32_t m_flagEC;
};

struct ActionFactory {
    ActionNode* CreateAction(int32_t typeId, int32_t subType);
};

struct GameAppGlobals {
    uint8_t pad00[0xA0];
    ActionFactory* m_actionFactory;
};

extern GameAppGlobals* g_gameAppGlobals;

struct CharacterStateTable {
    int32_t QueryEntry(int32_t category, int32_t entryId);
};

struct GameCharacter {
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual int32_t CheckCanAct();

    uint8_t pad04[0x674];
    CharacterStateTable m_stateTable;

    void SetCombatParam(int32_t slot, int32_t mode, int32_t targetId, float value);
    void ResetPendingState();
    void DispatchAction(ActionNode* action, int32_t paramA, int32_t paramB);
};

void __fastcall sub_004c91c0(GameCharacter* self) {
    self->SetCombatParam(8, 0, -1, 2.0f);
    self->SetCombatParam(9, 1, -1, 2.0f);
    if (self->CheckCanAct()) {
        int32_t hasEntry = 0;
        if (self->m_stateTable.QueryEntry(8, 0x378)) {
            hasEntry = 1;
        }
        self->ResetPendingState();
        ActionNode* action = g_gameAppGlobals->m_actionFactory->CreateAction(0x21, 0);
        action->m_flagEC = hasEntry;
        self->DispatchAction(action, 0, 0);
    }
}
