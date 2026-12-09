// Function: je_crt_00432db0
// Address:  0x00432db0 (591 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:05:53.625Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00432db0
/*
 * Notes:
 * CFlagBuilder::BuildFlags (0x00432db0) constructs the per-entry bitflag table in m_pFlags70 from the primary 2DA table in g_pp2DAArray[0]. For each index i up to GetCount(), it resolves the 2DA row either from m_pSub4c->GetData4()->m_pItems3c[i].m_nRow10 or via GetDefaultRow(i). It then queries four integer columns from the 2DA, scales each by the corresponding mask field (m_nMask94, m_nMask8c, m_nMask90, m_nMask9c), and packs `(nRow << 4) | (v0 | v1 | v3 | v2)` into m_pFlags70[i]. Useful for mods extending 2DA-driven flag tables or custom UI/character bitmasks.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString(const char* szStr);
    ~CExoString();
};

struct CLogger {
    void LogError(int32_t nCode, const char* szMsg, int32_t nArg);
    void LogErrorStr(int32_t nCode, const char* szMsg, const char* szFile);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLogger* m_pLogger;
};

extern CLogHolder* g_pLog;

struct C2DA {
    void GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DAArray {
    uint32_t m_n00;
    int32_t m_nCount;
    uint32_t m_n08;
    C2DA** m_pp2DAs;
};

extern C2DAArray** g_pp2DAArray;

struct CRowItem {
    uint32_t m_pad0[4];
    int32_t m_nRow10;
    uint32_t m_pad1[2];
};

struct CData4 {
    uint8_t m_pad[0x3c];
    CRowItem* m_pItems3c;
};

struct CSub48 {
    uint32_t m_n00;
    CData4* m_pData4;
};

struct CSub4C {
    uint8_t m_pad[0x48];
    CSub48* m_pSub48;

    CSub48* GetSub48() { return m_pSub48; }
    CData4* GetData4() {
        CSub48* p = GetSub48();
        return p != 0 ? p->m_pData4 : 0;
    }
};

static inline int32_t* AsPtr(int32_t& v) { return &v; }

struct CFlagBuilder {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18();
    virtual int32_t GetCount();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual int32_t GetDefaultRow(int32_t nIdx);

    uint8_t m_pad0[0x4c - 4];
    CSub4C* m_pSub4c;
    uint8_t m_pad1[0x70 - 0x50];
    int32_t* m_pFlags70;
    uint8_t m_pad2[0x8c - 0x74];
    int32_t m_nMask8c;
    int32_t m_nMask90;
    int32_t m_nMask94;
    uint32_t m_pad98;
    int32_t m_nMask9c;

    void BuildFlags();
};

void CFlagBuilder::BuildFlags() {
    C2DAArray* pArr = *g_pp2DAArray;
    if (pArr->m_nCount <= 0) {
        g_pLog->m_pLogger->LogError(0x72b, "bounds", 0);
    }
    C2DA* p2DA = pArr->m_pp2DAs[0];
    if (p2DA == 0) {
        g_pLog->m_pLogger->LogErrorStr(0xa0d, "msg", "file");
        return;
    }

    for (int32_t i = 0; i < GetCount(); ++i) {
        int32_t nRow;
        if (m_pSub4c != 0 && m_pSub4c->GetData4() != 0) {
            nRow = m_pSub4c->GetData4()->m_pItems3c[i].m_nRow10;
        } else {
            nRow = GetDefaultRow(i);
        }

        int32_t v2, v3, v1, v0;
        v2 = v3 = v1 = v0 = 0;

        p2DA->GetINTEntry(nRow, "c0", &v0);
        v0 *= m_nMask94;
        p2DA->GetINTEntry(nRow, "c1", &v1);
        v1 *= m_nMask8c;
        p2DA->GetINTEntry(nRow, "c2", &v2);
        v2 *= m_nMask90;
        p2DA->GetINTEntry(nRow, "c3", &v3);
        v3 *= m_nMask9c;

        m_pFlags70[i] = nRow << 4;
        m_pFlags70[i] |= (v0 | v1 | v3 | v2);
    }
}
