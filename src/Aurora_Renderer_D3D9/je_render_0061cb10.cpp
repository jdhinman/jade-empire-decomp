// Function: je_render_0061cb10
// Address:  0x0061cb10 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:00.237Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061cb10
/*
 * Notes:
 * Renderer destructor for a polymorphic object whose scalar deleting destructor is 0x0061caf0. The body writes the derived vtable and then operator-deletes four owned buffers in the order +0x44, +0x48, +0x40, +0x50. MSVC combined the four cdecl cleanups into a single add esp,0x10. After the body, the base destructor at 0x0061af40 runs. The pointers are not null-checked individually because delete already accepts null, and they are not cleared afterwards. A dword of POD sits at +0x4c between the third and fourth pointers. Mods that share these buffers with another owner must null the slots before destruction. The free order is source order, not address order, so it is a useful signature when identifying this class in other builds.
 */

class Base_0061cb10 {
public:
    virtual ~Base_0061cb10();
    unsigned char pad[0x40 - 4];
};
class Cls_0061cb10 : public Base_0061cb10 {
public:
    void* m_p40;
    void* m_p44;
    void* m_p48;
    unsigned char pad4c[4];
    void* m_p50;
    virtual ~Cls_0061cb10();
};
Cls_0061cb10::~Cls_0061cb10() {
    delete m_p44;
    delete m_p48;
    delete m_p40;
    delete m_p50;
}
