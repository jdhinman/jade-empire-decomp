// Function: je_game_004840d0
// Address:  0x004840d0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:31:26.124Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004840d0
/*
 * Notes:
 * Purpose: implements a script command (id 0x166) in BioWare_GameLogic.cpp that returns a per-object byte property to the script: the script passes an object, and the command pushes the value of that object's virtual slot 49 (a uint8 getter, name unknown, I called it GetObjectFlag) as an int. Return codes follow the Aurora VM convention: 0 = success, -100 = could not pop the argument (wrong type or empty stack), -99 = could not push the result. Edge cases: an invalid/unknown object id, or any command id other than 0x166 routed here, pushes -1 rather than failing, so scripts see -1 for "no object". The value is zero-extended, so it is always 0..255 for a valid object. Layout facts: engine global +0x9c = script VM, +0xa0 = game object array; the lookup takes the id by pointer. Modders adding a new script command can copy this exact pattern (pop -> lookup -> check -> push, with the same return codes). Matching tip: if two candidates differ only in which of EAX/ECX/EDX hold the pieces of a chained member access before a thiscall, try breaking the chain into named locals in source order.
 */

#include "je_common.h"

class GameObject {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48();
    virtual uint8_t GetObjectFlag();
};

class ScriptVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* outObjectId);
    int32_t StackPushInteger(int32_t value);
};

class GameObjectArray {
public:
    GameObject* GetGameObject(const uint32_t* objectId);
};

struct GameEngine {
    uint32_t m_fields00[0x27];
    ScriptVirtualMachine* m_virtualMachine;
    GameObjectArray* m_objectArray;
};

extern GameEngine* g_gameEngine;

class ScriptCommandDispatcher {
public:
    int32_t ExecuteGetObjectFlag(int32_t commandId, int32_t parameterCount);
};

int32_t ScriptCommandDispatcher::ExecuteGetObjectFlag(int32_t commandId, int32_t parameterCount)
{
    ScriptVirtualMachine* vm = g_gameEngine->m_virtualMachine;
    uint32_t objectId;
    int32_t result = -1;

    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }

    uint32_t lookupId = objectId;
    GameObjectArray* objects = g_gameEngine->m_objectArray;
    GameObject* object = objects->GetGameObject(&lookupId);
    if (object != 0 && commandId == 0x166) {
        result = object->GetObjectFlag();
    }

    return vm->StackPushInteger(result) ? 0 : -99;
}
