// Function: je_render_005a26c0
// Address:  0x005a26c0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:05.242Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a26c0
/*
 * Notes:
 * Destructor for a larger Aurora scene-graph node subclass that owns one extra heap block at offset +0x1D8, immediately after a 0x1D8-byte base. If the pointer is non-null it is released with the CRT free helper; a null pointer skips the free. The pointer is not cleared afterwards, so the object must not be destroyed twice. After the body, the base destructor runs and tears down the shared node state. This is the +0x1D8 twin of the +0x78 derived-node destructor. Callers include the same higher-level node teardown paths. Modders who relocate the extra buffer must keep the +0x1D8 offset, because the base destructor assumes the base fields occupy the first 0x1D8 bytes. The function is thiscall with a plain ret.
 */

extern void __cdecl je_free(void* ptr);

class CAurNode1D8 {
public:
    ~CAurNode1D8();
    unsigned char m_pad[0x1d8];
};

class CAurNodeDerived1D8 : public CAurNode1D8 {
public:
    void* m_pExtra;
    ~CAurNodeDerived1D8();
};

CAurNodeDerived1D8::~CAurNodeDerived1D8() {
    if (m_pExtra) {
        je_free(m_pExtra);
    }
}
