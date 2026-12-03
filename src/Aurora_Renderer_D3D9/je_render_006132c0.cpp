// Function: je_render_006132c0
// Address:  0x006132c0 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:47:29.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006132c0
/*
 * Notes:
 * Constructor for a 0x58-byte Aurora D3D9 renderer emitter/node object taking a CRenderOwner pointer. It first runs the inlined default constructors of three 12-byte 3D vectors at offsets +0x14, +0x20, and +0x2c (zeroing all 9 components), then runs the inlined CExoArrayList constructor at +0x3c (zeroing its pointer/count/capacity and calling Reserve(0), entering SEH state 0). Next, it initializes scalar fields (+0x0c = 0, +0x02 flags = 0, +0x48 = 0, +0x10 = -1, +0x38 = pOwner, +0x4c = -1, +0x50 = -1, +0x54 = 0). Finally, if pOwner is non-null, pOwner->m_pSub04->HasFlag() returns true, and the global renderer feature flag is non-zero, it sets bit 3 (0x08) in the flags byte at +0x02 before returning this.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CSubFlag {
public:
    bool HasFlag();
};

struct CRenderOwner {
    uint32_t m_pad00;
    CSubFlag* m_pSub04;
};

class CExoArrayList {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Reserve(int32_t nCap);

    CExoArrayList(int32_t nCap = 0) {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Reserve(nCap);
    }

    ~CExoArrayList();
};

struct CVec3 {
    uint32_t x, y, z;
    CVec3() : x(0), y(0), z(0) {}
};

extern int32_t g_bGlobalRenderFlag;

class CRenderEmitter {
public:
    uint16_t m_pad00;
    uint8_t m_nFlags02;
    uint8_t m_pad03;
    uint32_t m_pad04;
    uint32_t m_pad08;
    uint32_t m_nField0C;
    int32_t m_nField10;
    CVec3 m_v14;
    CVec3 m_v20;
    CVec3 m_v2C;
    CRenderOwner* m_pOwner38;
    CExoArrayList m_arr3C;
    uint32_t m_nField48;
    int32_t m_nField4C;
    int32_t m_nField50;
    uint32_t m_nField54;

    CRenderEmitter(CRenderOwner* pOwner);
};

CRenderEmitter::CRenderEmitter(CRenderOwner* pOwner) {
    m_nField0C = 0;
    m_nFlags02 = 0;
    m_nField48 = 0;
    m_nField10 = -1;
    m_pOwner38 = pOwner;
    m_nField4C = -1;
    m_nField50 = -1;
    m_nField54 = 0;
    if (pOwner != 0) {
        if (pOwner->m_pSub04->HasFlag()) {
            if (g_bGlobalRenderFlag != 0) {
                m_nFlags02 |= 8;
            }
        }
    }
}
