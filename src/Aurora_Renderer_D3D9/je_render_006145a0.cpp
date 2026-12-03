// Function: je_render_006145a0
// Address:  0x006145a0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:49:44.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006145a0
/*
 * Notes:
 * Non-virtual destructor for a 0x48-byte Aurora D3D9 render batch buffer structure containing six consecutive 12-byte dynamic arrays (each storing its heap data pointer at offset +0x00, count at +0x04, and capacity at +0x08). With an empty destructor body, the compiler generates the reverse-order unwind sequence across SEH states 4, 3, 2, 1, 0, and -1, checking each data pointer at +0x3c, +0x30, +0x24, +0x18, +0x0c, and +0x00 and freeing any non-null allocation via operator delete before restoring the FS:[0] exception handler chain.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CSimpleArray {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    ~CSimpleArray() {
        if (m_pData) {
            delete[] (char*)m_pData;
        }
    }
};

class CRenderBatchBuffers {
public:
    CSimpleArray m_arr00;
    CSimpleArray m_arr0C;
    CSimpleArray m_arr18;
    CSimpleArray m_arr24;
    CSimpleArray m_arr30;
    CSimpleArray m_arr3C;

    ~CRenderBatchBuffers();
};

CRenderBatchBuffers::~CRenderBatchBuffers() {
}
