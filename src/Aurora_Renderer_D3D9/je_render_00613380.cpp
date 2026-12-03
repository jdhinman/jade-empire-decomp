// Function: je_render_00613380
// Address:  0x00613380 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:02:40.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613380
/*
 * Notes:
 * Non-virtual destructor for the 0x58-byte Aurora D3D9 render emitter class (paired with constructor je_render_006132c0). On entry (SEH state 0), it tests bit 2 (0x04) of the flags byte at this+0x02; when set, it releases three D3D/engine handles at +0x54, +0x4c, and +0x50 via cdecl cleanup helpers (coalesced with add esp, 0x0c), resetting +0x54 to 0, +0x4c and +0x50 to -1, and clearing flag bit 2 (and 0xfb). Next, if the auxiliary buffer pointer at this+0x48 is non-null, it frees it via operator delete and nulls +0x48. Finally, it transitions to SEH state -1 and runs the inlined CElementArray destructor on this+0x3c, invoking __ehvec_dtor over its 0x2c-byte elements and freeing the array allocation.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern void __cdecl ReleaseHandle54(int32_t nHandle);
extern void __cdecl ReleaseHandle4C(int32_t nHandle);
extern void __cdecl ReleaseHandle50(int32_t nHandle);

class CElement2C {
public:
    ~CElement2C();
    uint32_t m_pad00[11];
};

class CElementArray {
public:
    CElement2C* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    ~CElementArray() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

class CRenderEmitter {
public:
    uint16_t m_pad00;
    uint8_t m_nFlags02;
    uint8_t m_pad03;
    uint8_t m_pad04[0x38];
    CElementArray m_arr3C;
    void* m_pBuf48;
    int32_t m_nHandle4C;
    int32_t m_nHandle50;
    int32_t m_nHandle54;

    int32_t GetHandle54() const { return m_nHandle54; }
    int32_t GetHandle4C() const { return m_nHandle4C; }
    int32_t GetHandle50() const { return m_nHandle50; }
    void ReleaseHandles() {
        if (m_nFlags02 & 4) {
            ReleaseHandle54(GetHandle54());
            m_nHandle54 = 0;
            ReleaseHandle4C(GetHandle4C());
            m_nHandle4C = -1;
            ReleaseHandle50(GetHandle50());
            m_nFlags02 &= ~4;
            m_nHandle50 = -1;
        }
    }
    ~CRenderEmitter();
};

CRenderEmitter::~CRenderEmitter() {
    ReleaseHandles();
    if (m_pBuf48 != 0) {
        delete[] (char*)m_pBuf48;
        m_pBuf48 = 0;
    }
}
