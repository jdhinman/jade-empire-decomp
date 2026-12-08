// Function: je_game_00422df0
// Address:  0x00422df0 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:56:13.629Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00422df0
/*
 * Notes:
 * CDerived constructor (BioWare_GameLogic). Calls the CBase subobject ctor, installs the CDerived vptr, initializes scalar members, then maintains an intrusive subscriber list stored in COwner: if the subscriber's current owner pointer is set it removes &m_sub38 from that owner's CSubArray (linear IndexOf then a down-shift loop), assigns the new owner, and appends &m_sub38 to the new owner's array (grow by doubling from 8). Finally it stores m_n40, calls Init and zeroes the remaining members. __thiscall, ret 0xc: this in ECX, three stack args (int32_t a0, COwner* pOwner, int32_t a2). CSubscriber is destructible (its dtor detaches from the owner list), which drives the MSVC EH state stores; CArr7C at +0x7c is a plain zeroed triple.
 */

struct CSubscriber;

struct CSubArray {
    CSubscriber** m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    void Allocate(int32_t nSize);
    void Add(CSubscriber* pElem) {
        if (m_nNum == m_nAlloc) {
            int32_t nNew = m_nAlloc ? (m_nAlloc + m_nAlloc) : 8;
            Allocate(nNew);
        }
        m_pData[m_nNum++] = pElem;
    }
    int32_t IndexOf(CSubscriber* pElem) {
        for (int32_t i = 0; i < m_nNum; ++i) {
            if (m_pData[i] == pElem) {
                return i;
            }
        }
        return -1;
    }
};

struct COwner {
    int32_t m_n00;
    CSubArray m_arr04;
};

struct CSubscriber {
    COwner* m_pOwner;
    CSubscriber() : m_pOwner(0) {}
    ~CSubscriber();
};

struct CArr7C {
    int32_t m_n00;
    int32_t m_n04;
    int32_t m_n08;
    CArr7C() : m_n00(0), m_n04(0), m_n08(0) {}
};

struct CBase {
    int32_t m_pad[13];
    CBase(int32_t a0);
    virtual ~CBase();
};

struct CDerived : CBase {
    CSubscriber m_sub38;
    int32_t m_n3C;
    int32_t m_n40;
    int32_t m_n44;
    int32_t m_n48;
    int32_t m_n4C;
    int32_t m_n50;
    int32_t m_n54;
    int32_t m_n58;
    int32_t m_n5C;
    int32_t m_n60;
    int32_t m_n64;
    int32_t m_n68;
    int32_t m_n6C;
    int32_t m_n70;
    int32_t m_n74;
    int32_t m_n78;
    CArr7C m_arr7C;
    int32_t m_n88;
    int32_t m_n8C;
    void Init(COwner* pOwner);
    CDerived(int32_t a0, COwner* pOwner, int32_t a2);
};

CDerived::CDerived(int32_t a0, COwner* pOwner, int32_t a2)
    : CBase(a0)
    , m_n44(0), m_n48(0), m_n4C(0)
    , m_n50(0), m_n54(0), m_n58(0)
    , m_n5C(0), m_n60(0), m_n64(0)
{
    int32_t& r3C = m_n3C;
    r3C = a0;
    if (m_sub38.m_pOwner) {
        CSubArray& arr = m_sub38.m_pOwner->m_arr04;
        int32_t nNum = arr.m_nNum;
        int32_t idx = arr.IndexOf(&m_sub38);
        arr.m_nNum = nNum - 1;
        for (; idx < arr.m_nNum; ++idx) {
            arr.m_pData[idx] = arr.m_pData[idx + 1];
        }
    }
    m_sub38.m_pOwner = pOwner;
    if (pOwner) {
        pOwner->m_arr04.Add(&m_sub38);
    }
    m_n40 = a2;
    Init(pOwner);
    m_n78 = 0;
    m_n70 = 0;
    m_n74 = 0;
    m_n6C = 0;
    m_n8C = 0;
    m_n88 = 0;
    m_n68 = 0;
}
