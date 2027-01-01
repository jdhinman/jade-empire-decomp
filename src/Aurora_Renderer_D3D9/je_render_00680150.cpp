// Function: je_render_00680150
// Address:  0x00680150 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:46.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00680150
/*
 * Notes:
 * Destructor of a renderer/UI helper object. The body first calls Cleanup (0x0067f280) on this. Members are then destroyed in reverse order: a buffer holder at +0x28 whose inlined destructor frees the pointer with operator delete if non-null, and a 0x14-byte string-like member at +0x14 destroyed by 0x005a1a50. The leading 0x14 bytes are POD padding or a trivial header. EH state 1 covers Cleanup; state 0 covers the buffer free; state -1 precedes the string destructor. Callers include 0x0040c5c0, 0x0054ffc0, and 0x0055b070, the last of which deletes this object after calling this destructor. The buffer pointer is not cleared after free. Mods must keep the string at +0x14 and the owned pointer at +0x28. Cleanup is required before the buffer is released.
 */

void __cdecl operator delete(void*);
class Str_00680150 {
public:
    ~Str_00680150();
    unsigned char pad[0x14];
};
class Buf_00680150 {
public:
    void* m_p;
    ~Buf_00680150() {
        if (m_p != 0) {
            operator delete(m_p);
        }
    }
};
class Cls_00680150 {
public:
    unsigned char pad[0x14];
    Str_00680150 m_str;
    Buf_00680150 m_buf;
    void Cleanup();
    ~Cls_00680150();
};
Cls_00680150::~Cls_00680150() {
    Cleanup();
}
