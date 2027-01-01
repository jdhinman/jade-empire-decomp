// Function: je_crt_004f9650
// Address:  0x004f9650 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:44:58.920Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9650
/*
 * Notes:
 * Virtual destructor for a polymorphic runtime object derived from the base whose destructor is 0x004d8da0. The body is empty, so the listing is entirely compiler-generated teardown. After writing the derived vtable, MSVC destroys the member at +0x1dc, then the string-like member at +0x1d0, then the large member at +0x68, and finally calls the base destructor. EH states step 2,1,0,-1 across those four unwindable subobjects. The parent scalar deleting destructor at 0x004f9a70 calls this function and optionally frees the storage. Mods that add members must insert them consistently in both constructor and destructor; the three member offsets are the stable layout landmarks. Because the destructor is virtual, deleting through a base pointer will still reach this teardown.
 */

class Base_004f9650 {
public:
    virtual ~Base_004f9650();
    unsigned char pad[0x68 - 4];
};
class Mem68_004f9650 {
public:
    ~Mem68_004f9650();
    unsigned char pad[0x1d0 - 0x68];
};
class Mem1d0_004f9650 {
public:
    ~Mem1d0_004f9650();
    unsigned char pad[0x1dc - 0x1d0];
};
class Mem1dc_004f9650 {
public:
    ~Mem1dc_004f9650();
};
class Cls_004f9650 : public Base_004f9650 {
public:
    Mem68_004f9650 m68;
    Mem1d0_004f9650 m1d0;
    Mem1dc_004f9650 m1dc;
    virtual ~Cls_004f9650();
};
Cls_004f9650::~Cls_004f9650() {}
