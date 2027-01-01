// Function: je_anim_004e60a0
// Address:  0x004e60a0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:56.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e60a0
/*
 * Notes:
 * Animation/skeleton default constructor returning this in EAX. Member layout: 0x1c-byte string-like object at +0x00 constructed by 0x00653480; 0x24-byte object at +0x1c also constructed by 0x00653480; dword at +0x40 initialized from a global default; 0x24-byte resource object at +0x44 constructed by 0x00654d20; another 0x1c-byte 0x00653480 object at +0x68. The +0x40 store sits in the initializer list so it runs after +0x1c and before +0x44. EH states advance after each unwindable 0x00653480 member; the resource member has a trivial destructor so it does not bump the state. The first two members and the last member own whatever 0x00653480 allocates, so their destructors must run if a later constructor throws. Mods that change the default at the global will affect every newly constructed instance. The constructor takes no stack arguments.
 */

class Str_004e60a0 {
public:
    unsigned char pad[0x1c];
    Str_004e60a0();
    ~Str_004e60a0();
};
class MidStr_004e60a0 {
public:
    unsigned char pad[0x24];
    MidStr_004e60a0();
    ~MidStr_004e60a0();
};
class Res_004e60a0 {
public:
    unsigned char pad[0x24];
    Res_004e60a0();
};
extern unsigned int g_nDefault_004e60a0;
class Cls_004e60a0 {
public:
    Str_004e60a0 m_a;
    MidStr_004e60a0 m_b;
    unsigned int m_nField;
    Res_004e60a0 m_res;
    Str_004e60a0 m_c;
    Cls_004e60a0();
};
Cls_004e60a0::Cls_004e60a0() : m_nField(g_nDefault_004e60a0) {}
