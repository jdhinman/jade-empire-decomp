// Function: je_crt_00642110
// Address:  0x00642110 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:20:03.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642110
/*
 * Notes:
 * CResHelperAlt::~CResHelperAlt is the virtual destructor for a sibling Aurora resource wrapper class derived from CResBase. Like CResHelper::~CResHelper, it installs an EH frame at state 0, restores its vtable pointer, and checks the cached data pointer at offset +0x1c (m_pData1C). When non-null, it invokes virtual slot +0x18 (CancelRequest) on m_pRes (+0x08) first and then clears m_pData1C to null. It next resets the EH state to -1, restores the CResBase vtable pointer, and runs the inlined base teardown: releasing m_pRes if m_bServiced (+0x04) is set, calling g_pExoResMan->RemoveFromTable(m_pRes), deleting m_pRes via its virtual scalar deleting destructor when not retained, and nulling +0x08. Modders inspecting Aurora resource wrappers should note that CancelRequest runs while m_pData1C is still populated in this subclass.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CRes {
public:
    virtual ~CRes();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void CancelRequest();
    void Release();
};

class CExoResMan {
public:
    int32_t RemoveFromTable(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResBase {
public:
    int32_t m_bServiced;
    CRes* m_pRes;

    virtual ~CResBase() {
        if (m_pRes != 0) {
            if (m_bServiced != 0) {
                m_pRes->Release();
                m_bServiced = 0;
            }
            if (!g_pExoResMan->RemoveFromTable(m_pRes)) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }
};

class CResHelperAlt : public CResBase {
public:
    uint32_t m_pad0C[4];
    void* m_pData1C;

    virtual ~CResHelperAlt();
};

CResHelperAlt::~CResHelperAlt() {
    if (m_pData1C != 0) {
        m_pRes->CancelRequest();
        m_pData1C = 0;
    }
}
