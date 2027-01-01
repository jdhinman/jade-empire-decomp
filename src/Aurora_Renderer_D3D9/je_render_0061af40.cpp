// Function: je_render_0061af40
// Address:  0x0061af40 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:55.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061af40
/*
 * Notes:
 * Virtual destructor for a renderer object that owns three heap blocks. On entry it writes the class vtable, then null-checks and frees the raw pointer at +0x34 through operator delete (je_crt_006b2306). After that body, two pointer-wrapper members at +0x28 and +0x1C run their inline destructors, each null-checking and freeing its block. The reverse order +0x34, +0x28, +0x1C matches declaration order of the wrappers plus the explicit body free of the last raw pointer. EH states walk 1 -> 0 -> -1 because the two wrappers are unwindable members; the +0x34 free happens while state is 1. There is no base destructor call after the members, so this class is the polymorphic root. The derived destructor je_render_0061c980 frees five additional pointers and then calls this routine as its base teardown, so the three offsets here are part of the shared renderer layout. Modders must not reorder +0x1C/+0x28/+0x34 without updating both destructors. Unlike the derived destructor, these frees are null-checked, so a partially constructed object can be destroyed safely. The 8-byte gaps between the pointer slots are POD and are not touched during teardown.
 */

void __cdecl operator delete(void*);
class HeapPtr61af40 {
public:
    void* m_p;
    ~HeapPtr61af40() {
        if (m_p != 0) {
            operator delete(m_p);
        }
    }
};
class Cls0061af40 {
public:
    virtual ~Cls0061af40();
    unsigned char m_pad04[0x1c - 4];
    HeapPtr61af40 m_p1c;
    unsigned char m_pad20[8];
    HeapPtr61af40 m_p28;
    unsigned char m_pad2c[8];
    void* m_p34;
};
Cls0061af40::~Cls0061af40() {
    if (m_p34 != 0) {
        operator delete(m_p34);
    }
}
