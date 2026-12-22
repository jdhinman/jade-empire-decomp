// Function: je_game_0048b430
// Address:  0x0048b430 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T12:55:35.137Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048b430
/*
 * Notes:
 * This function is a __stdcall helper that queries a manager object for the current selector mode via Check(&mode); if the query fails it returns -100. It then obtains a wrapper through g2->getter->Get(), reaches the object at wrapper+0x1c8, and invokes virtual slot 0xa4 with four int output pointers. A switch on mode chooses one of the four outputs, with a default that reports an error through g3->logger->Report at line marker 0x3ec9 when mode >= 4 and falls back to zero. Finally it calls manager->Apply(selected) and returns 0 on success or -99 on failure. Keeping value volatile forces MSVC to store the switch result in the stack slot at [esp+4], which matches the target instruction selection and register allocation exactly across both compiler passes.
 */

#include "je_common.h"

struct Manager {
    int Check(int* out);
    int Apply(int value);
};

struct Logger {
    void Report(int line, const char* file, const char* message);
};

struct Global1 {
    char pad0[0x9c];
    Manager* manager;
};

struct Global2 {
    char pad0[0xa0];
    struct Getter* getter;
};

struct Global3 {
    char pad0[8];
    Logger* logger;
};

struct Obj {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int v30();
    virtual int v31();
    virtual int v32();
    virtual int v33();
    virtual int v34();
    virtual int v35();
    virtual int v36();
    virtual int v37();
    virtual int v38();
    virtual int v39();
    virtual int v40();
    virtual int Read(int* a, int* b, int* c, int* d);
};

struct Wrapper {
    char pad0[0x1c8];
    Obj* obj;
};

struct Getter {
    Wrapper* Get();
};

extern Global1* g1;
extern Global2* g2;
extern Global3* g3;

int __stdcall Compute(int a0, int a1)
{
    volatile int value;
    int mode;
    int o0;
    int o1;
    int o2;
    int o3;

    Manager* manager = g1->manager;
    if (!manager->Check(&mode))
        return -100;

    Wrapper* wrapper = g2->getter->Get();
    Obj* obj = wrapper->obj;
    obj->Read(&o0, &o1, &o2, &o3);

    switch (mode) {
    case 0:
        value = o0;
        break;
    case 1:
        value = o1;
        break;
    case 2:
        value = o2;
        break;
    case 3:
        value = o3;
        break;
    default:
        if (mode >= 4)
            g3->logger->Report(0x3ec9, "", "");
        value = 0;
        break;
    }

    return manager->Apply(value) ? 0 : -99;
}
