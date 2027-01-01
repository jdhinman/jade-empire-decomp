// Function: je_render_00640410
// Address:  0x00640410 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:13.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00640410
/*
 * Notes:
 * Destructor for a renderer object that owns a heap buffer at offset +0xFC. The body first calls Cleanup so device or scene resources that depend on the buffer are released while the pointer is still valid. After Cleanup returns, the embedded pointer wrapper frees the buffer if it is non-null. The pointer is not cleared, so the object must not be destroyed twice. The EH frame exists because the pointer wrapper has a non-trivial destructor; if Cleanup throws, the runtime still frees the buffer. This function is the +0xFC twin of the +0x114 destructor used by a neighboring renderer class. Modders who move the buffer must keep the +0xFC offset. The function is thiscall with plain ret and does not write a vtable.
 */

extern void __cdecl je_free(void* ptr);

struct HeapPtr {
    void* m_p;
    ~HeapPtr() { if (m_p) je_free(m_p); }
};

class CRenderObj640410 {
public:
    unsigned char m_pad[0xfc];
    HeapPtr m_buf;
    void Cleanup();
    ~CRenderObj640410();
};

CRenderObj640410::~CRenderObj640410() {
    Cleanup();
}
