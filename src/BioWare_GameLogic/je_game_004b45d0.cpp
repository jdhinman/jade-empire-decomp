// Function: je_game_004b45d0
// Address:  0x004b45d0 (1468 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:23:03.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b45d0
/*
 * Notes:
 * Role & Subsystem:
 * CArea::SaveArea (0x004b45d0, .\carea.cpp) serializes an active Jade Empire game area into a BioWare GFF structure during save-game creation. It delegates base area data to CBaseArea::SaveArea, saves all nine typed game-object lists with debug assertions on failure, serializes optional ocean rendering parameters when an ocean object is present, saves area ambient sound state and global ambient subsystem data, and records current and override music track IDs.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CArea*, ecx/ebp): inherits CBaseArea; m_pAmbientData at +0x190, m_pOcean (COceanObject*) at +0x1c8, m_bOceanOverride (int) at +0x218, m_wOverrideMusic (uint16_t) at +0x254.
 * - pGFF (CResGFF*, stack +4/edi): provides WriteFieldWORD (0x6525b0), WriteFieldINT (0x652650), WriteFieldFLOAT (0x652710), WriteFieldVECTOR (0x652aa0), and WriteFieldVOID (0x652b20).
 * - pStruct (CResStruct*, stack +8/esi): target GFF struct handle.
 * - COceanObject (ebx): virtual getters at +0x98 (GetWaveHeight), +0x9c (GetWaveOffset), +0xa0 (GetWaveFreq), +0xa4 (GetWaveX), +0xa8 (GetWaveY), +0xac (GetClipRange), +0xb0 (GetHeight), +0xb4 (GetFresnel), +0xb8 (GetTiling), +0xbc (GetBounds); direct fields m_fUVDirX (+0x370), m_fUVDirY (+0x374), m_fUVSpeed (+0x390), and m_bEnabled (uint8_t, +0x3ac).
 * - Globals: g_pExoBase->m_pDebug (+0x08) for CExoDebug::Assert (0x6531f0), g_pAppManager->m_pAmbientSubsystem (+0xa8) for ambient save (0x401980), and g_pSoundManager->m_wCurrentMusic (+0x2a8).
 * 
 * Algorithm & Side Effects:
 * 1. Calls CBaseArea::SaveArea(pGFF, pStruct) (0x4d8840); returns 0 immediately on failure.
 * 2. Saves 9 object lists via CArea::SaveObjectList (0x4afd90): CrowdList (0xd), CreatureList (0x2), TriggerList (0x4), PlaceableList (0x9), WaypointList (0xb), SoundList (0xc), ProjectileList (0x8), StoreList (0xe), and CameraList (0xf), asserting with .\carea.cpp line numbers 0x68f..0x6b4 on any failure.
 * 3. Writes non-zero OceanOverride INT. If m_pOcean is non-null, writes non-zero OceanHeight, OceanFresnel, OceanEnabled, OceanUVDirX/Y, non-zero-vector OceanMin/OceanMax (via CVector operator== at 0x5c2930), OceanClipMin/Max, OceanTiling, OceanUVSpeed, and five 16-byte VOID wave arrays (OceanWaveX, OceanWaveY, OceanWaveFreq, OceanWaveHeight, OceanWaveOffset).
 * 4. Saves area ambients via SaveAmbients(pStruct, pGFF) (0x4ae210) if m_pAmbientData != 0, saves global ambient subsystem state, writes CurrentMusic and OverrideMusic WORD fields, and returns 1.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 (0x38 stack frame, zero SEH). Promoting m_bEnabled through an int local reproduces movzx eax; test eax, eax, and reusing the two UV float locals for GetClipRange coalesces them into the parameter stack slots [esp+0x50]/[esp+0x4c] to achieve the exact 0x38 frame across all 452 instructions.
 */

typedef int BOOL;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

BOOL __cdecl operator==(const CVector& a, const CVector& b);

struct CVector2D {
    float x, y;
};

struct CResStruct {};

struct CResGFF {
    void WriteFieldWORD(CResStruct* pStruct, uint16_t wValue, const char* szLabel);
    void WriteFieldINT(CResStruct* pStruct, int nValue, const char* szLabel);
    void WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szLabel);
    void WriteFieldVECTOR(CResStruct* pStruct, const CVector& vValue, const char* szLabel);
    void WriteFieldVOID(CResStruct* pStruct, const void* pData, uint32_t nSize, const char* szLabel);
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CAmbientSubsystem {
    void Save(CResGFF* pGFF, CResStruct* pStruct);
};

struct CAppManager {
    uint8_t m_pad00[0xa8];
    CAmbientSubsystem* m_pAmbientSubsystem;
};

extern CAppManager* g_pAppManager;

struct CSoundManager {
    uint8_t m_pad00[0x2a8];
    uint16_t m_wCurrentMusic;
};

extern CSoundManager* g_pSoundManager;

class COceanObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void GetWaveHeight(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveOffset(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveFreq(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveX(float* p0, float* p1, float* p2, float* p3);
    virtual void GetWaveY(float* p0, float* p1, float* p2, float* p3);
    virtual void GetClipRange(float* pMin, float* pMax);
    virtual float GetHeight();
    virtual float GetFresnel();
    virtual float GetTiling();
    virtual void GetBounds(CVector* pMin, CVector* pMax);

    uint8_t m_pad004[0x36c];
    float m_fUVDirX;
    float m_fUVDirY;
    uint8_t m_pad378[0x18];
    float m_fUVSpeed;
    uint8_t m_pad394[0x18];
    uint8_t m_bEnabled;
};

class CBaseArea {
public:
    BOOL SaveArea(CResGFF* pGFF, CResStruct* pStruct);
};

class CArea : public CBaseArea {
public:
    BOOL SaveArea(CResGFF* pGFF, CResStruct* pStruct);
    BOOL SaveObjectList(CResGFF* pGFF, CResStruct* pStruct, const char* szListName, int nObjType);
    void SaveAmbients(CResStruct* pStruct, CResGFF* pGFF);

    uint8_t m_pad000[0x190];
    void* m_pAmbientData;
    uint8_t m_pad194[0x34];
    COceanObject* m_pOcean;
    uint8_t m_pad1cc[0x4c];
    int m_bOceanOverride;
    uint8_t m_pad21c[0x38];
    uint16_t m_wOverrideMusic;
};

BOOL CArea::SaveArea(CResGFF* pGFF, CResStruct* pStruct) {
    if (!CBaseArea::SaveArea(pGFF, pStruct)) {
        return 0;
    }

    if (!SaveObjectList(pGFF, pStruct, "CrowdList", 0xd)) {
        g_pExoBase->m_pDebug->Assert(0x68f, ".\\carea.cpp", "Failed to save crowd object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "CreatureList", 0x2)) {
        g_pExoBase->m_pDebug->Assert(0x693, ".\\carea.cpp", "Failed to save creature object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "TriggerList", 0x4)) {
        g_pExoBase->m_pDebug->Assert(0x697, ".\\carea.cpp", "Failed to save trigger object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "PlaceableList", 0x9)) {
        g_pExoBase->m_pDebug->Assert(0x69b, ".\\carea.cpp", "Failed to save placeable object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "WaypointList", 0xb)) {
        g_pExoBase->m_pDebug->Assert(0x69f, ".\\carea.cpp", "Failed to save waypoint object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "SoundList", 0xc)) {
        g_pExoBase->m_pDebug->Assert(0x6a3, ".\\carea.cpp", "Failed to save sound object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "ProjectileList", 0x8)) {
        g_pExoBase->m_pDebug->Assert(0x6a7, ".\\carea.cpp", "Failed to save projectile object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "StoreList", 0xe)) {
        g_pExoBase->m_pDebug->Assert(0x6b0, ".\\carea.cpp", "Failed to save store object list.");
    }
    if (!SaveObjectList(pGFF, pStruct, "CameraList", 0xf)) {
        g_pExoBase->m_pDebug->Assert(0x6b4, ".\\carea.cpp", "Failed to save camera waypoint object list.");
    }

    if (m_bOceanOverride != 0) {
        pGFF->WriteFieldINT(pStruct, m_bOceanOverride, "OceanOverride");
    }

    COceanObject* pOcean = m_pOcean;
    if (pOcean != 0) {
        float fHeight = pOcean->GetHeight();
        if (fHeight != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fHeight, "OceanHeight");
        }

        float fFresnel = pOcean->GetFresnel();
        if (fFresnel != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fFresnel, "OceanFresnel");
        }

        int bEnabled = pOcean->m_bEnabled;
        if (bEnabled != 0) {
            pGFF->WriteFieldINT(pStruct, bEnabled, "OceanEnabled");
        }

        float fUVX = pOcean->m_fUVDirX;
        float fUVY = pOcean->m_fUVDirY;
        if (fUVX != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fUVX, "OceanUVDirX");
        }
        if (fUVY != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fUVY, "OceanUVDirY");
        }

        CVector vMin;
        CVector vMax;
        pOcean->GetBounds(&vMin, &vMax);
        if (!(vMin == CVector(0.0f, 0.0f, 0.0f))) {
            pGFF->WriteFieldVECTOR(pStruct, vMin, "OceanMin");
        }
        if (!(vMax == CVector(0.0f, 0.0f, 0.0f))) {
            pGFF->WriteFieldVECTOR(pStruct, vMax, "OceanMax");
        }

        pOcean->GetClipRange(&fUVX, &fUVY);
        if (fUVX != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fUVX, "OceanClipMin");
        }
        if (fUVY != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fUVY, "OceanClipMax");
        }

        float fTiling = pOcean->GetTiling();
        if (fTiling != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fTiling, "OceanTiling");
        }

        float fUVSpeed = pOcean->m_fUVSpeed;
        if (fUVSpeed != 0.0f) {
            pGFF->WriteFieldFLOAT(pStruct, fUVSpeed, "OceanUVSpeed");
        }

        float aWave[4];
        pOcean->GetWaveX(&aWave[0], &aWave[1], &aWave[2], &aWave[3]);
        pGFF->WriteFieldVOID(pStruct, aWave, 0x10, "OceanWaveX");

        pOcean->GetWaveY(&aWave[0], &aWave[1], &aWave[2], &aWave[3]);
        pGFF->WriteFieldVOID(pStruct, aWave, 0x10, "OceanWaveY");

        pOcean->GetWaveFreq(&aWave[0], &aWave[1], &aWave[2], &aWave[3]);
        pGFF->WriteFieldVOID(pStruct, aWave, 0x10, "OceanWaveFreq");

        pOcean->GetWaveHeight(&aWave[0], &aWave[1], &aWave[2], &aWave[3]);
        pGFF->WriteFieldVOID(pStruct, aWave, 0x10, "OceanWaveHeight");

        pOcean->GetWaveOffset(&aWave[0], &aWave[1], &aWave[2], &aWave[3]);
        pGFF->WriteFieldVOID(pStruct, aWave, 0x10, "OceanWaveOffset");
    }

    if (m_pAmbientData != 0) {
        SaveAmbients(pStruct, pGFF);
    }

    g_pAppManager->m_pAmbientSubsystem->Save(pGFF, pStruct);
    pGFF->WriteFieldWORD(pStruct, g_pSoundManager->m_wCurrentMusic, "CurrentMusic");
    pGFF->WriteFieldWORD(pStruct, m_wOverrideMusic, "OverrideMusic");

    return 1;
}
