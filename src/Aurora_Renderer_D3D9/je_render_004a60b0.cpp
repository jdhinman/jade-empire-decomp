// Function: je_render_004a60b0
// Address:  0x004a60b0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:23.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a60b0
/*
 * Notes:
 * Renderer destructor for an object that owns a C++ array of 20-byte records and a string-like member at offset 0. The body runs delete[] on the pointer at +0x20: MSVC loads the element count from [ptr-4], calls the vector destructor iterator with element size 0x14 and the element destructor, then frees the cookie base. The pointer is then stored back as null. After the body, the string member at +0x00 is destroyed, which is why the last call uses this itself as ECX. The 8-byte gap between the 12-byte string and the array pointer is POD. Mods that allocate the array with malloc instead of new[] will crash in the vector destructor iterator because the count cookie will be missing. Leaving a dangling pointer at +0x20 after an external free is also unsafe because this destructor always delete[]s a non-null slot. The object is non-polymorphic; there is no vtable write.
 */

class Str_004a60b0 {
public:
    ~Str_004a60b0();
    unsigned char pad[12];
};
class Elem_004a60b0 {
public:
    unsigned char pad[0x14];
    ~Elem_004a60b0();
};
class Cls_004a60b0 {
public:
    Str_004a60b0 m_str;
    unsigned char pad0c[0x20 - 12];
    Elem_004a60b0* m_pElems;
    ~Cls_004a60b0();
};
Cls_004a60b0::~Cls_004a60b0() {
    delete[] m_pElems;
    m_pElems = 0;
}
