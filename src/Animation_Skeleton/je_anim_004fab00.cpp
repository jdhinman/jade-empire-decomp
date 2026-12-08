// Function: je_anim_004fab00
// Address:  0x004fab00 (556 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:59:57.965Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fab00
/*
 * Notes:
 * AnimationSkeleton::Save (light-data part), a __thiscall method taking (GffWriter* pGff, GffStruct* pStruct) and returning int (ret 0x8). Engine role: it persists the skeleton's light settings into a GFF structure. Flow: (1) call BaseSave; on 0 return 0. (2) write skeleton field at +0x1BC when nonzero. (3) call the embedded sub-component's Save at this+0x198. (4) compute hasData = (m_pData != 0) and write it as a byte default. (5) if data exists, write: flag byte (light field 0x20 if nonzero else 0x00, both volatile DWORD reads), field 0x9C unconditionally, then default-writes for 0x64/0x68/0x6C/0x80, a tagged vector at +0x74 via a temporary GffTempString("Tag"), defaults for 0x84/0x88/0x94/0x98, and finally field 0x54 as float with default 90.0f. Invariants: all writes go through GffWriter thiscall helpers with (pStruct, value, label) argument order; volatile on field 0x20 is required, otherwise the second read is folded away; the 90.0f default compares via x87 fucompp + fnstsw/test ah,0x44. Edge cases: null m_pData skips the whole block; zero fields are omitted by the default-write helpers. Compiler quirk: the this-load scheduling at a call site is decided by list scheduling of the join block, so branch structure matters even when the emitted call sequence is semantically identical.
 */

#include "je_common.h"

struct GffStruct;

struct GffTempString {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    GffTempString(const char *str);
    ~GffTempString();
};

struct GffWriter {
    void WriteFieldByte(GffStruct *pStruct, uint8_t value, const char *label);
    void WriteFieldInt(GffStruct *pStruct, int32_t value, const char *label);
    void WriteFieldFloat(GffStruct *pStruct, float value, const char *label);
    void WriteFieldVector(GffStruct *pStruct, const Vector3 *vec, const char *label, const GffTempString &tag);

    void WriteByteDefault(GffStruct *pStruct, uint8_t value, const char *label) {
        if (value != 0) {
            WriteFieldByte(pStruct, value, label);
        }
    }
    void WriteIntDefault(GffStruct *pStruct, int32_t value, const char *label, int32_t defVal) {
        if (value != defVal) {
            WriteFieldInt(pStruct, value, label);
        }
    }
    void WriteFloatDefault(GffStruct *pStruct, float value, const char *label, float defVal) {
        if (value != defVal) {
            WriteFieldFloat(pStruct, value, label);
        }
    }
};

struct SkeletonSubComponent {
    uint8_t m_pad[0x20];
    int32_t Save(GffWriter *pGff, GffStruct *pStruct);
};

struct SkeletonLightData {
    int32_t m_nField00;
    uint8_t m_pad04[0x1c];
    volatile int32_t m_nField20;
    uint8_t m_pad24[0x30];
    float m_fField54;
    uint8_t m_pad58[0x0c];
    int32_t m_nField64;
    int32_t m_nField68;
    int32_t m_nField6C;
    uint32_t m_pad70;
    Vector3 m_vField74;
    int32_t m_nField80;
    int32_t m_nField84;
    int32_t m_nField88;
    uint8_t m_pad8C[0x08];
    int32_t m_nField94;
    int32_t m_nField98;
    int32_t m_nField9C;
};

struct AnimationSkeleton {
    uint8_t m_pad00[0x198];
    SkeletonSubComponent m_sub198;
    SkeletonLightData *m_pData;
    int32_t m_nField1BC;

    int32_t BaseSave(GffWriter *pGff, GffStruct *pStruct);
    int32_t sub_004fab00(GffWriter *pGff, GffStruct *pStruct);
};

int32_t AnimationSkeleton::sub_004fab00(GffWriter *pGff, GffStruct *pStruct) {
    if (!BaseSave(pGff, pStruct)) {
        return 0;
    }
    pGff->WriteIntDefault(pStruct, m_nField1BC, "Field1BC", 0);
    if (!m_sub198.Save(pGff, pStruct)) {
        return 0;
    }
    int32_t hasData = (m_pData != 0);
    pGff->WriteByteDefault(pStruct, (uint8_t)hasData, "HasData");
    if (hasData) {
        if (m_pData->m_nField20 != 0) {
            int32_t flag = m_pData->m_nField20;
            pGff->WriteByteDefault(pStruct, (uint8_t)flag, "Flag");
        } else {
            int32_t flag = m_pData->m_nField00;
            pGff->WriteByteDefault(pStruct, (uint8_t)flag, "Flag");
        }
        int32_t f9c = m_pData->m_nField9C;
        pGff->WriteFieldInt(pStruct, f9c, "Field9C");
        SkeletonLightData *pData = m_pData;
        pGff->WriteIntDefault(pStruct, pData->m_nField64, "Field64", 0);
        pGff->WriteIntDefault(pStruct, pData->m_nField68, "Field68", 0);
        pGff->WriteIntDefault(pStruct, pData->m_nField6C, "Field6C", 0);
        pGff->WriteIntDefault(pStruct, pData->m_nField80, "Field80", 0);
        {
            GffTempString tag("Tag");
            pGff->WriteFieldVector(pStruct, &pData->m_vField74, "Field74", tag);
        }
        pGff->WriteIntDefault(pStruct, pData->m_nField84, "Field84", 0);
        pGff->WriteIntDefault(pStruct, pData->m_nField88, "Field88", 1);
        pGff->WriteIntDefault(pStruct, pData->m_nField94, "Field94", 0);
        pGff->WriteIntDefault(pStruct, pData->m_nField98, "Field98", 1);
        float val = (float)(uint8_t)m_pData->m_fField54;
        pGff->WriteFloatDefault(pStruct, val, "Field54", 90.0f);
    }
    return 1;
}
