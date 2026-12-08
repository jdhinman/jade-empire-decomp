// Function: je_game_00481b30
// Address:  0x00481b30 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:15:39.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481b30
/*
 * Notes:
 * Purpose: small internal service routine in Jade Empire game logic. It takes a numeric id stored at this+0x8, resolves it through the global logic manager and reports a status code. Inputs: this (ECX, __thiscall) plus two unused stack arguments (ret 0x8). Outputs: EAX = 0 on success, -99 (0xffffff9d) on failure. Behavior: the manager global (ds:0x76c924 in the shipped binary) exposes an id source at +0x9c and a key map at +0xa0. The id is copied to a local and passed by address to CKeyMap::Find; the returned node is null-checked and its virtual slot +0x18 (Get) is called twice - once for the null test, once to read the value at +0x3fc - the usual non-inlined getter pattern. The local value starts at -1 so the id source still receives -1 when either check fails. CIdSource::Set returns int; the ternary turns any non-zero answer into 0 and zero into -99. Invariants: no writes to the object or the manager; the vcall must stay at slot +0x18 (six dummy virtuals model the real base layout); key map at +0xa0, id source at +0x9c. Engine role: part of the manager+id+queue helper family in BioWare_GameLogic.cpp.
 */

#include "je_common.h"

// BioWare_GameLogic: resolve an id through the manager's id source and key map.

struct CIdSource {
    int Set(int v);
};

struct CNode {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual CNode* Get();              // vtable slot +0x18
    char pad000[0x3f8];
    int m_value;                       // +0x3fc
};

struct CKeyMap {
    CNode* Find(int* key);
};

struct CLogicMgr {
    char pad000[0x9c];
    CIdSource* m_pIdSource;            // +0x9c
    CKeyMap* m_pKeyMap;                // +0xa0
};

extern CLogicMgr* g_pLogicMgr;

struct CSelf {
    char pad000[0x8];
    int m_id;                          // +0x8
    int Method(int a1, int a2);
};

int CSelf::Method(int a1, int a2)
{
    CIdSource* pIdSource = g_pLogicMgr->m_pIdSource;
    int id = m_id;
    int value = -1;
    CKeyMap* pKeyMap = g_pLogicMgr->m_pKeyMap;
    CNode* pNode = pKeyMap->Find(&id);

    if (pNode && pNode->Get())
        value = pNode->Get()->m_value;

    return pIdSource->Set(value) ? 0 : -99;
}
