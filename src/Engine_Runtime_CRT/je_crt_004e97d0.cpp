// Function: je_crt_004e97d0
// Address:  0x004e97d0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:17.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e97d0
/*
 * Notes:
 * Engine runtime destructor that releases three heap buffers owned by one object. The body explicitly deletes the pointer stored at +0x38 when it is non-null. After the body, MSVC destroys members in reverse order: the pointer-owner at +0x18 and then the pointer-owner at +0x0c. Each owner destructor is inlined to a null check plus operator delete, which is why the listing shows three identical free sequences rather than three distinct helper calls. The object is non-polymorphic: there is no vtable store. Callers such as the parent teardown at 0x004ed840 must treat +0x0c, +0x18 and +0x38 as owned allocations; replacing any of those pointers with a borrowed address will double-free. The leading 12 bytes and the gaps between the pointer slots are POD and are not touched here. Because the two owner destructors are inlined, changing their null-check style or using delete[] instead of delete would alter the instruction stream even if the freed addresses stayed the same.
 */

class Ptr_004e97d0 {
public:
    void* m_p;
    ~Ptr_004e97d0();
};
Ptr_004e97d0::~Ptr_004e97d0() {
    if (m_p != 0) {
        delete m_p;
    }
}
class Cls_004e97d0 {
public:
    unsigned char pad00[0x0c];
    Ptr_004e97d0 m0c;
    unsigned char pad10[0x18 - 0x10];
    Ptr_004e97d0 m18;
    unsigned char pad1c[0x38 - 0x1c];
    void* m_p38;
    ~Cls_004e97d0();
};
Cls_004e97d0::~Cls_004e97d0() {
    if (m_p38 != 0) {
        delete m_p38;
    }
}
