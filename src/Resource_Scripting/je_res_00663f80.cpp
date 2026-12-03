// Function: je_res_00663f80
// Address:  0x00663f80 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:35:01.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663f80
/*
 * Notes:
 * CResContainer::CResContainer constructs a large (~0x4994+ byte) resource container derived from CResBase. It installs an EH guard at state 0, sets its vtable pointer, and initializes seven non-trivially destructible subobjects across EH states 1..7: a 0x234-byte subobject m_sub08 at +0x08, three inline-zeroed dynamic arrays at +0x23c, +0x48c8, and +0x4964, a fourth array at +0x4970 that invokes Allocate(0), a fifth inline-zeroed array at +0x4984, and a trailing subobject m_sub4990 at +0x4990. In the constructor body, it calls Init() on this, then passes its single constructor argument to m_sub08.Load(arg); if loading succeeds, it calls m_sub08.Prepare() and stores the resulting handle from m_sub08.GetHandle() into m_val04 (+0x04). Modders inspecting large resource containers can use these exact offsets to examine each embedded table or hook m_sub08.Load.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CResBase {
public:
    CResBase() {}
    virtual ~CResBase();
};

class CSub08 {
public:
    uint8_t m_pad[0x234];
    CSub08();
    ~CSub08();
    int32_t Load(uint32_t arg);
    void Prepare();
    uint32_t GetHandle();
};

class CSimpleArray {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CSimpleArray() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~CSimpleArray();
};

class CSimpleArrayAlloc {
public:
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
    CSimpleArrayAlloc() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Allocate(0);
    }
    ~CSimpleArrayAlloc();
};

class CSub4990 {
public:
    CSub4990();
    ~CSub4990();
};

class CResContainer : public CResBase {
public:
    uint32_t m_val04;
    CSub08 m_sub08;
    CSimpleArray m_arr23C;
    uint8_t m_pad248[0x4680];
    CSimpleArray m_arr48C8;
    uint8_t m_pad48D4[0x90];
    CSimpleArray m_arr4964;
    CSimpleArrayAlloc m_arr4970;
    uint8_t m_pad497C[0x08];
    CSimpleArray m_arr4984;
    CSub4990 m_sub4990;

    void Init();
    CResContainer(uint32_t arg);
};

CResContainer::CResContainer(uint32_t arg) {
    Init();
    if (m_sub08.Load(arg)) {
        m_sub08.Prepare();
        m_val04 = m_sub08.GetHandle();
    }
}
