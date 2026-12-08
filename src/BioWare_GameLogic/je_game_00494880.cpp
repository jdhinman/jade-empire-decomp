// Function: je_game_00494880
// Address:  0x00494880 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T23:06:39.620Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494880
/*
 * Notes:
 * BioWare Odyssey manager dispatch helper. g_pMgr (dword_76C924) is the global logic manager; +0x9c is the id source service, +0xa0 the object queue. The function reads an id and a second dword through two thiscall getters on the id source (both return int; zero means failure and maps to -100). The first id is copied to a key and looked up in the queue; the returned object is guarded by vtable slot +0x18 (non-null result) and slot +0x28 (must be zero), then slot +0x18 is called again and the low byte of the second getter output is written to object field +0x648. This models a per-frame event post: the byte is a flag value and +0x648 a state dword on the looked-up object. Calling convention is __stdcall with two unused stack arguments (ret 8).
 */

#include "je_common.h"

struct Field648 {
    char pad[0x648];
    int m_value;
};

struct CObject {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual Field648* Get();  // vtable +0x18
    virtual int v7();         // +0x1c
    virtual int v8();         // +0x20
    virtual int v9();         // +0x24
    virtual int v10();        // +0x28
};

struct IdSource {
    int GetA(int* out);
    int GetB(int* out);
};

struct Queue {
    CObject* Lookup(int* key);
};

struct Manager {
    char pad[0x9c];
    IdSource* m_pIdSource;
    Queue* m_pQueue;
};

extern Manager* g_pMgr;

int __stdcall sub_494880(int a1, int a2) {
    IdSource* src = g_pMgr->m_pIdSource;
    int v5 = 0;
    int v6;
    int v7;

    if (src->GetA(&v6) == 0) return -100;
    if (src->GetB(&v5) == 0) return -100;

    v7 = v6;
    Queue* q = g_pMgr->m_pQueue;
    CObject* obj = q->Lookup(&v7);
    if (obj != 0 && obj->Get() != 0 && obj->v10() == 0) {
        int b = (unsigned char)v5;
        obj->Get()->m_value = b;
    }
    return 0;
}
