// Function: je_crt_004e9850
// Address:  0x004e9850 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:19.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9850
/*
 * Notes:
 * Companion destructor to the object torn down by 0x004e97d0, also reached from the parent cleanup at 0x004ed840. It is __thiscall, returns with a plain ret, and uses an SEH frame only because two members have destructors. The body deletes the owned pointer at +0x28. Implicit member destruction then frees +0x1c and +0x10 through inlined pointer-owner destructors. The 16-byte prefix and the 8-byte gaps between slots are unused POD. Mods that pool or alias these buffers must clear the corresponding slot before this destructor runs, otherwise the inlined null checks will still free the alias. The function does not zero the pointers after freeing, so a second destructor call on the same storage would be unsafe. Layout differences versus 0x004e97d0 are only the slot offsets; the control flow, calling convention and allocator are the same.
 */

class Ptr_004e9850 {
public:
    void* m_p;
    ~Ptr_004e9850();
};
Ptr_004e9850::~Ptr_004e9850() {
    if (m_p != 0) {
        delete m_p;
    }
}
class Cls_004e9850 {
public:
    unsigned char pad00[0x10];
    Ptr_004e9850 m10;
    unsigned char pad14[0x1c - 0x14];
    Ptr_004e9850 m1c;
    unsigned char pad20[0x28 - 0x20];
    void* m_p28;
    ~Cls_004e9850();
};
Cls_004e9850::~Cls_004e9850() {
    if (m_p28 != 0) {
        delete m_p28;
    }
}
