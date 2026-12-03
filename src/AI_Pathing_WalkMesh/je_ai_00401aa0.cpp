// Function: je_ai_00401aa0
// Address:  0x00401aa0 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:28:22.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401aa0
/*
 * Notes:
 * CAIMgr::CAIMgr constructs a 0x6c-byte AI subsystem manager. It first initializes a fixed array of five 0x10-byte objects at +0x00..+0x4f via eh_vector_constructor_iterator (advancing EH state to 0), then inline-initializes a 12-byte dynamic list at +0x50 (zeroing m_nNum, m_pData, and m_nAlloc, advancing EH state to 1). In the constructor body, it heap-allocates a 0x10-byte polymorphic helper object (CPoly10) via operator new, installs its vtable pointer, stores it in m_pObj5C (+0x5c), and immediately calls virtual slot +0x04 (Init()). Finally, it zeroes scalar fields at +0x64 and +0x68 and sets the sentinel index at +0x60 to -1. Modders inspecting or hooking AI manager initialization can intercept virtual Init() on m_pObj5C (+0x5c) to customize the newly created AI helper.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CElem10 {
public:
    uint32_t m_data[4];
    CElem10();
    ~CElem10();
};

class CSimpleList {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CSimpleList() {
        m_nNum = 0;
        m_pData = 0;
        m_nAlloc = 0;
    }
    ~CSimpleList();
};

class CPoly10 {
public:
    uint32_t m_pad04[3];
    virtual ~CPoly10();
    virtual void Init();
};

class CAIMgr {
public:
    CElem10 m_arr[5];
    CSimpleList m_list50;
    CPoly10* m_pObj5C;
    int32_t m_f60;
    uint32_t m_f64;
    uint32_t m_f68;

    CAIMgr();
};

CAIMgr::CAIMgr() {
    m_pObj5C = new CPoly10();
    m_pObj5C->Init();
    m_f64 = 0;
    m_f68 = 0;
    m_f60 = -1;
}
