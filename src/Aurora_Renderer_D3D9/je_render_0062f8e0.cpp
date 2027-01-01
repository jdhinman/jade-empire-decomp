// Function: je_render_0062f8e0
// Address:  0x0062f8e0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:22.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f8e0
/*
 * Notes:
 * This constructor builds a renderer resource owner. It first default-constructs a 12-byte array at +0x00 by clearing count, capacity, and data in that order, which also registers the array destructor for EH unwind. It then calls a cdecl factory with the owner argument, a global resource name, and three zero flags, storing the result at +0x0c. Count at +0x04 and the dword at +0x10 are cleared again before Init runs. The function is thiscall with one stack argument, ret 4, and returns this in EAX. Modders changing resource creation must keep the five-argument factory and the +0x0c handle, because Init assumes that handle is already stored.
 */

extern const char g_szResName[];
extern void* CreateResource(void* pOwner, const char* szName, int a, int b, int c);
struct Array0062f8e0 {
    void* m_pData;
    void* m_nCount;
    void* m_nCapacity;
    Array0062f8e0() { m_nCount = 0; m_nCapacity = 0; m_pData = 0; }
    ~Array0062f8e0();
};
struct Obj0062f8e0 {
    Array0062f8e0 m_list;
    void* m_pRes;
    int m_n10;
    void Init();
    Obj0062f8e0(void* pOwner);
};
Obj0062f8e0::Obj0062f8e0(void* pOwner) {
    m_pRes = CreateResource(pOwner, g_szResName, 0, 0, 0);
    m_list.m_nCount = 0;
    m_n10 = 0;
    Init();
}
