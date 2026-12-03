// Function: je_res_006599a0
// Address:  0x006599a0 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:37:47.596Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006599a0
/*
 * Notes:
 * Virtual destructor for a multiply-inherited resource wrapper class deriving from CResBase (+0x00, size 0x1c) and CInterfaceBase (+0x1c). On entry (SEH state 4), it installs both derived vtables at +0x00 and +0x1c and calls Unload(). It then unwinds three member destructors in reverse declaration order: a 12-byte CExoString at +0x70 (SEH state 3), a 12-byte CExoString at +0x64 (SEH state 2), and a 0x44-byte subobject at +0x20 (SEH state 1). Next, it runs the inlined ~CInterfaceBase destructor (restoring the +0x1c vtable) and transitions to SEH state -1 while running the inlined ~CResBase destructor: if m_pData08 (+0x08) is non-null, it calls m_pData08->Release() when m_bLoaded04 (+0x04) is set, deletes m_pData08 via its virtual destructor if not cached in g_pResManager, and clears m_pData08 to null.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CResData {
public:
    virtual ~CResData();
    void Release();
};

class CResManager {
public:
    int32_t IsCached(CResData* pData);
};

extern CResManager* g_pResManager;

class CResBase {
public:
    int32_t m_bLoaded04;
    CResData* m_pData08;
    uint8_t m_pad0C[0x10];

    virtual ~CResBase() {
        if (m_pData08 != 0) {
            if (m_bLoaded04 != 0) {
                m_pData08->Release();
                m_bLoaded04 = 0;
            }
            if (!g_pResManager->IsCached(m_pData08)) {
                delete m_pData08;
            }
            m_pData08 = 0;
        }
    }
};

class CInterfaceBase {
public:
    virtual ~CInterfaceBase() {}
};

class CSubObj44 {
public:
    ~CSubObj44();
    uint8_t m_pad00[0x44];
};

class CExoString {
public:
    ~CExoString();
    uint32_t m_a, m_b, m_c;
};

class CResDerived : public CResBase, public CInterfaceBase {
public:
    CSubObj44 m_sub20;
    CExoString m_s64;
    CExoString m_s70;

    void Unload();
    virtual ~CResDerived();
};

CResDerived::~CResDerived() {
    Unload();
}
