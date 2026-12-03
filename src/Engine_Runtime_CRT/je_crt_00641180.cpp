// Function: je_crt_00641180
// Address:  0x00641180 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:19:32.372Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641180
/*
 * Notes:
 * CResHelper::~CResHelper is the virtual destructor for an Aurora resource helper wrapper derived from CResBase. It installs an EH frame at state 0, restores its vtable pointer, and checks whether an active data pointer is cached at offset +0x1c (m_pData1C); if non-null, it clears +0x1c to null and calls virtual slot +0x18 (CancelRequest) on the underlying CRes pointer at +0x08. It then steps the EH state to -1, restores the CResBase vtable pointer, and runs the inlined base destructor: if m_pRes (+0x08) is non-null, it releases the serviced resource when m_bServiced (+0x04) is set, calls g_pExoResMan->RemoveFromTable(m_pRes), deletes m_pRes via its virtual scalar deleting destructor if it was not retained in the table, and nulls +0x08. Modders wrapping custom Aurora resources should preserve this exact teardown order to avoid leaving dangling entries in g_pExoResMan.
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

class CResHelper : public CResBase {
public:
    uint32_t m_pad0C[4];
    void* m_pData1C;

    virtual ~CResHelper();
};

CResHelper::~CResHelper() {
    if (m_pData1C != 0) {
        m_pData1C = 0;
        m_pRes->CancelRequest();
    }
}
