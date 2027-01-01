// Function: je_render_005b9780
// Address:  0x005b9780 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:52.365Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b9780
/*
 * Notes:
 * Destructor for a renderer object that owns a heap buffer at offset +0x114. The body first calls Cleanup to release device or scene resources that depend on the buffer remaining valid. After Cleanup returns, the embedded pointer wrapper frees the buffer if it is non-null. The pointer is not cleared, so the object must not be destroyed twice. The EH frame exists because the pointer wrapper has a non-trivial destructor; if Cleanup throws, the runtime still frees the buffer. Callers include higher-level renderer shutdown. Modders who move the buffer must keep the +0x114 offset used by the destructor and by any code that reads the same slot. The function is thiscall with plain ret and does not write a vtable, so this class is not destroyed through a virtual destructor in this translation unit.
 */

extern void __cdecl je_free(void* ptr);

struct HeapPtr {
    void* m_p;
    ~HeapPtr() { if (m_p) je_free(m_p); }
};

class CRenderObj59780 {
public:
    unsigned char m_pad[0x114];
    HeapPtr m_buf;
    void Cleanup();
    ~CRenderObj59780();
};

CRenderObj59780::~CRenderObj59780() {
    Cleanup();
}
