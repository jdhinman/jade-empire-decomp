// Function: je_crt_004fbcf0
// Address:  0x004fbcf0 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:59:20.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbcf0
/*
 * Notes:
 * Iterates over an embedded object-ID array in Engine_Runtime_CRT.cpp (VA 0x004fbcf0, 129 bytes) and toggles a boolean flag on each resolved game object. Purpose: Loops over indices 0..m_list.m_count-1, safely fetches each uint32_t object ID from the embedded CExoArrayList-style container (performing a signed bounds check that invokes the engine assertion logger at line 0x72b if out of range, and falling back to g_invalidObjectId if index >= m_count), resolves the object pointer via g_gameEnv->m_objectManager->GetObjectById, and if non-null invokes SetFlag(flag == 0) (negating the input flag). Calling convention: __thiscall with 1 stack argument (int32_t flag, callee cleans 4 bytes via ret 0x4). Struct layout: offset +0x28 embedded ObjectIdArray (int32_t m_count at +0x28, m_capacity at +0x2C, uint32_t* m_items at +0x30); GlobalAssertEnv::m_logger at +0x08; GlobalGameEnv::m_objectManager at +0xA0. VC7.1 codegen idiom: Passing the returned object ID into GetObjectById causes MSVC .NET 2003 (/O2 /Oy) to reuse the dead parameter slot [esp+0x10] for the temporary object ID without allocating extra stack space.
 */

#include "je_common.h"

struct AssertLogger {
    void Assert(int32_t line, const char* file, int32_t code);
};

struct GlobalAssertEnv {
    uint8_t pad00[0x8];
    AssertLogger* m_logger;
};

struct GameObject {
    void SetFlag(int32_t flag);
};

struct ObjectManager {
    GameObject* GetObjectById(const uint32_t* id);
    GameObject* FindObject(uint32_t id) {
        return GetObjectById(&id);
    }
};

struct GlobalGameEnv {
    uint8_t pad00[0xa0];
    ObjectManager* m_objectManager;
};

extern GlobalAssertEnv* g_assertEnv;
extern GlobalGameEnv* g_gameEnv;
extern uint32_t g_invalidObjectId;

struct ObjectIdArray {
    int32_t m_count;
    int32_t m_capacity;
    uint32_t* m_items;

    uint32_t operator[](int32_t index) {
        if (index < 0 || index >= m_count) {
            g_assertEnv->m_logger->Assert(0x72b, "Engine_Runtime_CRT.cpp", 0);
        }
        return m_items[index];
    }
};

struct ObjectListContainer {
    uint8_t pad00[0x28];
    ObjectIdArray m_list;

    uint32_t GetItemSafe(int32_t index) {
        uint32_t id = g_invalidObjectId;
        if (m_list.m_count > index) {
            id = m_list[index];
        }
        return id;
    }

    void sub_004fbcf0(int32_t flag);
};

void ObjectListContainer::sub_004fbcf0(int32_t flag) {
    for (int32_t i = 0; i < m_list.m_count; ++i) {
        GameObject* obj = g_gameEnv->m_objectManager->FindObject(GetItemSafe(i));
        if (obj != 0) {
            obj->SetFlag(flag == 0);
        }
    }
}
