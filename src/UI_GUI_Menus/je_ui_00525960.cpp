// Function: je_ui_00525960
// Address:  0x00525960 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:08.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525960
/*
 * Notes:
 * Empty virtual destructor for a large GUI panel whose base is 0x2C4 bytes and whose three derived members sit at +0x2C4, +0x388, and +0x44C. The two middle members are 0xC4-byte widgets destroyed by je_crt_00526c80; the tail member is destroyed by the same helper or a sibling, and the base destructor is je_crt_00517f60. Because the destructor body is empty, MSVC 2003 writes the derived vtable, sets EH state 2, and destroys members in reverse declaration order before calling the base destructor at state -1. The paired constructor is je_ui_00525a20, which builds the same three members after the base constructor je_crt_00517ef0 and then clears +0x510. Callers include je_ui_00525aa0, je_ui_00535030, je_crt_00555c20, and je_crt_00583850; the last of those notes a WidgetD at +0x2F30 whose destructor is this function, so the panel is embedded in a larger options screen. Modders inserting another 0xC4 widget must update both constructor and destructor; otherwise EH state numbers and the +0x510 field will shift. The 0x2C4 base size is required for the first derived member offset.
 */

class Base00525960 {
public:
    virtual ~Base00525960();
    unsigned char m_pad[0x2c4 - 4];
};
class Mem00525960 {
public:
    ~Mem00525960();
    unsigned char m_pad[0xc4];
};
class Tail00525960 {
public:
    ~Tail00525960();
};
class Cls00525960 : public Base00525960 {
public:
    Mem00525960 m_a;
    Mem00525960 m_b;
    Tail00525960 m_c;
    virtual ~Cls00525960();
};
Cls00525960::~Cls00525960() {}
