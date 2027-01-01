// Function: je_anim_004053b0
// Address:  0x004053b0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:25.694Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004053b0
/*
 * Notes:
 * Destructor of the 20-byte animation member described by the parent teardown at 0x00469fa0. The body runs delete[] on the array pointer at +0x00: MSVC reads the element count from [ptr-4], calls the vector destructor iterator with element size 0x50, and frees the cookie base. After the body, the pointer-owner at +0x10 is destroyed; its inlined destructor null-checks the buffer and calls operator delete. The three dwords between the array pointer and the owner are POD. The object is non-polymorphic. Mods that allocate the element array with malloc rather than new[] will crash because the count cookie is missing. The owner pointer is not cleared after free, so a second destruction of the same storage is unsafe. EH state 0 covers the delete[] body and becomes -1 before the owner free.
 */

class Elem_004053b0 {
public:
    unsigned char pad[0x50];
    ~Elem_004053b0();
};
class Ptr_004053b0 {
public:
    void* m_p;
    ~Ptr_004053b0();
};
Ptr_004053b0::~Ptr_004053b0() {
    if (m_p != 0) {
        delete m_p;
    }
}
class Cls_004053b0 {
public:
    Elem_004053b0* m_pElems;
    unsigned char pad04[0x10 - 4];
    Ptr_004053b0 m_buf;
    ~Cls_004053b0();
};
Cls_004053b0::~Cls_004053b0() {
    delete[] m_pElems;
}
