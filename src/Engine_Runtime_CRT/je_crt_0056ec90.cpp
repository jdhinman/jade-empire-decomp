// Function: je_crt_0056ec90
// Address:  0x0056ec90 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:33.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056ec90
/*
 * Notes:
 * Non-virtual destructor of a composite panel-like object whose base is 0xd8 bytes rather than the more common 0xd4, which usually means the base already carries a vtable or a 4-byte header field. Two identical 0x1f0-byte child controls live at +0x0d8 and +0x2c8. Teardown order is reverse declaration order: +0x2c8 first, then +0x0d8, then the base at +0x000 via 0x0051e490. Both children share destructor 0x00513df0, so they are the same widget type. MSVC /EHsc emits the SEH frame even though the destructor body is empty, with states 1, 0, then -1. The caller 0x0056ec70 is the scalar deleting destructor wrapper. Mods that insert fields must preserve the 0x1f0 stride or the second child will be destroyed at the wrong address. No heap ownership is released in this function; child destructors own their internals.
 */

class Base_0056ec90 {
public:
    ~Base_0056ec90();
    unsigned char pad[0xd8];
};
class Mid_0056ec90 {
public:
    ~Mid_0056ec90();
    unsigned char pad[0x1f0];
};
class Cls_0056ec90 : public Base_0056ec90 {
public:
    Mid_0056ec90 m_a;
    Mid_0056ec90 m_b;
    ~Cls_0056ec90();
};
Cls_0056ec90::~Cls_0056ec90() {}
