// Function: je_crt_00431540
// Address:  0x00431540 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:14:39.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00431540
/*
 * Notes:
 * CTargetObject::GetRecordShorts is a thiscall method with four stack arguments and ret 0x10: nIndex, pOut0, pOut1, pOut2. It calls vtable slot +0x1c for a count and returns if nIndex is greater or equal. It then loads the holder at this+0x4c and the subobject at holder+0x48, treating either missing pointer as null. The table owner is read from subobject+4 with no further null check, and the 28-byte record table comes from owner+0x3c. The function sign-extends the shorts at record+0x14, +0x16, and +0x18 into the three output integers. Index times 28 is formed as lea [n*8] then sub n. A missing holder still performs the +0x3c load from a null owner.
 */

struct CSubObject31540 {
    unsigned char m_pad00[0x04];
    struct CTableOwner31540* m_pOwner;
};

struct CTableOwner31540 {
    unsigned char m_pad00[0x3c];
    unsigned char* m_pRecords;
};

struct CHolderObject31540 {
    unsigned char m_pad00[0x48];
    CSubObject31540* m_pSubObject;
};

class CTargetObject31540 {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual int GetCount();

    unsigned char m_pad04[0x48];
    CHolderObject31540* m_pHolder;

    void GetRecordShorts(int nIndex, int* pOut0, int* pOut1, int* pOut2);
};

void CTargetObject31540::GetRecordShorts(int nIndex, int* pOut0, int* pOut1, int* pOut2) {
    if (nIndex >= GetCount()) {
        return;
    }
    CSubObject31540* pSub = m_pHolder ? m_pHolder->m_pSubObject : 0;
    CTableOwner31540* pOwner = pSub ? pSub->m_pOwner : 0;
    unsigned char* pRecords = pOwner->m_pRecords;
    unsigned char* pRec = pRecords + nIndex * 28;
    *pOut0 = *(short*)(pRec + 0x14);
    *pOut1 = *(short*)(pRec + 0x16);
    *pOut2 = *(short*)(pRec + 0x18);
}
