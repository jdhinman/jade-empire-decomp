// Function: je_ai_0042b750
// Address:  0x0042b750 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:55:38.575Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042b750
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp, 174 bytes, __thiscall with no stack arguments, 12-byte local frame. The method updates an agent: (1) sets the flag at this+0x22c; (2) reads the 64-bit global tick counter at 0x76c918 and writes counter+0x3f to this+0x230 (low dword) and this+0x234 (high dword) - a deadline/timestamp used by the AI or animation scheduler; (3) zero-initializes a local Vector3; (4) calls g_pMgr(0x76c924)->0xa0->MethodA with a 4-byte handle value copied from the global at 0x75b394, int 1, int 0, float -1.0f, float -1.0f, int 0; (5) calls g_pMgr->0xb4->MethodB with int 0, float 0.5f, float 1.5f and the local Vector3 passed by value as the last argument. The handle's copy ctor guards self-assignment against the global instance, so the compiler reserves the argument slot with a dead push and then conditionally overwrites it with the global's value. The Vector3 argument area is reserved first because it is the last parameter; both callees are thiscall and clean the full 0x18 bytes.
 */

struct Vector3 { float x, y, z; };

struct X {
    int v;
    X() {}
    X(const X& o) { if (this != &o) v = o.v; }
};

extern X g_x;
extern unsigned __int64 g_timer;
extern struct Mgr* g_pMgr;

struct A0 {
    void MethodA(X x, int a, int b, float c, float d, int e);
};

struct B4 {
    void MethodB(int a, float b, float c, Vector3 v);
};

struct Mgr {
    char pad[0xa0];
    A0* pA0;
    char pad2[0x10];
    B4* pB4;
};

struct CAgent {
    char pad[0x22c];
    int f22c;
    int f230;
    int f234;

    void Method();
};

void CAgent::Method() {
    f22c = 1;
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    unsigned __int64 deadline = g_timer + 0x3f;
    f230 = (int)deadline;
    f234 = (int)(deadline >> 32);
    g_pMgr->pA0->MethodA(g_x, 1, 0, -1.0f, -1.0f, 0);
    g_pMgr->pB4->MethodB(0, 0.5f, 1.5f, v);
}
