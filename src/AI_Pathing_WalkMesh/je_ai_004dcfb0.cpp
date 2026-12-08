// Function: je_ai_004dcfb0
// Address:  0x004dcfb0 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T23:09:43.774Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004dcfb0
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp state-update method on a pathing agent object. Layout: +0x00 pointer to a virtual target/manager object (its m_8 at +0x08 is the current target id); +0x74 holder pointer with a virtual slot 0 and a Release(void*) method; +0x78 pending handle id; +0x7c..+0x90 a flags/id block where +0x84 is a -1 sentinel. Behaviour: (1) if the target object reports a valid state via vtable +0x18 and vtable +0x7c is set, cancel by calling +0x7c again and routing its result into Target::Method(-1) - the -1 is pushed before the second virtual call because it is the stack argument of Method, not of the virtual; (2) a pending handle of -1 means idle, return 0; (3) a handle that no longer matches the target id is looked up through the global app object's checker (global pointer whose member +0xa0 is the checker) using a stack local as key, and a hit is reset with the target id then cleared to -1, returning 1; (4) a matching handle releases the holder with Release(m_p0), clears +0x7c/+0x80/+0x88/+0x90, sets +0x84 = -1, calls the holder's virtual slot 0 with 1, clears +0x74 and returns 1. The return value is a success flag in EAX; each block ends in its own ret, which is why the epilogue repeats.
 */

#include "je_common.h"

struct Inner;

// Object returned by Inner::V31(); only its Method is used here.
struct Target
{
    void Method(int v);
};

// The object behind Self::m_p0. Only slots +0x18 and +0x7c are called.
struct Inner
{
    virtual int  V00();
    virtual int  V01();
    virtual int  V02();
    virtual int  V03();
    virtual int  V04();
    virtual int  V05();
    virtual int  V06();      // +0x18
    virtual int  V07();
    virtual int  V08();
    virtual int  V09();
    virtual int  V10();
    virtual int  V11();
    virtual int  V12();
    virtual int  V13();
    virtual int  V14();
    virtual int  V15();
    virtual int  V16();
    virtual int  V17();
    virtual int  V18();
    virtual int  V19();
    virtual int  V20();
    virtual int  V21();
    virtual int  V22();
    virtual int  V23();
    virtual int  V24();
    virtual int  V25();
    virtual int  V26();
    virtual int  V27();
    virtual int  V28();
    virtual int  V29();
    virtual int  V30();
    virtual Target* V31();   // +0x7c

    int m_4;                 // +0x04
    int m_8;                 // +0x08
};

// Lookup result: a virtual V00 plus a Reset.
struct Node
{
    virtual void V00(int v);

    int Reset(int v);
};

// Component reached through the global app object at +0xa0.
struct Checker
{
    Node* Check(int* key);
};

struct App
{
    char     m_pad[0xa0];
    Checker* m_pChecker;     // +0xa0
};

extern App* g_pApp;

// The object stored at Self::m_74.
struct Holder
{
    virtual void V00(int v);

    void Release(void* arg);
};

struct Self
{
    Inner*  m_p0;            // +0x00
    char    m_pad[0x70];      // +0x04
    Holder* m_74;            // +0x74
    int     m_78;            // +0x78
    int     m_7c;            // +0x7c
    int     m_80;            // +0x80
    int     m_84;            // +0x84
    int     m_88;            // +0x88
    int     m_8c;            // +0x8c
    int     m_90;            // +0x90

    int Method();
};

int Self::Method()
{
    if (m_p0->V06() != 0)
    {
        Inner* p = m_p0;
        if (p->V31() != 0)
            p->V31()->Method(-1);
    }

    int v = m_78;
    if (v == -1)
        return 0;
    if (v != m_p0->m_8)
    {
        int key = v;
        Checker* c = g_pApp->m_pChecker;
        Node* n = c->Check(&key);
        if (n != 0)
        {
            n->Reset(m_p0->m_8);
            m_78 = -1;
        }
        return 1;
    }
    if (m_74 == 0)
        return 0;
    m_74->Release(m_p0);
    m_7c = 0;
    m_80 = 0;
    m_84 = -1;
    m_88 = 0;
    m_90 = 0;
    if (m_74 != 0)
        m_74->V00(1);
    m_74 = 0;
    return 1;
}
