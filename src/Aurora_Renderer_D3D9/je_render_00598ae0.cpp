// Function: je_render_00598ae0
// Address:  0x00598ae0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:45.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598ae0
/*
 * Notes:
 * Renderer resource destructor for a polymorphic object derived from the base destroyed by 0x0061af40. It installs the derived vtable, then releases two heap buffers whose pointers live at +0x38 and +0x3c. The pointers are not nulled after free, so a second destruction would double-free; callers must destroy once. There is no null check in this frame, matching delete of a raw buffer pointer as compiled here. EH state 0 covers the frees so a throw still runs the base destructor. Callers 0x00598ac0 is the scalar deleting wrapper. Sibling destructors 0x00598b60 and 0x0061ca50 share the same layout and base, differing only by vtable identity. Mods that reuse the +0x38/+0x3c slots must free them with the same allocator. The base occupies +0x00 through +0x37, including the vtable at +0x00.
 */

class Base_00598ae0 {
public:
    virtual ~Base_00598ae0();
    unsigned char pad[0x34];
};
class Cls_00598ae0 : public Base_00598ae0 {
public:
    void* m_pA;
    void* m_pB;
    virtual ~Cls_00598ae0();
};
Cls_00598ae0::~Cls_00598ae0() {
    delete m_pA;
    delete m_pB;
}
