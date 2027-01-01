// Function: je_crt_004f9fa0
// Address:  0x004f9fa0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:47:30.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9fa0
/*
 * Notes:
 * This destructor belongs to a polymorphic object derived from the base destroyed by 0x004d8da0. The derived body is empty, so the listing is the compiler teardown. The list member at +0x88 is destroyed first through 0x004e1aa0. Next the pointer wrapper at +0x54 frees its heap block if the pointer is non-null, then the wrapper at +0x48 does the same, and finally the base destructor runs. Neither pointer is cleared after free, so this object must not be destroyed twice. EH state starts at 2 and steps down before each member teardown. The function is thiscall with no stack arguments and a plain ret. Mods that take ownership of either heap block must clear the corresponding slot before this destructor runs, otherwise the block will be freed here. The two wrappers are independent: a null pointer skips only that free.
 */

extern void __cdecl je_free(void* p);
struct Base4d8da0 {
    virtual ~Base4d8da0();
    char pad[0x44];
};
struct PtrFree {
    void* m_p;
    ~PtrFree() {
        if (m_p != 0) {
            je_free(m_p);
        }
    }
};
struct List4e1aa0 {
    char data[4];
    ~List4e1aa0();
};
struct Obj4f9fa0 : Base4d8da0 {
    PtrFree m_p48;
    char pad4c[0x54 - 0x4c];
    PtrFree m_p54;
    char pad58[0x88 - 0x58];
    List4e1aa0 m_list;
    virtual ~Obj4f9fa0();
};
Obj4f9fa0::~Obj4f9fa0() {}
