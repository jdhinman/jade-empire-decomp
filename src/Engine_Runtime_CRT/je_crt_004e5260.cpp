// Function: je_crt_004e5260
// Address:  0x004e5260 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:49:55.906Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e5260
/*
 * Notes:
 * This destructor tears down a polymorphic object whose array storage lives at +0x44 through +0x4c: capacity, count, and data pointer. The body first clears the capacity field, then if the data pointer is non-null it frees that block and zeros the pointer, count, and capacity. The embedded array destructor then checks the pointer again and frees it if it is still set, which is redundant after the body but matches the original listing. The managed member at +0x24 is destroyed after the array, and the vtable is restored on entry. EH state starts at 1, drops to 0 before the second free check, and to -1 before the member destructor. The function is thiscall with no stack arguments and a plain ret. Mods that steal the array buffer must clear both the pointer and the capacity, otherwise this destructor will free the stolen block. Calling the destructor twice is unsafe because the second free path does not run only when the pointer was already cleared.
 */

extern void __cdecl je_free(void* p);
struct Mem4e5260 {
    char data[0x20];
    ~Mem4e5260();
};
struct Arr4e5260 {
    int m_nCap;
    int m_nCount;
    void* m_pData;
    ~Arr4e5260() {
        if (m_pData != 0) {
            je_free(m_pData);
        }
    }
};
struct Obj4e5260 {
    virtual ~Obj4e5260();
    char pad[0x20];
    Mem4e5260 m_mem;
    Arr4e5260 m_arr;
};
Obj4e5260::~Obj4e5260() {
    int* pCap = &m_arr.m_nCap;
    *pCap = 0;
    if (m_arr.m_pData != 0) {
        je_free(m_arr.m_pData);
        m_arr.m_pData = 0;
        m_arr.m_nCount = 0;
        m_arr.m_nCap = 0;
    }
}
