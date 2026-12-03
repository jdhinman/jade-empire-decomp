// Function: je_render_005f3ef0
// Address:  0x005f3ef0 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:34:55.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3ef0
/*
 * Notes:
 * This default constructor initializes a 0x874-byte renderer double-buffered spatial/grid or particle/water manager. It constructs three CExoArrayList-style dynamic arrays at +0x00 (EH-guarded), +0x0c (pre-calling Allocate(0)), and +0x868, plus three 3D Vectors at +0x18, +0x24, and +0x30. It explicitly zeros m_v18 and m_v24 via chained assignment from Vector(0,0,0), zeroes status/counter fields at +0x844..+0x860, sets m_fField85C = 3.0f and m_fField864 = 2.0f, initializes both 1024-byte (0x400) embedded buffers at +0x3c and +0x43c via InitBuf, and binds m_pBufA (+0x83c) and m_pBufB (+0x840) to those buffers.
 */

typedef int int32_t;

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CListA {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CListA() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }
    ~CListA();
};

struct CListB {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    void Allocate(int32_t nSize);

    CListB() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
        Allocate(0);
    }
};

struct CListC {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CListC() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }
};

struct CGridMgr {
    CListA m_list00;
    CListB m_list0C;
    Vector m_v18;
    Vector m_v24;
    Vector m_v30;
    char m_buf3C[0x400];
    char m_buf43C[0x400];
    void* m_pBufA;
    void* m_pBufB;
    int32_t m_nField844;
    int32_t m_nField848;
    int32_t m_nField84C;
    int32_t m_nField850;
    int32_t m_nField854;
    int32_t m_nField858;
    float m_fField85C;
    int32_t m_nField860;
    float m_fField864;
    CListC m_list868;

    void InitBuf(void* pBuf);
    CGridMgr();
};

CGridMgr::CGridMgr() {
    m_v18 = m_v24 = Vector(0.0f, 0.0f, 0.0f);
    m_nField860 = 0;
    m_nField844 = 0;
    m_nField848 = 0;
    m_nField858 = 0;
    m_nField854 = 0;
    m_fField85C = 3.0f;
    InitBuf(m_buf3C);
    InitBuf(m_buf43C);
    m_nField850 = 0;
    m_nField84C = 0;
    m_pBufA = m_buf3C;
    m_pBufB = m_buf43C;
    m_fField864 = 2.0f;
}
