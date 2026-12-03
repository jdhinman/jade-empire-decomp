// Function: je_game_0047eca0
// Address:  0x0047eca0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:29:47.298Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047eca0
/*
 * Notes:
 * Purpose: GameEventHandler::sub_0047eca0 handles a type-1 game event (BioWare_GameLogic.cpp) targeting a specific game object by ID. When this->eventType (offset +0x04) equals 1, it fetches the global GameEngine instance, retrieves its ObjectManager at offset +0xa0, and calls ObjectManager::je_game_004610b0(&targetId, &object) using a stack copy of this->objectId (offset +0x08). If the returned status byte matches the global success sentinel byte (g_lookupOk), the handler performs two sequential creature-only operations on the resolved GameObject: first resetting/updating AI state via Creature::je_ai_004daa30(), then applying a global dword value (g_defaultValue) via Creature::je_game_004d95c0(g_defaultValue). The function always returns 0.
 * 
 * Struct offsets & virtual table layout:
 * - GameEventHandler: +0x04 uint32_t eventType (checked against 1); +0x08 uint32_t objectId.
 * - GameEngine: +0xa0 ObjectManager* objectManager.
 * - GameObject: virtual downcast method AsCreature() at vtable offset +0x7c (slot index 31, returning Creature* or null).
 * 
 * ABI & MSVC 13.10 codegen rationale:
 * - __thiscall member function taking two unused 4-byte stack arguments (callee-cleanup ret 0x8) with an 8-byte local frame (object at [esp+0x0], targetId at [esp+0x4]).
 * - Caching g_gameEngine->objectManager in a local pointer before invoking je_game_004610b0 makes MSVC load g_gameEngine into ecx before computing argument addresses (&object and &targetId) and interleave the read of this->objectId into eax with the global load.
 * - Because &object escapes to je_game_004610b0, the outer local object is address-taken/aliased. Inlining two small GameObject member helpers (ResetCreatureAi and ApplyCreatureValue) explains why each helper preserves its non-aliased `this` pointer in esi across its two AsCreature() virtual calls, why object is reloaded from [esp+0x4] before the second helper, and why g_defaultValue is evaluated into edi before the second helper's AsCreature() null check.
 * 
 * Edge cases:
 * - If eventType != 1, or if je_game_004610b0 does not return g_lookupOk, the function returns 0 immediately without touching esi/edi.
 * - If AsCreature() returns null on either check, the corresponding Creature call is skipped safely; note that AsCreature() is invoked twice per non-null helper block, matching the original double-downcast idiom.
 */

#include "je_common.h"

class Creature {
public:
    void je_ai_004daa30();
    void je_game_004d95c0(uint32_t value);
};

class GameObject {
public:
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
    virtual Creature* AsCreature();

    void ResetCreatureAi() {
        if (AsCreature() != 0) {
            AsCreature()->je_ai_004daa30();
        }
    }

    void ApplyCreatureValue(uint32_t value) {
        if (AsCreature() != 0) {
            AsCreature()->je_game_004d95c0(value);
        }
    }
};

class ObjectManager {
public:
    uint8_t je_game_004610b0(uint32_t* objectId, GameObject** outObject);
};

struct GameEngine {
    uint8_t pad00[0xa0];
    ObjectManager* objectManager;
};

extern GameEngine* g_gameEngine;
extern uint8_t g_lookupOk;
extern uint32_t g_defaultValue;

class GameEventHandler {
public:
    uint32_t pad00;
    uint32_t eventType;
    uint32_t objectId;

    int sub_0047eca0(uint32_t arg1, uint32_t arg2);
};

int GameEventHandler::sub_0047eca0(uint32_t arg1, uint32_t arg2) {
    if (eventType == 1) {
        GameObject* object;
        uint32_t targetId = objectId;
        ObjectManager* mgr = g_gameEngine->objectManager;
        if (mgr->je_game_004610b0(&targetId, &object) == g_lookupOk) {
            object->ResetCreatureAi();
            object->ApplyCreatureValue(g_defaultValue);
        }
    }
    return 0;
}
