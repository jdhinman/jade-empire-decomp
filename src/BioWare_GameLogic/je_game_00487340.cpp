// Function: je_game_00487340
// Address:  0x00487340 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:46:36.842Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487340
/*
 * Notes:
 * This is a status-mask wrapper in BioWare_GameLogic.cpp. A global singleton (loaded from a fixed data address into EAX) owns two interface objects: at +0xa0 a producer whose Get() returns a large object, and at +0x9c a consumer. The producer's object has an embedded helper at +0x58c whose thiscall method writes an int via an out-parameter (the 4-byte stack slot reserved by push ecx); the consumer then receives that int by value (thiscall, ret 0x8 total for two unused stack args of the wrapper itself). The return value normalizes the consumer's result: neg/sbb/and 0x63/add -99 is the compiler's branchless form of (x != 0) ? 0 : -99, i.e. zero on success and error code -99 (0xffffff9d) on failure. Struct offsets +0x9c/+0xa0 and +0x58c come straight from the target's addressing; the idiom reproduces because the out-param address is materialized before the this-pointer (lea from the still-live EAX return value), which VC7.1 schedules exactly as the target.
 */

struct Inner {
    int Get(int* out);
};

struct BigObj {
    char pad[0x58c];
    Inner inner;
};

struct ObjA {
    BigObj* Get();
};

struct ObjB {
    int Run(int x);
};

struct GlobalObj {
    char pad[0x9c];
    ObjB* second;
    ObjA* first;
};

extern GlobalObj* g_global;

int __stdcall sub_00487340(int unused1, int unused2)
{
    GlobalObj* g = g_global;
    ObjA* a = g->first;
    ObjB* b = g->second;
    BigObj* r = a->Get();
    int v;
    r->inner.Get(&v);
    int s = b->Run(v);
    return s ? 0 : -99;
}
