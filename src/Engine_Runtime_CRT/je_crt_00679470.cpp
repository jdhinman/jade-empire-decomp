// Function: je_crt_00679470
// Address:  0x00679470 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:20.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00679470
/*
 * Notes:
 * Destructor for a runtime object whose parent teardown lives at 0x0067dc20. The object owns three heap pointers at +0x34, +0x40 and +0x4c. The destructor body releases +0x4c, then the compiler emits inlined destructors for the pointer-owner members at +0x40 and +0x34. Each release is a null check followed by operator delete; the slots are not cleared afterwards. The function is __thiscall with no stack arguments. The 0x34-byte prefix is POD header state. Mods that stash borrowed pointers in these slots must null them before destruction. Because the member destructors are inlined, the three free sites look identical except for the load offsets, which is a useful signature when searching for other instances of this owner pattern. EH state begins at 1 and steps to 0 and -1 as the two owner members unwind.
 */

class Ptr_00679470 {
public:
    void* m_p;
    ~Ptr_00679470();
};
Ptr_00679470::~Ptr_00679470() {
    if (m_p != 0) {
        delete m_p;
    }
}
class Cls_00679470 {
public:
    unsigned char pad00[0x34];
    Ptr_00679470 m34;
    unsigned char pad38[0x40 - 0x38];
    Ptr_00679470 m40;
    unsigned char pad44[0x4c - 0x44];
    void* m_p4c;
    ~Cls_00679470();
};
Cls_00679470::~Cls_00679470() {
    if (m_p4c != 0) {
        delete m_p4c;
    }
}
