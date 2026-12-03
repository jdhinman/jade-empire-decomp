// Function: je_game_004e26f0
// Address:  0x004e26f0 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:36.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e26f0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall GFF serialization method (VA 0x004E26F0, 140 bytes, ret 0x8, 0x10-byte local stack frame) on a game record object containing two 12-byte Vector3 fields at offsets +0x04 (m_vPrimary) and +0x10 (m_vSecondary). Parameters: ECX = this, [esp+0x4] = CResGFF* pResGFF (saved in EDI), [esp+0x8] = CResStruct* pParentStruct. Local stack layout places a 4-byte CResStruct (m_nStructIndex initialized to 0xFFFFFFFF / -1 via inline constructor) at frame+0x00 and a 12-byte zero Vector3 at frame+0x04..+0x0F. The method calls pResGFF->AddStruct(&resStruct, pParentStruct, label, 0) (je_res_00652490, __thiscall ret 0x10) to create a child GFF struct, unconditionally serializes m_vPrimary (+0x04) via pResGFF->WriteFieldVECTOR (je_res_00652aa0, __thiscall ret 0xC), and then compares m_vSecondary (+0x10) against a zero-initialized Vector3(0.0f, 0.0f, 0.0f) using the __cdecl vector comparator je_render_005c2930. Only when the comparison returns 0 (non-zero secondary vector) does it serialize m_vSecondary to the GFF struct, omitting default zero vectors to keep save/GFF payloads compact. MSVC 2003 advances ESI in place via `add esi, 0x10` once m_vPrimary is written since the base `this` pointer is dead thereafter, and schedules the -1 and 0.0f stores directly ahead of their respective calls. Always returns 1 (BOOL TRUE) regardless of whether the optional secondary vector was written.
 */

#include "je_common.h"

struct CResStruct {
    int32_t m_nStructIndex;
    CResStruct() : m_nStructIndex(-1) {}
};

struct CResGFF {
    void AddStruct(CResStruct *outStruct, CResStruct *parentStruct, const char *label, int32_t index);
    void WriteFieldVECTOR(CResStruct *resStruct, const Vector3 *value, const char *label);
};

extern int32_t __cdecl VectorEqual(const Vector3 *a, const Vector3 *b);

extern const char g_szStructLabel[];
extern const char g_szFirstVecLabel[];
extern const char g_szSecondVecLabel[];

struct GameTransformRecord {
    uint32_t m_nField00;
    Vector3 m_vPrimary;
    Vector3 m_vSecondary;

    int32_t sub_004e26f0(CResGFF *pResGFF, CResStruct *pParentStruct);
};

int32_t GameTransformRecord::sub_004e26f0(CResGFF *pResGFF, CResStruct *pParentStruct) {
    CResStruct resStruct;
    pResGFF->AddStruct(&resStruct, pParentStruct, g_szStructLabel, 0);
    pResGFF->WriteFieldVECTOR(&resStruct, &m_vPrimary, g_szFirstVecLabel);
    Vector3 vZero;
    vZero.x = 0.0f;
    vZero.y = 0.0f;
    vZero.z = 0.0f;
    if (!VectorEqual(&m_vSecondary, &vZero)) {
        pResGFF->WriteFieldVECTOR(&resStruct, &m_vSecondary, g_szSecondVecLabel);
    }
    return 1;
}
