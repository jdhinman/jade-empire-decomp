// Function: je_crt_00519980
// Address:  0x00519980 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:47:27.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519980
/*
 * Notes:
 * This copy constructor duplicates a runtime object whose first 0x30 bytes are a base subobject copied by the base copy constructor at 0x00519830. After that copy, two 12-byte nested members at +0x30 and +0x3c are copy-constructed through 0x00653540. Those nested members own resources and have destructors, which is why the SEH frame writes state 0 after the first nested copy and state 1 after the second. The trailing fields are plain data: a dword at +0x48 and a 12-byte triple at +0x4c copied as three integer moves. The constructor is thiscall, takes the source object by const reference, returns this in EAX, and ends with ret 4. Mods that clone this object must copy the nested members through their copy constructors rather than memcpy, otherwise the owned buffers will be double-freed. If the second nested copy throws, SEH destroys the first nested member and the base.
 */

struct Nested519980 {
    unsigned a, b, c;
    Nested519980(const Nested519980& o);
    ~Nested519980();
};
struct Vec3i {
    int x, y, z;
};
struct Base519830 {
    char data[0x30];
    Base519830(const Base519830& o);
    ~Base519830();
};
struct Obj519980 : Base519830 {
    Nested519980 m_a;
    Nested519980 m_b;
    int m_n48;
    Vec3i m_v;
    Obj519980(const Obj519980& o);
};
Obj519980::Obj519980(const Obj519980& o)
    : Base519830(o), m_a(o.m_a), m_b(o.m_b) {
    m_n48 = o.m_n48;
    m_v = o.m_v;
}
