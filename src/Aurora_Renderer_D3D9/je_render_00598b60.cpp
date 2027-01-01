// Function: je_render_00598b60
// Address:  0x00598b60 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:28.036Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598b60
/*
 * Notes:
 * Sibling of 0x00598ae0. Polymorphic renderer object destructor that writes its own vtable, deletes the heap buffers at +0x38 and +0x3c, and finishes with base destructor 0x0061af40. Pointers are not nulled after free. EH state 0 covers the two frees. Caller 0x00598b40 is the scalar deleting wrapper. The three siblings 0x00598ae0, 0x00598b60, and 0x0061ca50 share layout and differ by vtable. Mods should treat +0x38 and +0x3c as owned allocations from the same CRT delete path. Double destruction is unsafe because the pointers remain dangling.
 */

class Base_00598b60 {
public:
    virtual ~Base_00598b60();
    unsigned char pad[0x34];
};
class Cls_00598b60 : public Base_00598b60 {
public:
    void* m_pA;
    void* m_pB;
    virtual ~Cls_00598b60();
};
Cls_00598b60::~Cls_00598b60() {
    delete m_pA;
    delete m_pB;
}
