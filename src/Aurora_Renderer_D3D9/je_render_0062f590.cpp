// Function: je_render_0062f590
// Address:  0x0062f590 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:47.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f590
/*
 * Notes:
 * Renderer container destructor. Offset +0x0c holds an owned polymorphic object pointer. If non-null, the destructor calls its scalar deleting destructor with flag 1 (virtual delete) and then stores null back to +0x0c. Offset +0x00 is a buffer-holder member whose inlined destructor frees the raw pointer with operator delete when non-null. The pointer at +0x00 is not cleared. EH state 0 covers the owned-object delete; state -1 covers the buffer free. Callers 0x0062f850 and 0x0062f950 destroy this container as part of a larger renderer teardown. Mods that replace the owned object must leave a valid vtable at the object start because delete is virtual. The two pad dwords between +0x04 and +0x0c are unused here but occupy space in the live layout.
 */

void __cdecl operator delete(void*);
class Owned_0062f590 {
public:
    virtual ~Owned_0062f590();
};
class Buf_0062f590 {
public:
    void* m_p;
    ~Buf_0062f590() {
        if (m_p != 0) {
            operator delete(m_p);
        }
    }
};
class Cls_0062f590 {
public:
    Buf_0062f590 m_buf;
    unsigned int m_nPad;
    unsigned int m_nPad2;
    Owned_0062f590* m_pOwned;
    ~Cls_0062f590();
};
Cls_0062f590::~Cls_0062f590() {
    if (m_pOwned != 0) {
        delete m_pOwned;
        m_pOwned = 0;
    }
}
