// Function: je_ai_00444ff0
// Address:  0x00444ff0 (527 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:51:18.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00444ff0
/*
 * Notes:
 * Purpose: Registers pairwise pathing/walkmesh entries for a source object against an array of target object IDs (AI_Pathing_WalkMesh.cpp, line 393 / 0x189). The function resolves sourceId via the global application manager's object manager (AppManager+0xa0 -> je_game_00461950) and invokes virtual method vtable+0x28 (index 10) on the resulting GameObject to classify whether the source object uses the high-priority slot partition or the normal slot partition.
 * 
 * Struct layout & offsets: `this` (AI_WalkMesh) contains a contiguous fixed-size array `m_entries[55]` of 0x20-byte (32-byte) WalkMeshEntry records: +0x00 m_sourceId (ObjectId, 4B), +0x04 m_targetId (ObjectId, 4B), +0x08..+0x10 three 4-byte payload fields (args 3-5), and +0x14 a 1-byte flag/mode field (arg 6), followed by 11 bytes of trailing data/padding. Indices 0..14 (offsets 0x000..0x1df, 15 slots) serve priority objects and set a global dirty/active flag to 1 upon insertion; indices 15..54 (offsets 0x1e0..0x6df, 40 slots) serve non-priority objects.
 * 
 * ABI & codegen rationale: __thiscall member function with 7 stack arguments (ret 0x1c) and an 8-byte local frame holding loop counter `i` ([esp+0x10]) and shared `ObjectId targetId` ([esp+0x14]). ObjectId is a 4-byte handle whose copy constructor guards with `if (this != &other)`, producing the characteristic `push ecx; mov eax, esp; lea reg, [esp+...]; cmp eax, reg; je ...; mov [eax], val` sequence for both by-value arguments to CheckPair (je_crt_004d8b20). Escaping `&sourceId` to GetObject causes MSVC 2003 alias analysis to reload sourceId into edi after each potential memory write and call. Accessing the global app pointer via inline GetApp()->GetObjectMgr() causes MSVC to allocate g_pApp to eax and hoist `mov eax, ds:<addr>` above `sub esp, 8`, matching all 168 instructions and loop-alignment padding exactly.
 * 
 * Edge cases: If count == 0, both branches return immediately without modifying entries. In the priority branch, checking `sourceId != targetId` inside the free-slot loop means a self-pair (sourceId == targetId) that passes CheckPair exhausts all 15 slots and triggers the logger (je_game_00654070) + assertion at line 0x189 followed by early return. In the normal branch, a free slot in 15..54 breaks first and silently skips self-pairs, while table exhaustion (all 40 normal slots occupied) returns silently without asserting.
 */

#include "je_common.h"

struct ObjectId {
    uint32_t m_id;
    ObjectId() {}
    ObjectId(uint32_t v) : m_id(v) {}
    ObjectId(const ObjectId& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
    bool operator!=(const ObjectId& o) const { return m_id != o.m_id; }
    bool operator==(const ObjectId& o) const { return m_id == o.m_id; }
};

struct GameObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int IsPriorityObject();
};

struct ObjectManager {
    GameObject* GetObject(const ObjectId& id);
};

struct AppManager {
    uint8_t pad[0xa0];
    ObjectManager* m_pObjectMgr;
    ObjectManager* GetObjectMgr() { return m_pObjectMgr; }
};

struct DebugLogger {
    void AssertFail(int line, const char* file, const char* msg);
};

struct DebugSystem {
    uint32_t pad0;
    uint32_t pad4;
    DebugLogger* m_pLogger;
};

extern AppManager* g_pApp;
extern DebugSystem* g_pDebug;
extern ObjectId g_invalidId;
extern int g_bHasPriority;

extern int __cdecl CheckPair(ObjectId a, ObjectId b);
extern void __cdecl LogMessage(DebugLogger* logger, const char* msg);

inline AppManager* GetApp() { return g_pApp; }

struct WalkMeshEntry {
    ObjectId m_sourceId;
    ObjectId m_targetId;
    uint32_t m_field08;
    uint32_t m_field0c;
    uint32_t m_field10;
    uint8_t m_field14;
    uint8_t m_pad[11];
};

struct AI_WalkMesh {
    WalkMeshEntry m_entries[55];
    void sub_00444ff0(ObjectId sourceId, uint32_t count, uint32_t* targetIds, uint32_t field08, uint32_t field0c, uint32_t field10, uint8_t field14);
};

void AI_WalkMesh::sub_00444ff0(ObjectId sourceId, uint32_t count, uint32_t* targetIds, uint32_t field08, uint32_t field0c, uint32_t field10, uint8_t field14) {
    GameObject* obj = GetApp()->GetObjectMgr()->GetObject(sourceId);
    ObjectId targetId;
    if (obj->IsPriorityObject()) {
        for (uint32_t i = 0; i < count; ++i) {
            targetId.m_id = targetIds[i];
            if (CheckPair(sourceId, targetId)) {
                bool found = false;
                for (uint32_t j = 0; j < 15; ++j) {
                    if (m_entries[j].m_sourceId == g_invalidId && m_entries[j].m_targetId == g_invalidId && sourceId != targetId) {
                        m_entries[j].m_sourceId = sourceId;
                        m_entries[j].m_targetId = targetId;
                        m_entries[j].m_field08 = field08;
                        m_entries[j].m_field0c = field0c;
                        m_entries[j].m_field10 = field10;
                        m_entries[j].m_field14 = field14;
                        g_bHasPriority = 1;
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    LogMessage(g_pDebug->m_pLogger, "WalkMesh priority entry table full");
                    g_pDebug->m_pLogger->AssertFail(0x189, "AI_Pathing_WalkMesh.cpp", "Priority slot exhausted");
                    return;
                }
            }
        }
    } else {
        for (uint32_t i = 0; i < count; ++i) {
            targetId.m_id = targetIds[i];
            if (CheckPair(sourceId, targetId)) {
                bool found = false;
                for (uint32_t j = 0; j < 40; ++j) {
                    if (m_entries[j + 15].m_sourceId == g_invalidId && m_entries[j + 15].m_targetId == g_invalidId) {
                        if (sourceId != targetId) {
                            m_entries[j + 15].m_sourceId = sourceId;
                            m_entries[j + 15].m_targetId = targetIds[i];
                            m_entries[j + 15].m_field08 = field08;
                            m_entries[j + 15].m_field0c = field0c;
                            m_entries[j + 15].m_field10 = field10;
                            m_entries[j + 15].m_field14 = field14;
                        }
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    return;
                }
            }
        }
    }
}
