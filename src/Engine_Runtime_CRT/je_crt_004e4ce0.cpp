// Function: je_crt_004e4ce0
// Address:  0x004e4ce0 (1076 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:01.873Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4ce0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall GFF/2DA deserializer method (VA 0x004E4CE0, 1076 bytes, 356 instructions, ret 0x8) on a 92-byte (0x5C) StyleRecord object. Stack frame is 0x3C bytes with standard MSVC /EHsc fs:0x0 SEH unwinding for a single 12-byte local ExoStr constructed after the initial GFF struct lookup and destroyed on both the GetList failure exit and normal return. Layout of `this`: +0x04 row index (zero-extended from ReadFieldWORD), +0x08/+0x0C/+0x10/+0x30 integer fields loaded from 2DA table 0xC columns 2, 6, 7, and 3 via an inlined TwoDA::GetINT helper (which emits branchless `neg/sbb/and` and shares the dead `pGff` parameter stack slot), +0x14 16-byte ResRef assigned from 2DA column 5 via by-value `operator=` (using a 16-byte hidden return temporary at the top of the frame), +0x24 12-byte ExoStr assigned from 2DA column 4 via the embedded virtual string table interface at `TwoDA+0x1C` (vtable slot +0x0C), +0x44 array list populated in an unsigned `GetListCount` loop reading three INTs (where field 2 defaults to field 1) and one x87 FLOAT (defaulting to the prior item value) into a 16-byte `StyleItem` (`{-1, 0, 0, 0.0f}`). Finally, if `g_pGlobalTables->m_pEntries` at `+0xD8` is non-null, it copies seven 32-bit fields (+0x34..+0x40, +0x50..+0x58) from `(*pEntries)[m_nField08]` using bounds-checked `operator[]` (stride 0x5C = 23*4 bytes, logging assertion line 0x72B if out of range) and returns 1; missing GFF struct or list cleanly returns 0.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct ResStruct {
    int32_t m_nId;
    ResStruct() : m_nId(-1) {}
};

struct ResList {
    int32_t m_nData0;
    int32_t m_nData1;
    ResList() : m_nData0(-1), m_nData1(-1) {}
};

struct ExoStr {
    char *m_pString;
    uint32_t m_nLength;
    uint32_t m_nCapacity;
    ExoStr();
    ~ExoStr();
    ExoStr &operator=(const ExoStr &other);
};

struct ResRef16 {
    char m_szRef[16];
    ResRef16 operator=(const ExoStr &other);
};

struct StyleItem {
    int32_t m_nField00;
    int32_t m_nField04;
    int32_t m_nField08;
    float m_fField0C;
    StyleItem() : m_nField00(-1), m_nField04(0), m_nField08(0), m_fField0C(0.0f) {}
};

struct StyleItemList {
    StyleItem *m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;
    void Add(const StyleItem &item);
};

struct ResGFF {
    int32_t GetStruct(ResStruct *pOut, ResStruct *pParent, const char *szLabel);
    int32_t GetList(ResList *pOut, ResStruct *pStruct, const char *szLabel);
    uint32_t GetListCount(ResList *pList);
    int32_t GetListElement(ResStruct *pOut, ResList *pList, uint32_t nIndex);
    uint16_t ReadFieldWORD(ResStruct *pStruct, const char *szLabel, int32_t &bSuccess, uint16_t wDefault);
    int32_t ReadFieldINT(ResStruct *pStruct, const char *szLabel, int32_t &bSuccess, int32_t nDefault);
    float ReadFieldFLOAT(ResStruct *pStruct, const char *szLabel, int32_t &bSuccess, float fDefault);
};

struct TwoDAStringTable {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual int32_t GetStringEntry(int32_t nRow, int32_t nCol, ExoStr *pOut);
};

struct TwoDA {
    uint8_t pad00[0x1c];
    TwoDAStringTable m_strTable;
    int32_t GetINTEntry(int32_t nRow, int32_t nCol, int32_t *pOut);
    int32_t GetINT(int32_t nRow, int32_t nCol) {
        int32_t val;
        return GetINTEntry(nRow, nCol, &val) ? val : 0;
    }
};

struct TwoDAManager {
    TwoDA *Get2DA(int32_t nId);
};

struct RulesHolder {
    TwoDAManager *m_p2DAManager;
};

extern RulesHolder *g_pRules;

struct StyleEntry {
    uint32_t pad00[13];
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_nField40;
    uint32_t pad44[3];
    uint32_t m_nField50;
    uint32_t m_nField54;
    uint32_t m_nField58;
};

struct StyleEntryArray {
    int32_t m_nCount;
    int32_t m_nAllocated;
    StyleEntry *m_pData;
    StyleEntry &operator[](int32_t idx) {
        if (idx < 0 || idx >= m_nCount) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pData[idx];
    }
};

struct GlobalTableHolder {
    uint8_t pad00[0xd8];
    StyleEntryArray *m_pEntries;
};

extern GlobalTableHolder *g_pGlobalTables;

extern const char g_szStructLabel[];
extern const char g_szRowLabel[];
extern const char g_szListLabel[];
extern const char g_szItemF0[];
extern const char g_szItemF1[];
extern const char g_szItemF2[];
extern const char g_szItemF3[];

struct StyleRecord {
    uint32_t m_nField00;
    int32_t m_nRow;
    int32_t m_nField08;
    int32_t m_nField0C;
    int32_t m_nField10;
    ResRef16 m_resRef14;
    ExoStr m_str24;
    int32_t m_nField30;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_nField40;
    StyleItemList m_items;
    uint32_t m_nField50;
    uint32_t m_nField54;
    uint32_t m_nField58;

    int32_t sub_004e4ce0(ResGFF *pGff, ResStruct *pParent);
};

int32_t StyleRecord::sub_004e4ce0(ResGFF *pGff, ResStruct *pParent) {
    ResList list;
    ResStruct elemStruct;
    ResStruct mainStruct;
    StyleItem item;

    if (!pGff->GetStruct(&mainStruct, pParent, g_szStructLabel)) {
        return 0;
    }

    int32_t bSuccess;
    m_nRow = pGff->ReadFieldWORD(&mainStruct, g_szRowLabel, bSuccess, 0);

    ExoStr str;
    TwoDA *p2DA = g_pRules->m_p2DAManager->Get2DA(0xc);

    m_nField08 = p2DA->GetINT(m_nRow, 2);
    m_nField0C = p2DA->GetINT(m_nRow, 6);
    m_nField10 = p2DA->GetINT(m_nRow, 7);

    p2DA->m_strTable.GetStringEntry(m_nRow, 4, &str);
    m_str24 = str;
    p2DA->m_strTable.GetStringEntry(m_nRow, 5, &str);
    m_resRef14 = str;

    m_nField30 = p2DA->GetINT(m_nRow, 3);

    if (!pGff->GetList(&list, &mainStruct, g_szListLabel)) {
        return 0;
    }

    uint32_t count = pGff->GetListCount(&list);
    for (uint32_t i = 0; i < count; ++i) {
        pGff->GetListElement(&elemStruct, &list, i);
        item.m_nField00 = pGff->ReadFieldINT(&elemStruct, g_szItemF0, bSuccess, 0);
        item.m_nField04 = pGff->ReadFieldINT(&elemStruct, g_szItemF1, bSuccess, 0);
        item.m_nField08 = pGff->ReadFieldINT(&elemStruct, g_szItemF2, bSuccess, item.m_nField04);
        item.m_fField0C = pGff->ReadFieldFLOAT(&elemStruct, g_szItemF3, bSuccess, item.m_fField0C);
        m_items.Add(item);
    }

    StyleEntryArray *pEntries = g_pGlobalTables->m_pEntries;
    if (pEntries != 0) {
        m_nField34 = (*pEntries)[m_nField08].m_nField34;
        m_nField38 = (*pEntries)[m_nField08].m_nField38;
        m_nField3C = (*pEntries)[m_nField08].m_nField3C;
        m_nField40 = (*pEntries)[m_nField08].m_nField40;
        m_nField50 = (*pEntries)[m_nField08].m_nField50;
        m_nField54 = (*pEntries)[m_nField08].m_nField54;
        m_nField58 = (*pEntries)[m_nField08].m_nField58;
    }

    return 1;
}
