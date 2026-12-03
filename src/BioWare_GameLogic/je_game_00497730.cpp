// Function: je_game_00497730
// Address:  0x00497730 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:21:53.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497730
/*
 * Notes:
 * Function sub_00497730 (0x00497730, 131 bytes, BioWare_GameLogic.cpp) is a __thiscall event/action handler taking two unused 32-bit stack parameters (ret 0x8) and returning 0. It checks the handler's action type at offset +0x04; if m_nActionType != 1, it exits immediately without side effects. When m_nActionType == 1, it copies the target object ID from offset +0x08 into a local 32-bit slot ([esp+0x4]), fetches the object array pointer from the global engine singleton at offset +0xa0 (g_pGameEngine->m_pObjectArray), and calls LookupObject (je_game_004610b0) with (&objectId, &pObject). If the returned status byte matches the global lookup-success byte sentinel, it queries the resolved GameObject's virtual downcast methods at vtable +0x18 (AsAreaObject) and vtable +0x28 (AsCreature): when AsAreaObject() is non-null and AsCreature() is null, it re-checks AsAreaObject() and invokes ClearState (je_crt_004ceb00) on the resulting pointer. Regardless of whether the object lookup or virtual type checks succeeded, any m_nActionType == 1 invocation finishes by calling ClearTarget on the global TargetManager pointer, passing a global 4-byte invalid ObjectHandle by value. Key MSVC .NET 2003 (/O2 /Ob2 /Oy /EHsc) codegen details: (1) storing g_pGameEngine->m_pObjectArray in a local pointer loads ECX early and interleaves with the [esp+0x4] store so EDX/EAX hold the pushed stack addresses; (2) taking &pObject forces reloads from [esp] across each virtual call; (3) an explicit inline copy constructor on the 4-byte ObjectHandle (with no destructor, avoiding SEH) generates the exact stack-slot construction sequence (push ecx; mov ecx, ds:<addr>; mov eax, esp; mov [eax], ecx).
 */

#include "je_common.h"

struct ObjectHandle {
    uint32_t m_id;
    ObjectHandle() {}
    ObjectHandle(const ObjectHandle& other) : m_id(other.m_id) {}
};

struct AreaObject {
    void ClearState();
};

struct GameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual AreaObject* AsAreaObject();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void* AsCreature();
};

struct ObjectArray {
    uint8_t LookupObject(const uint32_t& objectId, GameObject** outObject);
};

struct GameEngine {
    uint8_t m_pad00[0xa0];
    ObjectArray* m_pObjectArray;
};

struct TargetManager {
    void ClearTarget(ObjectHandle handle);
};

extern GameEngine* g_pGameEngine;
extern uint8_t g_nObjectLookupSuccess;
extern ObjectHandle g_InvalidObjectHandle;
extern TargetManager* g_pTargetManager;

class GameActionHandler {
public:
    uint32_t m_nField00;
    uint32_t m_nActionType;
    uint32_t m_nTargetObjectId;

    int sub_00497730(uint32_t eventId, uint32_t eventParam);
};

int GameActionHandler::sub_00497730(uint32_t eventId, uint32_t eventParam) {
    if (m_nActionType == 1) {
        GameObject* pObject;
        uint32_t objectId = m_nTargetObjectId;
        ObjectArray* pArray = g_pGameEngine->m_pObjectArray;
        if (pArray->LookupObject(objectId, &pObject) == g_nObjectLookupSuccess) {
            if (pObject->AsAreaObject() != 0 && pObject->AsCreature() == 0) {
                if (pObject->AsAreaObject() != 0) {
                    pObject->AsAreaObject()->ClearState();
                }
            }
        }
        g_pTargetManager->ClearTarget(g_InvalidObjectHandle);
    }
    return 0;
}
