// Function: je_crt_00582e30
// Address:  0x00582e30 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:09:09.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582e30
/*
 * Notes:
 * Constructor for a derived GUI screen/panel inheriting from the 0xd4-byte base GUI panel (CBase) and accepting a parent pointer plus a CResRef pointer specifying a resource/2DA/GFF asset to load. It clears a global manager flag, resets state field +0xe4 to zero, registers two event/input callbacks (IDs 5 and 9), loads its GUI layout resource via CResRef, refreshes layout geometry, heap-allocates a 0x84-byte resource handler object (CObj84) constructed with (*pResRef, 0) and stored at +0xe8, calls Init() on it, zeroes state field +0xd4, and invokes Refresh() to populate the panel.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CResRef {
    uint32_t m_a[4];
    CResRef(const char* sz);
};

struct CMgr {
    void SetFlag(int32_t nVal);
};

extern CMgr* g_pMgr;

struct CObj84 {
    char m_pad0[0x84];

    CObj84(CResRef res, int32_t nFlag);
    void Init();
};

void Callback1();
void Callback2();

struct CBase {
    char m_pad4[0xd4 - 4];

    CBase(void* pParent);
    virtual ~CBase();
    void RegisterCallback(int32_t nId, void* pTarget, void (*pfn)());
    void LoadLayout(const CResRef& res);
    void UpdateLayout();
};

struct CDerived : public CBase {
    int32_t m_nD4;
    char m_padD8[0xe4 - 0xd8];
    int32_t m_nE4;
    CObj84* m_pObjE8;

    void Refresh();
    CDerived(void* pParent, const CResRef* pResRef);
};

CDerived::CDerived(void* pParent, const CResRef* pResRef) : CBase(pParent) {
    g_pMgr->SetFlag(0);
    m_nE4 = 0;
    RegisterCallback(5, this, Callback1);
    RegisterCallback(9, this, Callback2);
    {
        CResRef res("gui_res");
        LoadLayout(res);
    }
    UpdateLayout();
    m_pObjE8 = new CObj84(*pResRef, 0);
    m_pObjE8->Init();
    m_nD4 = 0;
    Refresh();
}
