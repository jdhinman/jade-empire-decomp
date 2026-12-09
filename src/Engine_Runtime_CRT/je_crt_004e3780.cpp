// Function: je_crt_004e3780
// Address:  0x004e3780 (704 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:18:36.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3780
/*
 * Notes:
 * Subsystem & Role:
 * `CFogEffectController::ApplyFogPreset` (`Engine_Runtime_CRT.cpp`) applies a fog color and distance transition defined by a row in 2DA table `0x49`, either restoring the current area's default lighting-preset fog values or reading RGB color and distance directly from the 2DA table.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `CFogEffectController*`): holds `CGameArea* m_pArea` at `+0x00`.
 * - `nRow` (`int`): row index in 2DA table `0x49`.
 * - `CGameArea`: stores `int m_nLightingPresetIndex` at `+0x38` and exposes `GetEnvironment()`.
 * - `CAreaEnvironment`: stores `CAreaLightingPreset* m_pPresets` at `+0x1c4` and `int m_nPresetCount` at `+0x20c`.
 * - `CAreaLightingPreset` (size `0x1b4` = 436 bytes): `float m_fFogDistance` at `+0x84` and `CVector m_vFogColor` at `+0x88`.
 * - `CFogColorTransition` (size `0x44`, type `0x66`) and `CFogDistanceTransition` (size `0x2c`, type `0x19`), both inheriting from `CEnvTransition`.
 * 
 * Algorithm & Side Effects:
 * Fetches 2DA table `0x49` from `g_pRules->m_p2DATables->Get2DA(0x49)` and reads the `"RestoreDefault"` integer column. If `nRestoreDefault > 0` and `m_pArea->GetEnvironment()->GetLightingPreset(m_pArea->m_nLightingPresetIndex)` is non-null, copies `m_vFogColor` and `m_fFogDistance` from that preset. Otherwise reads columns 1–4 as `(fR, fG, fB, fFogDistance)` and assigns `vColor = CVector(fR, fG, fB)`. Reads column 6 as a default-zero integer flag (`GetINTEntryOrZero`), reads column 5 as `fDuration`, allocates and activates both `CFogColorTransition(0x66, vColor, fDuration, nFlag)` and `CFogDistanceTransition(0x19, fFogDistance, fDuration, nFlag)`, and returns `1`.
 * 
 * Codegen Notes:
 * Inlining `C2DA::GetINTEntryOrZero(nRow, 6)` scopes `nVal` inside the helper so MSVC 7.1 overlaps the `operator new` temporaries onto the `nRow`/`fR` slot (`[esp+0x50]`), collapsing the frame from `0x34` to `0x30` while emitting the branchless `neg esi; sbb esi, esi; and esi, nVal` idiom.
 */

// CFogEffectController::ApplyFogPreset - BioWare Aurora Engine 2DA Fog Transition Effect

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(const char* szStr);
    ~CExoString();
};

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class C2DA {
public:
    int GetFLOATEntry(int nRow, int nCol, float* pfOut);
    int GetINTEntry(int nRow, int nCol, int* pnOut);
    int GetINTEntry(int nRow, const CExoString& sCol, int* pnOut);

    int GetINTEntryOrZero(int nRow, int nCol) {
        int nVal;
        return GetINTEntry(nRow, nCol, &nVal) ? nVal : 0;
    }
};

class C2DATableManager {
public:
    C2DA* Get2DA(int nTableID);
};

class CRules {
public:
    C2DATableManager* m_p2DATables; // +0x00
};

extern CRules* g_pRules;

struct CAreaLightingPreset {
    unsigned char m_nPad00[0x84];
    float m_fFogDistance;          // +0x84
    CVector m_vFogColor;           // +0x88
    unsigned char m_nPad94[0x120]; // total size 0x1b4 (436 bytes)
};

class CAreaEnvironment {
public:
    unsigned char m_nPad00[0x1c4];
    CAreaLightingPreset* m_pPresets; // +0x1c4
    unsigned char m_nPad1c8[0x44];
    int m_nPresetCount;              // +0x20c

    CAreaLightingPreset* GetLightingPreset(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nPresetCount) {
            return 0;
        }
        return &m_pPresets[nIndex];
    }
};

class CGameArea {
public:
    unsigned char m_nPad00[0x38];
    int m_nLightingPresetIndex; // +0x38

    CAreaEnvironment* GetEnvironment();
};

class CEnvTransition {
public:
    void Activate();
};

class CFogColorTransition : public CEnvTransition {
public:
    unsigned char m_nPad00[0x44]; // size 0x44

    CFogColorTransition(int nType, const CVector& vColor, float fDuration, int nFlag);
};

class CFogDistanceTransition : public CEnvTransition {
public:
    unsigned char m_nPad00[0x2c]; // size 0x2c

    CFogDistanceTransition(int nType, float fDistance, float fDuration, int nFlag);
};

class CFogEffectController {
public:
    CGameArea* m_pArea; // +0x00

    int ApplyFogPreset(int nRow);
};

int CFogEffectController::ApplyFogPreset(int nRow) {
    C2DA* pTable = g_pRules->m_p2DATables->Get2DA(0x49);
    float fFogDistance = 0.0f;
    float fDuration = 0.0f;
    CVector vColor;
    int nRestoreDefault = 0;

    pTable->GetINTEntry(nRow, "RestoreDefault", &nRestoreDefault);
    if (nRestoreDefault > 0 && m_pArea->GetEnvironment()->GetLightingPreset(m_pArea->m_nLightingPresetIndex) != 0) {
        vColor = m_pArea->GetEnvironment()->GetLightingPreset(m_pArea->m_nLightingPresetIndex)->m_vFogColor;
        fFogDistance = m_pArea->GetEnvironment()->GetLightingPreset(m_pArea->m_nLightingPresetIndex)->m_fFogDistance;
    } else {
        float fR = 0.0f;
        float fG = 0.0f;
        float fB = 0.0f;
        pTable->GetFLOATEntry(nRow, 1, &fR);
        pTable->GetFLOATEntry(nRow, 2, &fG);
        pTable->GetFLOATEntry(nRow, 3, &fB);
        pTable->GetFLOATEntry(nRow, 4, &fFogDistance);
        vColor = CVector(fR, fG, fB);
    }

    int nFlag = pTable->GetINTEntryOrZero(nRow, 6);
    pTable->GetFLOATEntry(nRow, 5, &fDuration);

    CFogColorTransition* pColorTrans = new CFogColorTransition(0x66, vColor, fDuration, nFlag);
    CFogDistanceTransition* pDistTrans = new CFogDistanceTransition(0x19, fFogDistance, fDuration, nFlag);
    pColorTrans->Activate();
    pDistTrans->Activate();
    return 1;
}
