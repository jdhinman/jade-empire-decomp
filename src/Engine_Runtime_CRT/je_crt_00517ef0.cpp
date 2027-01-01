// Function: je_crt_00517ef0
// Address:  0x00517ef0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:14.872Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517ef0
/*
 * Notes:
 * Widget17ef0 constructor builds the 0x2c4-byte GUI control used by several CRT panels. It first runs the 0xa8-byte base constructor, writes the derived vtable, then constructs two 0xc4-byte members at +0xa8 and +0x16c and a 0x94-byte tail member at +0x230. EH states advance 0,1,2 as each member becomes live. Modders must keep those offsets; the matching destructor tears the same members down in reverse. The empty constructor body is intentional. Replacing the vtable pointer without running this constructor leaves the member controls uninitialized.
 */

class Base17ef0 {
public:
    virtual ~Base17ef0();
    char data[0xa4];
    Base17ef0();
};
class MemA17ef0 {
public:
    char data[0xc4];
    MemA17ef0();
    ~MemA17ef0();
};
class MemC17ef0 {
public:
    char data[0x94];
    MemC17ef0();
    ~MemC17ef0();
};
class Widget17ef0 : public Base17ef0 {
public:
    MemA17ef0 m_a;
    MemA17ef0 m_b;
    MemC17ef0 m_c;
    Widget17ef0();
};
Widget17ef0::Widget17ef0() {}
