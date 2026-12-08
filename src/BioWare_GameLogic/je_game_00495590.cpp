// Function: je_game_00495590
// Address:  0x00495590 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:14:38.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00495590
/*
 * Notes:
 * Behavioral summary: a small game-logic update predicate. It copies the object's id field (this+0x8) into a local, then asks the global logic manager's queue (global ds:0x76c924, field +0xa0) to resolve that id to an entity object. If the lookup succeeds and the entity's Check() virtual (vtable slot 0x7c) reports success, Check() is called a second time and the returned structure's field at +0x108 becomes the candidate status; otherwise the status stays -1. The status is finally handed to the manager's validator service (same global, field +0x9c), whose return value is normalized with the `x ? 0 : -99` mask (neg/sbb/and 0x63/add -99): zero means OK, -99 means validation failed. Invariants: both services are read from one global pointer held in eax, the id local is only used through its address, and the two Check() calls are not CSE'd because the second result is dereferenced. __thiscall member with two unused stack args explains `ret 8`.
 */

#include "je_common.h"

struct CCheckResult {
    char pad[0x108];
    int m_value;
};

struct CObject {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual CCheckResult* Check();
};

struct IQueue {
    CObject* Lookup(int* pId);
};

struct IValidator {
    int Validate(int value);
};

struct CLogicMgr {
    char pad[0x9c];
    IValidator* m_pValidator;
    IQueue* m_pQueue;
};

extern CLogicMgr* g_pLogicMgr;

struct CAgent {
    char pad[8];
    int m_id;
    int Update(int a2, int a3);
};

int CAgent::Update(int a2, int a3)
{
    int result = -1;
    IValidator* v = g_pLogicMgr->m_pValidator;
    int id = m_id;
    IQueue* q = g_pLogicMgr->m_pQueue;
    CObject* o = q->Lookup(&id);
    if (o && o->Check())
        result = o->Check()->m_value;
    return v->Validate(result) ? 0 : -99;
}
