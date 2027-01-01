// Function: je_crt_00561320
// Address:  0x00561320 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:31.883Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00561320
/*
 * Notes:
 * This is the non-virtual destructor for a composite runtime/UI object. Layout: base subobject occupies +0x000 through +0x0d3 (destroyed last by the 0x0051e490 base destructor). A 0x1f0-byte mid control sits at +0x0d4 and is destroyed by 0x00513df0. A further tail subobject begins at +0x2c4 and is destroyed first by 0x00523870. The destructor body is empty; MSVC 7.1 /EHsc still emits an fs:0 SEH frame, spills this, and walks EH states 1 -> 0 -> -1 while destroying members in reverse declaration order. There is no vtable write, so the type is not destroyed through a virtual slot here; the scalar deleting wrapper at the caller 0x00561300 is a separate function. Modders extending this object must keep the 0xd4 / 0x1f0 member sizes or the unwind offsets and EH state numbers will drift. Destruction is unconditional: there are no null checks and no heap frees in this function itself.
 */

class Base_00561320 {
public:
    ~Base_00561320();
    unsigned char pad[0xd4];
};
class Mid_00561320 {
public:
    ~Mid_00561320();
    unsigned char pad[0x1f0];
};
class Tail_00561320 {
public:
    ~Tail_00561320();
};
class Cls_00561320 : public Base_00561320 {
public:
    Mid_00561320 m_mid;
    Tail_00561320 m_tail;
    ~Cls_00561320();
};
Cls_00561320::~Cls_00561320() {}
