// Function: je_game_004e7750
// Address:  0x004e7750 (627 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:10:38.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7750
/*
 * Notes:
 * BioWare_GameLogic.cpp GFF serializer method sub_004e7750 (VA 0x004E7750, 627 bytes, __thiscall ret 0x8) taking (CResGFF* pGFF, CResStruct* pStruct). Purpose: Serializes a fixed array of 13 structured 0x8C-byte (140-byte) game records starting at this+0xA28 into a child GFF list attached to pStruct, followed by a trailing byte flag at this+0x1144 (0xA28 + 13 * 0x8C). Layout & Field Offsets per 0x8C-byte entry (loop induction pointer esi is biased to +0x0C of each element, i.e., this+0xA34): +0x00 (12B BioString, written unconditionally), +0x0C (uint8_t, written via WriteFieldBYTE if != 0), +0x0D (uint8_t, WriteFieldBYTE if != 0), +0x10 (int32_t, WriteFieldINT if != 0), +0x14 (int32_t, WriteFieldINT if != 0), +0x18 (uint8_t, WriteFieldBYTE if != 0), +0x1C (12B BioString, written if not equal to empty string), +0x28 (float, WriteFieldFLOAT if != 0.0f), +0x2C (uint32_t, WriteFieldDWORD unconditional), +0x30 (uint32_t, WriteFieldDWORD unconditional), +0x54 (int32_t, WriteFieldINT if != 0), +0x60 (uint8_t promoted to int32_t, WriteFieldINT if != 0), +0x84 (int32_t, WriteFieldINT if != 0), and +0x88 (int32_t, WriteFieldINT if != -1). ABI & Codegen Rationale: CResList (8B, two fields initialized to 0xFFFFFFFF) and CResStruct (4B, initialized to 0xFFFFFFFF) are constructed prior to AddList. Copying each conditionally serialized scalar into a typed local before testing against its default triggers MSVC 2003 stack-slot byte spills (matching the 0x2C-byte frame), zero-extended promotion (movzx) before test for the +0x60 byte field, float stack spill before x87 fucompp against 0.0f, and the +0x0C esi induction bias. Scoping the temporary empty 12-byte string across the equality check and WriteFieldString call matches the exact /EHsc SEH state transitions (0 to -1) and destructor placement. Edge Cases: If CResGFF::AddList returns 0, the entire 13-element loop is skipped, but the trailing byte flag at this+0x1144 is still conditionally written directly onto pStruct if non-zero.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nIndex;
    CResStruct() : m_nIndex(0xFFFFFFFF) {}
};

struct CResList {
    uint32_t m_nField0;
    uint32_t m_nField4;
    CResList() : m_nField0(0xFFFFFFFF), m_nField4(0xFFFFFFFF) {}
};

struct BioString {
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    BioString(const char* sz);
    ~BioString();
    int operator==(const BioString& rhs) const;
};

struct CResGFF {
    int AddList(CResList* pList, CResStruct* pStruct, const char* szFieldID);
    int AddListElement(CResStruct* pStruct, CResList* pList, uint32_t nStructID);
    void WriteFieldString(CResStruct* pStruct, const BioString* pVal, const char* szFieldID);
    void WriteFieldBYTE(CResStruct* pStruct, uint8_t nVal, const char* szFieldID);
    void WriteFieldDWORD(CResStruct* pStruct, uint32_t nVal, const char* szFieldID);
    void WriteFieldINT(CResStruct* pStruct, int32_t nVal, const char* szFieldID);
    void WriteFieldFLOAT(CResStruct* pStruct, float fVal, const char* szFieldID);
};

struct SaveSlotEntry {
    BioString m_sName;
    uint8_t m_bFlag0C;
    uint8_t m_bFlag0D;
    uint8_t m_pad0E[2];
    int32_t m_nField10;
    int32_t m_nField14;
    uint8_t m_bFlag18;
    uint8_t m_pad19[3];
    BioString m_sTag;
    float m_fField28;
    uint32_t m_dwField2C;
    uint32_t m_dwField30;
    uint8_t m_pad34[0x20];
    int32_t m_nField54;
    uint8_t m_pad58[8];
    uint8_t m_bField60;
    uint8_t m_pad61[0x23];
    int32_t m_nField84;
    int32_t m_nField88;
};

struct GameSaveObject {
    uint8_t m_pad000[0xA28];
    SaveSlotEntry m_entries[13];
    uint8_t m_bFinalFlag;

    void sub_004e7750(CResGFF* pGFF, CResStruct* pStruct);
};

void GameSaveObject::sub_004e7750(CResGFF* pGFF, CResStruct* pStruct) {
    CResList list;
    CResStruct itemStruct;

    if (pGFF->AddList(&list, pStruct, "ListField")) {
        for (int i = 0; i < 13; ++i) {
            pGFF->AddListElement(&itemStruct, &list, 0);
            pGFF->WriteFieldString(&itemStruct, &m_entries[i].m_sName, "Field01");
            uint8_t b0 = m_entries[i].m_bFlag0C;
            if (b0 != 0) {
                pGFF->WriteFieldBYTE(&itemStruct, b0, "Field02");
            }
            uint8_t b1 = m_entries[i].m_bFlag0D;
            if (b1 != 0) {
                pGFF->WriteFieldBYTE(&itemStruct, b1, "Field03");
            }
            int32_t n0 = m_entries[i].m_nField10;
            if (n0 != 0) {
                pGFF->WriteFieldINT(&itemStruct, n0, "Field04");
            }
            int32_t n1 = m_entries[i].m_nField14;
            if (n1 != 0) {
                pGFF->WriteFieldINT(&itemStruct, n1, "Field05");
            }
            uint8_t b2 = m_entries[i].m_bFlag18;
            if (b2 != 0) {
                pGFF->WriteFieldBYTE(&itemStruct, b2, "Field06");
            }
            {
                BioString defStr("");
                if (!(m_entries[i].m_sTag == defStr)) {
                    pGFF->WriteFieldString(&itemStruct, &m_entries[i].m_sTag, "Field07");
                }
            }
            float f = m_entries[i].m_fField28;
            if (f != 0.0f) {
                pGFF->WriteFieldFLOAT(&itemStruct, f, "Field08");
            }
            pGFF->WriteFieldDWORD(&itemStruct, m_entries[i].m_dwField2C, "Field09");
            pGFF->WriteFieldDWORD(&itemStruct, m_entries[i].m_dwField30, "Field10");
            int32_t n2 = m_entries[i].m_nField54;
            if (n2 != 0) {
                pGFF->WriteFieldINT(&itemStruct, n2, "Field11");
            }
            int32_t n3 = m_entries[i].m_bField60;
            if (n3 != 0) {
                pGFF->WriteFieldINT(&itemStruct, n3, "Field12");
            }
            int32_t n4 = m_entries[i].m_nField84;
            if (n4 != 0) {
                pGFF->WriteFieldINT(&itemStruct, n4, "Field13");
            }
            int32_t n5 = m_entries[i].m_nField88;
            if (n5 != -1) {
                pGFF->WriteFieldINT(&itemStruct, n5, "Field14");
            }
        }
    }
    uint8_t bf = m_bFinalFlag;
    if (bf != 0) {
        pGFF->WriteFieldBYTE(pStruct, bf, "Field15");
    }
}
