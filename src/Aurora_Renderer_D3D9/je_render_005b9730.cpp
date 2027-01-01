// Function: je_render_005b9730
// Address:  0x005b9730 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:44.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b9730
/*
 * Notes:
 * Renderer object constructor for the instance whose array lives at +0x114. The 0x114-byte prefix is left untouched here; only the three array dwords are cleared: capacity at +0x118, data pointer at +0x11c, and count at +0x114, in that store order. After the member is empty, the constructor body calls Init on this, which is the remaining thiscall in the listing, and returns this in EAX. EH state 0 covers Init so a throw still destroys the array member. The listed caller is a static initializer path. Mods that relocate the array must keep +0x114/+0x118/+0x11c together; the count field sitting before capacity is the live layout. Do not initialize the prefix in this constructor or extra stores will appear. Thiscall constructor, this in ECX, plain ret, returns this.
 */

struct Arr {
    int m_nCount;
    int m_nAlloc;
    void* m_pData;
    Arr() { m_nAlloc = 0; m_pData = 0; m_nCount = 0; }
    ~Arr();
};
struct Obj {
    char m_pad[0x114];
    Arr m_arr;
    void Init();
    Obj();
};
Obj::Obj() {
    Init();
}
