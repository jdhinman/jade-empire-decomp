// Function: je_game_004835e0
// Address:  0x004835e0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:12.549Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004835e0
/*
 * Notes:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp (VA 0x004835e0, 130 bytes) using MSVC 2003 __thiscall convention (this in ECX, 2 unused 32-bit stack arguments, ret 0x8). Reads the global game application singleton (g_pGameApp), fetching the ScriptVM pointer at +0x9C and ObjectManager pointer at +0xA0. Initializes the return object ID to OBJECT_INVALID (0xFFFFFFFF). When this->m_commandKind (+0x04) == 1, looks up this->m_objectId (+0x08) via ObjectManager::FindObject (je_game_00461950), verifies that the object type bitfield at GameObject+0x08 masked/shifted equals 4, downcasts via vtable slot 9 (+0x24), and copies the ObjectId stored at offset +0x18C through an inlined ObjectId::operator= containing a self-assignment check (producing the cmp ecx, eax / je branch). Finally pushes the resulting ID onto the script VM stack via je_crt_00694cf0 and uses VC7.1 branchless neg/sbb/and/add to return 0 on success or -99 (0xFFFFFF9D, script stack error) on failure.
 */

#include "je_common.h"

struct ObjectId {
    uint32_t m_id;

    ObjectId& operator=(const ObjectId& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
        return *this;
    }
};

struct CreatureObject {
    uint8_t pad00[0x18c];
    ObjectId m_targetId;
};

struct GameObject {
    uint8_t pad04[0x4];
    uint32_t m_typeFlags;

    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual CreatureObject* AsCreature();
};

struct ObjectManager {
    GameObject* FindObject(ObjectId* id);
};

struct ScriptVM {
    int32_t PushObjectId(uint32_t id);
};

struct GameApp {
    uint8_t pad00[0x9c];
    ScriptVM* m_scriptVM;
    ObjectManager* m_objectManager;
};

extern GameApp* g_pGameApp;
extern uint32_t g_objectTypeMask;
extern uint32_t g_objectTypeShift;

struct ScriptCommandContext {
    uint8_t pad00[0x4];
    uint32_t m_commandKind;
    uint32_t m_objectId;

    int32_t sub_004835e0(int32_t commandId, int32_t paramCount);
};

int32_t ScriptCommandContext::sub_004835e0(int32_t commandId, int32_t paramCount) {
    (void)commandId;
    (void)paramCount;

    ScriptVM* vm = g_pGameApp->m_scriptVM;
    uint32_t resultId = 0xFFFFFFFF;

    if (m_commandKind == 1) {
        ObjectId lookupId;
        lookupId.m_id = m_objectId;
        GameObject* obj = g_pGameApp->m_objectManager->FindObject(&lookupId);
        if (obj != 0) {
            if (((obj->m_typeFlags & g_objectTypeMask) >> g_objectTypeShift) == 4) {
                CreatureObject* creature = obj->AsCreature();
                if (creature != 0) {
                    lookupId = creature->m_targetId;
                    resultId = lookupId.m_id;
                }
            }
        }
    }

    return vm->PushObjectId(resultId) ? 0 : -99;
}
