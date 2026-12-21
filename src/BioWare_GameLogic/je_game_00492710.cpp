// Function: je_game_00492710
// Address:  0x00492710 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T02:14:15.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492710
/*
 * Notes:
 * Jade Empire script command sub_492710 (registered at dispatch slot 0xC08 in the script command table) implements a two-operand object command. It loads the script stack from g_app->stack at offset 0x9C of the application singleton, pops a type-6 value into v9 and a type-3 value into v8, and returns -100 if either pop fails. It then resolves the object handle with g_app->objMgr at offset 0xA0, checks that the object exists, has a non-null creature pointer from vtable slot 0x18, and that vtable slot 0x28 returns zero. On success, it writes the low 16 bits of v8 into the creature's priority field at offset 0x4F0 (clamped by sub_4B8240 to 0..9) and mirrors that value through the combat block at offset 0x620, calls sub_436A60 with two 4-byte Handle temporaries (v9 and zero) and an integer payload to set up combat script parameters, then invokes sub_439880 on the same combat block to reset the script probability state. The Handle wrapper must be passed by value with an inlined copy constructor so MSVC 2003 emits the stack-slot construction sequence seen in the target.
 */

struct ScriptStack
{
    int pop6(int* out);
    int pop3(int* out);
};

struct Thing;
struct Obj;

struct ObjMgr
{
    Obj* resolve(int* id);
};

struct Handle
{
    int value;
    explicit Handle(int v) : value(v) {}
    Handle(const Handle& other) : value(other.value) {}
};

struct Combat
{
    int setup(Handle a, Handle b, int c);
    void reset();
};

struct Thing
{
    char pad0[0x4f0];
    unsigned short prio;
    char pad1[0x620 - 0x4f2];
    Combat* combat;

    void setPrio(unsigned short v);
};

struct Obj
{
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual Thing* getThing();
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int cond();
};

struct App
{
    char pad[0x9c];
    ScriptStack* stack;
    ObjMgr* objMgr;
};

extern App* g_app;

extern "C" int __stdcall sub_492710(int unused1, int unused2)
{
    ScriptStack* stack = g_app->stack;
    int v8 = 0;
    int v9;
    if (!stack->pop6(&v9))
        return -100;
    if (!stack->pop3(&v8))
        return -100;

    int v10 = v9;
    ObjMgr* mgr = g_app->objMgr;
    Obj* obj = mgr->resolve(&v10);
    if (obj && obj->getThing() && !obj->cond())
    {
        obj->getThing()->setPrio((unsigned short)v8);
        obj->getThing()->combat->setup(Handle(v9), Handle(0), 0);
        obj->getThing()->combat->reset();
    }
    return 0;
}
