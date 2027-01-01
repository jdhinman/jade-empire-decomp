// Function: je_render_0060bc20
// Address:  0x0060bc20 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:30.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060bc20
/*
 * Notes:
 * DerivedA destructor selected by the 0x0060c6c0 deletion dispatcher when the secondary-base flag is set and vtable slot 0 reports type A. It writes the derived vtable, deletes owned buffers at +0x4c and +0x50, and calls base destructor 0x0060bab0. The larger base (pointers at +0x4c rather than +0x38) is the layout difference from the 0x00598ae0 family. Pointers are not nulled. EH state 0 covers the frees. Caller is 0x0060c6c0, which then frees the object. Mods that extend DerivedA must keep those two buffer slots or this destructor will leak or free the wrong addresses. Sibling DerivedB uses 0x0060bab0 directly according to the dispatcher notes.
 */

class Base_0060bc20 {
public:
    virtual ~Base_0060bc20();
    unsigned char pad[0x48];
};
class Cls_0060bc20 : public Base_0060bc20 {
public:
    void* m_pA;
    void* m_pB;
    virtual ~Cls_0060bc20();
};
Cls_0060bc20::~Cls_0060bc20() {
    delete m_pA;
    delete m_pB;
}
