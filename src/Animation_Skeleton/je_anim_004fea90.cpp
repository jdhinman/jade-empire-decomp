// Function: je_anim_004fea90
// Address:  0x004fea90 (277 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:11:53.932Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fea90
/*
 * Notes:
 * ### Overview
 * `sub_004fea90` (`CDerived::SaveToGff`) serializes a derived game/animation object's fields into a BioWare GFF structure (`CResGFF*`, `CResStruct*`), omitting default/zero-valued fields for compact GFF output.
 * 
 * ### Serialized Fields
 * 1. Calls `CBase::SaveToGff(pGff, pStruct)` (`sub_004d8840`); aborts and returns `0` if base serialization fails.
 * 2. Compares `this->m_loc40` (`+0x40`, `0x14`-byte localized string) against a default-constructed empty `CExoLocStr` (`sub_00654810`); if non-empty, writes it via `WriteFieldCExoLocString` (`sub_006528c0`).
 * 3. Reads byte fields `m_b54` (`+0x54`) and `m_b58` (`+0x58`); writes each via `WriteFieldBYTE` (`sub_00652510`) only if non-zero.
 * 4. Reads 32-bit `m_n5C` (`+0x5C`); if zero, returns `1` immediately, otherwise returns `WriteFieldDWORD(pStruct, m_n5C, ...)` (`sub_00652650`).
 * 
 * ### Modding Notes
 * - Zero-valued `m_b54`, `m_b58`, and `m_n5C` fields and default localized strings are intentionally omitted from saved GFF files, so GFF editors will not display those keys unless non-default values are set.
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
};

struct CExoLocStr {
    CString0C m_str;
    int32_t m_nStrRef;
    int32_t m_nFlag;

    CExoLocStr() : m_nStrRef(-1), m_nFlag(1) {}
    int32_t operator==(const CExoLocStr& rhs) const;
};

struct CByte1 {
    uint8_t v;
    CByte1(uint8_t x) : v(x) {}
};

struct CResStruct;

struct CResGFF {
    void WriteFieldCExoLocString(CResStruct* pStruct, CExoLocStr* pVal, const char* sField);
    void WriteFieldBYTE(CResStruct* pStruct, CByte1 nVal, const char* sField);
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nVal, const char* sField);
};

class CBase {
public:
    uint8_t m_pad00[0x40];
    int32_t SaveToGff(CResGFF* pGff, CResStruct* pStruct);
};

class CDerived : public CBase {
public:
    CExoLocStr m_loc40;
    uint8_t m_b54;
    uint8_t m_pad55[3];
    uint8_t m_b58;
    uint8_t m_pad59[3];
    uint32_t m_n5C;

    int32_t SaveToGff(CResGFF* pGff, CResStruct* pStruct);
};

int32_t CDerived::SaveToGff(CResGFF* pGff, CResStruct* pStruct) {
    if (!CBase::SaveToGff(pGff, pStruct)) {
        return 0;
    }
    {
        CExoLocStr empty;
        if (!(m_loc40 == empty)) {
            pGff->WriteFieldCExoLocString(pStruct, &m_loc40, "Field1");
        }
    }
    CByte1 b54(m_b54);
    if (b54.v) {
        pGff->WriteFieldBYTE(pStruct, b54, "Field2");
    }
    CByte1 b58(m_b58);
    if (b58.v) {
        pGff->WriteFieldBYTE(pStruct, b58, "Field3");
    }
    if (!m_n5C) {
        return 1;
    }
    return pGff->WriteFieldDWORD(pStruct, m_n5C, "Field4");
}
