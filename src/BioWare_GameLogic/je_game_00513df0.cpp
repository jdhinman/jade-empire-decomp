// Function: je_game_00513df0
// Address:  0x00513df0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:37.380Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513df0
/*
 * Notes:
 * This is the destructor of the ubiquitous 0x1f0-byte GUI/game widget that many panel destructors invoke. The widget itself is composite: a 0x98-byte base destroyed by 0x00520810, a 0xc4-byte mid subobject at +0x98 destroyed by 0x00526c80, and a tail subobject at +0x15c destroyed first by 0x005276e0. Total size through the tail start is 0x15c, and the parent stride of 0x1f0 leaves 0x94 bytes for the tail. The destructor body is empty; SEH states 1/0/-1 exist only to unwind the three non-trivial subobjects. Callers include 0x00513e70 and several CRT panel destructors, which is why matching this function unlocks layout checks for those parents. Modders must not reorder the three subobjects. There is no vtable store in this destructor, so it is the non-deleting complete destructor; deleting wrappers live at the call sites.
 */

class Base_00513df0 {
public:
    ~Base_00513df0();
    unsigned char pad[0x98];
};
class Mid_00513df0 {
public:
    ~Mid_00513df0();
    unsigned char pad[0xc4];
};
class Tail_00513df0 {
public:
    ~Tail_00513df0();
};
class Cls_00513df0 : public Base_00513df0 {
public:
    Mid_00513df0 m_mid;
    Tail_00513df0 m_tail;
    ~Cls_00513df0();
};
Cls_00513df0::~Cls_00513df0() {}
