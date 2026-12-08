// Function: je_anim_004ec900
// Address:  0x004ec900 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T05:03:18.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ec900
/*
 * Notes:
 * Purpose (Animation_Skeleton.cpp, __thiscall member): walks a container stored at this+0x550 and counts entries that resolve. For each outer element (fetched with GetAt(i, 1) - the second argument is the engine's bounds/type flag), it skips null elements and elements whose +0x1b8 inner container is null, then iterates that inner container (its element count lives at +0x28, unlike the outer count at +0). Each inner index j is turned into a 4-byte key by InnerList::Make(&key, j); the key is looked up through a manager reached from a global object (g_app + 0xa0) with Mgr::Find(pk). When the lookup returns non-null, the member predicate Check(found) is called on this and the return counter is incremented on success. Returns the counter (0 for an empty or all-null chain).
 * Invariants: the outer list pointer is re-read from this+0x550 every iteration (calls can mutate it); the inner list is re-read from elem+0x1b8 after every call for the same reason; the key local is uninitialized before Make fills it.
 * Compiler idiom (MSVC .NET 2003, /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope, /G7 pass): the manager pointer must be materialized into a local BEFORE the Make call (Mgr* m = g_app->mgr;). That forces the load to be hoisted, gives the manager edi, and spills this to the frame; the target prologue (sub esp,0xc, push ebp/push edi, late push ebx/esi) then reproduces exactly. Writing g_app->mgr->Find(...) inline instead keeps this in ebp and only reaches ~46% locally.
 */

struct InnerList {
    char pad[0x28];
    int count;
    int* Make(int* out, int idx);
};

struct Elem {
    char pad[0x1b8];
    InnerList* list;
};

struct OuterList {
    int count;
    Elem* GetAt(int idx, int flag);
};

struct Mgr {
    int* Find(int* key);
};

struct App {
    char pad[0xa0];
    Mgr* mgr;
};

extern App* g_app;

struct This {
    char pad[0x550];
    OuterList* list;
    int Check(int* r);
    int Run();
};

int This::Run() {
    int count = 0;
    for (int i = 0; i < list->count; i++) {
        Elem* e = list->GetAt(i, 1);
        if (!e)
            continue;
        if (!e->list)
            continue;
        for (int j = 0; j < e->list->count; j++) {
            int key;
            Mgr* m = g_app->mgr;
            int* pk = e->list->Make(&key, j);
            int* found = m->Find(pk);
            if (found && Check(found))
                count++;
        }
    }
    return count;
}
