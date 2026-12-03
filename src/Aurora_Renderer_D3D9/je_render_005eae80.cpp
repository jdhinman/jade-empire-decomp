// Function: je_render_005eae80
// Address:  0x005eae80 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:01:15.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eae80
/*
 * Notes:
 * Destructor for a derived renderer container/scene-object class inheriting from a 0x64-byte base class (CBase) and embedding five consecutive 8-byte dynamic pointer arrays (m_pData, m_nCount) at offsets +0x64, +0x6c, +0x74, +0x7c, and +0x84. The body frees every non-null polymorphic child object stored in m_arr7C, m_arr84, and m_arr74 using virtual scalar deleting destructors (vtable slot 0, flag 1), then the compiler unwinds all five backing pointer buffers in reverse declaration order (+0x84 down to +0x64, EH states 4 down to 0) with a single batched stack adjustment before invoking ~CBase().
 */

typedef int int32_t;

struct CItem {
    virtual ~CItem();
};

struct CPtrArray {
    CItem** m_pData;
    int32_t m_nCount;

    ~CPtrArray() {
        delete[] m_pData;
    }
};

struct CBase {
    char m_pad0[0x64];
    ~CBase();
};

struct CDerived : public CBase {
    CPtrArray m_arr64;
    CPtrArray m_arr6C;
    CPtrArray m_arr74;
    CPtrArray m_arr7C;
    CPtrArray m_arr84;

    ~CDerived();
};

CDerived::~CDerived() {
    for (int32_t i = 0; i < m_arr7C.m_nCount; ++i) {
        delete m_arr7C.m_pData[i];
    }
    for (int32_t i = 0; i < m_arr84.m_nCount; ++i) {
        delete m_arr84.m_pData[i];
    }
    for (int32_t i = 0; i < m_arr74.m_nCount; ++i) {
        delete m_arr74.m_pData[i];
    }
}
