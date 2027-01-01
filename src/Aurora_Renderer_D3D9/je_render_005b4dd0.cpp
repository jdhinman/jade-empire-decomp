// Function: je_render_005b4dd0
// Address:  0x005b4dd0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:47.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4dd0
/*
 * Notes:
 * Destructor for an Aurora scene-graph node subclass that owns one extra heap block at offset +0x78, immediately after the 0x78-byte CAurNode base. If the pointer is non-null it is released with the CRT free helper; a null pointer skips the free. The pointer is not cleared afterwards, so the object must not be destroyed twice. After the body, the base CAurNode destructor walks children, decrements the global node count, and frees the child array. Callers include higher-level node teardown. Modders who relocate the extra buffer must keep the +0x78 offset, because the base destructor assumes the CAurNode fields occupy the first 0x78 bytes. The function is thiscall with a plain ret.
 */

extern void __cdecl je_free(void* ptr);

class CAurNode {
public:
    ~CAurNode();
    unsigned char m_pad[0x78];
};

class CAurNodeDerived78 : public CAurNode {
public:
    void* m_pExtra;
    ~CAurNodeDerived78();
};

CAurNodeDerived78::~CAurNodeDerived78() {
    if (m_pExtra) {
        je_free(m_pExtra);
    }
}
