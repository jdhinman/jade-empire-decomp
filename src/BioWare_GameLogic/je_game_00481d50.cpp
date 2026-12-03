// Function: je_game_00481d50
// Address:  0x00481d50 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:11.923Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481d50
/*
 * Notes:
 * Purpose: BioWare NWScript virtual machine command handler in BioWare_GameLogic.cpp. It pops an object identifier from the script VM stack, resolves the corresponding game object, verifies that the object is a creature, queries a 32-bit integer property from that creature, and pushes the result back onto the VM stack.
 * 
 * Struct Offsets & Vtables:
 * - Global GameAppManager* g_pGameAppManager:
 *   - +0x9c: ScriptVirtualMachine* virtualMachine (cached in ebx across the function; calls StackPopObject at je_crt_00694ca0 and StackPushInteger at je_crt_00694940).
 *   - +0xa0: GameObjectManager* objectManager (calls FindObject at je_game_00461950 taking a pointer to the copied 32-bit object ID).
 * - GameObject vtable +0x18 (slot 6): CreatureObject* AsCreature().
 * - CreatureObject vtable +0x148 (slot 82): int32_t QueryCreatureState().
 * 
 * ABI & Codegen Rationale:
 * - Uses __stdcall with two unused 32-bit stack parameters (commandId, numParams; ret 0x8) and an 8-byte local frame holding objectId (-0x8) and lookupId (-0x4).
 * - Copying objectId into lookupId before binding GameObjectManager* objMgr = g_pGameAppManager->objectManager and declaring result = 0 causes MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) to load objectId into edx, load g_pGameAppManager into eax, store lookupId before push edi, load objMgr into ecx, and reuse edx for lea &lookupId, which also aligns scratch register selection (eax then edx) for the two virtual calls to AsCreature().
 * - Calling gameObject->AsCreature() both in the branch condition and inside the body prevents CSE across virtual dispatch, reproducing the double call to [vtable+0x18].
 * - The epilogue error check compiles to the branchless neg/sbb/and 0x63/add -99 sequence mapping non-zero push success to 0 and failure to -99.
 * 
 * Edge Cases:
 * - Returns -100 (0xffffff9c) immediately on StackPopObject failure (stack underflow) without touching object lookup or pushing a return value.
 * - If FindObject returns NULL or AsCreature() returns NULL (non-creature object), pushes default value 0 onto the VM stack.
 * - Returns -99 (0xffffff9d) on StackPushInteger failure (stack overflow), or 0 on success.
 */

#include "je_common.h"

class CreatureObject {
public:
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual void Reserved06() = 0;
    virtual void Reserved07() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved09() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved11() = 0;
    virtual void Reserved12() = 0;
    virtual void Reserved13() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved15() = 0;
    virtual void Reserved16() = 0;
    virtual void Reserved17() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved19() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved21() = 0;
    virtual void Reserved22() = 0;
    virtual void Reserved23() = 0;
    virtual void Reserved24() = 0;
    virtual void Reserved25() = 0;
    virtual void Reserved26() = 0;
    virtual void Reserved27() = 0;
    virtual void Reserved28() = 0;
    virtual void Reserved29() = 0;
    virtual void Reserved30() = 0;
    virtual void Reserved31() = 0;
    virtual void Reserved32() = 0;
    virtual void Reserved33() = 0;
    virtual void Reserved34() = 0;
    virtual void Reserved35() = 0;
    virtual void Reserved36() = 0;
    virtual void Reserved37() = 0;
    virtual void Reserved38() = 0;
    virtual void Reserved39() = 0;
    virtual void Reserved40() = 0;
    virtual void Reserved41() = 0;
    virtual void Reserved42() = 0;
    virtual void Reserved43() = 0;
    virtual void Reserved44() = 0;
    virtual void Reserved45() = 0;
    virtual void Reserved46() = 0;
    virtual void Reserved47() = 0;
    virtual void Reserved48() = 0;
    virtual void Reserved49() = 0;
    virtual void Reserved50() = 0;
    virtual void Reserved51() = 0;
    virtual void Reserved52() = 0;
    virtual void Reserved53() = 0;
    virtual void Reserved54() = 0;
    virtual void Reserved55() = 0;
    virtual void Reserved56() = 0;
    virtual void Reserved57() = 0;
    virtual void Reserved58() = 0;
    virtual void Reserved59() = 0;
    virtual void Reserved60() = 0;
    virtual void Reserved61() = 0;
    virtual void Reserved62() = 0;
    virtual void Reserved63() = 0;
    virtual void Reserved64() = 0;
    virtual void Reserved65() = 0;
    virtual void Reserved66() = 0;
    virtual void Reserved67() = 0;
    virtual void Reserved68() = 0;
    virtual void Reserved69() = 0;
    virtual void Reserved70() = 0;
    virtual void Reserved71() = 0;
    virtual void Reserved72() = 0;
    virtual void Reserved73() = 0;
    virtual void Reserved74() = 0;
    virtual void Reserved75() = 0;
    virtual void Reserved76() = 0;
    virtual void Reserved77() = 0;
    virtual void Reserved78() = 0;
    virtual void Reserved79() = 0;
    virtual void Reserved80() = 0;
    virtual void Reserved81() = 0;
    virtual int32_t QueryCreatureState() = 0;
};

class GameObject {
public:
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void Reserved02() = 0;
    virtual void Reserved03() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved05() = 0;
    virtual CreatureObject* AsCreature() = 0;
};

class ScriptVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPushInteger(int32_t value);
};

class GameObjectManager {
public:
    GameObject* FindObject(uint32_t* objectId);
};

struct GameAppManager {
    uint8_t padding[0x9c];
    ScriptVirtualMachine* virtualMachine;
    GameObjectManager* objectManager;
};

extern GameAppManager* g_pGameAppManager;

int32_t __stdcall sub_00481d50(int32_t commandId, int32_t numParams) {
    ScriptVirtualMachine* vm = g_pGameAppManager->virtualMachine;
    uint32_t objectId;
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }

    uint32_t lookupId = objectId;
    GameObjectManager* objMgr = g_pGameAppManager->objectManager;
    int32_t result = 0;
    GameObject* gameObject = objMgr->FindObject(&lookupId);
    if (gameObject != 0 && gameObject->AsCreature() != 0) {
        result = gameObject->AsCreature()->QueryCreatureState();
    }

    if (!vm->StackPushInteger(result)) {
        return -99;
    }
    return 0;
}
