// Function: je_anim_004a74d0
// Address:  0x004a74d0 (1053 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:42.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a74d0
/*
 * Notes:
 * Animation_Skeleton.cpp __thiscall GFF deserialization loader (VA 0x004A74D0, 1053 bytes, 316 instructions, 1 unused stack arg with ret 0x4, local frame 0x4C, standard MSVC /EHsc fs:0x0 unwind handler). Operates on a CResGFF-derived animation skeleton data object: checks that the GFF data pointer at +0x94 is non-null and retrieves the root CResStruct (4-byte ID initialized to -1) via GetTopLevelStruct (je_res_00651120); if either fails, returns 0 early before pushing ebp/edi. Reads seven BYTE fields via ReadFieldBYTE (je_res_006519e0) zero-extended into 32-bit members at +0xA0, +0xA4, +0xA8, +0xAC, +0xB0, +0xB4, and +0xBC, one 16-bit WORD field via ReadFieldWORD (je_res_00651ae0) into +0xC4, a zero-extended BYTE into +0xC0, and a raw BYTE into +0xC6. Next reads two 12-byte BioString members (+0xC8 and +0xD4) via ReadFieldString (je_res_00651e90) using scoped default BioString instances (SEH states 0/1 and 2/3, releasing temporary return values and defaults via je_render_005a1a50) and one 20-byte BioLocString (+0xE0: 12-byte BioString at +0x00, int32 strref at +0x0C defaulting to -1, int32 flags at +0x10 defaulting to 1) via ReadFieldLocString (je_res_00651f80, SEH states 4/5) whose inline operator= assigns the +0x0C strref before calling BioString::operator= (je_crt_00653700) and then copies +0x10, after which +0xF0 is explicitly forced to 1. Finally resolves a child GFF struct via GetStructFromStruct; if missing, returns 0 cleanly restoring fs:0x0. Otherwise dispatches ten channel loader calls on the embedded channel table at +0xF4 for channel IDs 0x01, 0x02, 0x03, 0x08, 0x06, 0x07, 0x00, 0x13, 0x1C, and 0x1D (storing each status into the address-taken bSuccess slot at F+0x00, with the final dead store elided before returning 1).
 */

#include "je_common.h"

struct CResStruct {
    int32_t m_nStructID;
    CResStruct() : m_nStructID(-1) {}
};

struct BioString {
    char *m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    BioString();
    BioString(const char *szText);
    ~BioString();
    BioString &operator=(const BioString &other);
};

struct BioLocString {
    BioString m_sText;
    int32_t m_nStrRef;
    int32_t m_nFlags;

    BioLocString() : m_nStrRef(-1), m_nFlags(1) {}
    BioLocString &operator=(const BioLocString &other) {
        m_nStrRef = other.m_nStrRef;
        m_sText = other.m_sText;
        m_nFlags = other.m_nFlags;
        return *this;
    }
};

struct AnimSkeletonData;

struct AnimChannelTable {
    int32_t LoadChannel(int32_t nChannelId, AnimSkeletonData *pGff, CResStruct *pStruct, const char *szField);
};

struct AnimSkeletonData {
    uint8_t m_pad00[0x94];
    void *m_pGffData;
    uint8_t m_pad98[0x08];
    uint32_t m_nFieldA0;
    uint32_t m_nFieldA4;
    uint32_t m_nFieldA8;
    uint32_t m_nFieldAC;
    uint32_t m_nFieldB0;
    uint32_t m_nFieldB4;
    uint32_t m_nFieldB8;
    uint32_t m_nFieldBC;
    uint32_t m_nFieldC0;
    uint16_t m_wFieldC4;
    uint8_t m_bFieldC6;
    uint8_t m_padC7;
    BioString m_sFieldC8;
    BioString m_sFieldD4;
    BioLocString m_locFieldE0;
    AnimChannelTable m_channels;

    int32_t GetTopLevelStruct(CResStruct *pStruct);
    uint8_t ReadFieldBYTE(CResStruct *pStruct, const char *szField, int32_t *pSuccess, uint8_t nDefault);
    uint16_t ReadFieldWORD(CResStruct *pStruct, const char *szField, int32_t *pSuccess, uint16_t nDefault);
    BioString ReadFieldString(CResStruct *pStruct, const char *szField, int32_t *pSuccess, const BioString &sDefault = BioString(""));
    BioLocString ReadFieldLocString(CResStruct *pStruct, const char *szField, int32_t *pSuccess, const BioLocString &locDefault = BioLocString());
    int32_t GetStructFromStruct(CResStruct *pDest, CResStruct *pSrc, const char *szField);

    int32_t sub_004a74d0(int32_t nParam);
};

int32_t AnimSkeletonData::sub_004a74d0(int32_t nParam) {
    CResStruct topStruct;
    CResStruct subStruct;
    int32_t bSuccess;

    if (!m_pGffData) {
        return 0;
    }
    if (!GetTopLevelStruct(&topStruct)) {
        return 0;
    }

    m_nFieldA0 = ReadFieldBYTE(&topStruct, "FieldA0", &bSuccess, 0);
    m_nFieldA4 = ReadFieldBYTE(&topStruct, "FieldA4", &bSuccess, 0);
    m_nFieldA8 = ReadFieldBYTE(&topStruct, "FieldA8", &bSuccess, 0);
    m_nFieldAC = ReadFieldBYTE(&topStruct, "FieldAC", &bSuccess, 0);
    m_nFieldB0 = ReadFieldBYTE(&topStruct, "FieldB0", &bSuccess, 0);
    m_nFieldB4 = ReadFieldBYTE(&topStruct, "FieldB4", &bSuccess, 0);
    m_nFieldBC = ReadFieldBYTE(&topStruct, "FieldBC", &bSuccess, 0);
    m_wFieldC4 = ReadFieldWORD(&topStruct, "FieldC4", &bSuccess, 0);
    m_nFieldC0 = ReadFieldBYTE(&topStruct, "FieldC0", &bSuccess, 0);
    m_bFieldC6 = ReadFieldBYTE(&topStruct, "FieldC6", &bSuccess, 0);

    {
        BioString def1("");
        m_sFieldC8 = ReadFieldString(&topStruct, "FieldC8", &bSuccess, def1);
    }
    {
        BioString def2("");
        m_sFieldD4 = ReadFieldString(&topStruct, "FieldD4", &bSuccess, def2);
    }
    {
        BioLocString defLoc;
        m_locFieldE0 = ReadFieldLocString(&topStruct, "FieldE0", &bSuccess, defLoc);
    }
    m_locFieldE0.m_nFlags = 1;

    if (!GetStructFromStruct(&subStruct, &topStruct, "SubStruct")) {
        return 0;
    }

    bSuccess = m_channels.LoadChannel(0x1, this, &subStruct, "Ch01");
    bSuccess = m_channels.LoadChannel(0x2, this, &subStruct, "Ch02");
    bSuccess = m_channels.LoadChannel(0x3, this, &subStruct, "Ch03");
    bSuccess = m_channels.LoadChannel(0x8, this, &subStruct, "Ch08");
    bSuccess = m_channels.LoadChannel(0x6, this, &subStruct, "Ch06");
    bSuccess = m_channels.LoadChannel(0x7, this, &subStruct, "Ch07");
    bSuccess = m_channels.LoadChannel(0x0, this, &subStruct, "Ch00");
    bSuccess = m_channels.LoadChannel(0x13, this, &subStruct, "Ch13");
    bSuccess = m_channels.LoadChannel(0x1c, this, &subStruct, "Ch1c");
    bSuccess = m_channels.LoadChannel(0x1d, this, &subStruct, "Ch1d");
    return 1;
}
