// Function: je_game_00681850
// Address:  0x00681850 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:21.235Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681850
/*
 * Notes:
 * This empty destructor tears down a game object with a 0x20-byte base and three destructor-bearing members at +0x20, +0x34 and +0x44. Destruction runs in reverse order: +0x44 first at EH state 2, then +0x34 at state 1, then +0x20 at state 0, then the base. The source body is empty; the compiler emits the member destructor calls and the SEH frame. The function is thiscall with no stack arguments and a plain ret. Modders extending this object must keep those member offsets and non-trivial destructors, otherwise the generated unwind states and call order will change.
 */

class Base00681850 {
public:
    ~Base00681850();
    unsigned char pad[0x20];
};
class Mem20_00681850 {
public:
    ~Mem20_00681850();
    unsigned char pad[0x34 - 0x20];
};
class Mem34_00681850 {
public:
    ~Mem34_00681850();
    unsigned char pad[0x44 - 0x34];
};
class Mem44_00681850 {
public:
    ~Mem44_00681850();
};
class Cls00681850 : public Base00681850 {
public:
    Mem20_00681850 m20;
    Mem34_00681850 m34;
    Mem44_00681850 m44;
    ~Cls00681850();
};
Cls00681850::~Cls00681850() {}
