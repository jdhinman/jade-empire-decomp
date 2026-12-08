// Function: je_game_0047ed40
// Address:  0x0047ed40 (652 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:05:31.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047ed40
/*
 * Notes:
 * Factory and registration helper used by the game logic layer. Signature is a BioWare-style class method (this in ECX, two stack arguments, ret 8). The second argument is unused. Steps: (1) it calls the global object manager's validation function at manager offset 0x9c, passing the address of an out local; a zero return aborts with -100 (0xffffff9c). (2) It translates the caller's type tag 0x303..0x306 into a class id 0x16..0x19 using a four-entry jump table; anything else yields id 0. (3) It creates an object through the factory at manager offset 0xa0 with (id, 0). (4) It copies this->field8 (+0x8 of the host object) into a temporary, passes its address to an initializer, sets bit flags 0x18 in the byte at +0xa of the new object, and calls a second initializer with (0, local). (5) It tries to register the object via the manager's Add function; a zero return sets the result to -99 (0xffffff9d). (6) It destroys and deletes the object and returns 0 or the error code. Modders can hook this to intercept or redirect creation of the four object classes by tag, or to duplicate the registration call with their own object.
 */

struct Obj;

struct Mgr9c {
    int Some(int* p);
    int Add(int z, Obj* o);
};

struct MgrA0 {
    Obj* Create(int id, int z);
};

struct Global {
    char pad0[0x9c];
    Mgr9c* p9c;
    MgrA0* pA0;
};

extern Global* g_mgr;

struct Obj {
    char pad0[0xa];
    unsigned char flagsA;
    char pad2[0x10 - 0xa - 1];
    void Method2(int* p);
    void Method3(int a, int b);
    void Method4();
};

struct Host {
    char pad0[0x8];
    int field8;
    int Method(int type, int unused);
};

int Host::Method(int type, int unused)
{
    int local = 0;
    Mgr9c* p = g_mgr->p9c;
    if (p->Some(&local) == 0)
        return -100;

    int id = 0;
    switch (type) {
    case 0x303: id = 0x16; break;
    case 0x304: id = 0x17; break;
    case 0x305: id = 0x18; break;
    case 0x306: id = 0x19; break;
    }

    Obj* obj = g_mgr->pA0->Create(id, 0);
    {
        int tmp = field8;
        obj->Method2(&tmp);
    }
    obj->flagsA |= 0x18;
    obj->Method3(0, local);
    int result = 0;
    if (p->Add(result, obj) == 0)
        result = -99;
    obj->Method4();
    delete obj;
    return result;
}
