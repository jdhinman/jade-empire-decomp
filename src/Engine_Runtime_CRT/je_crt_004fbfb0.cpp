// Function: je_crt_004fbfb0
// Address:  0x004fbfb0 (718 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:57:36.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbfb0
/*
 * Notes:
 * CNWSArea::LoadAreaCombatData(CResGFF* pRes, CResStruct* pStruct) deserializes an area's encounter, combat-zone, random-reward, initial camera angle, and 2DA arena-ID configuration from a GFF resource structure.
 * 
 * Parameters and Key Struct Offsets:
 * - `this` (`CNWSArea*`, `ecx` -> `ebx`): Inherits from `CNWSObject`, containing `CGameObjectId m_oidSelf` at `+0x08`, `CExoString m_sTag` at `+0x20`, `CNWSSubArea m_cSubArea` at `+0x198`, `CCombatArea* m_pCombatArea` at `+0x1B8`, and `int32_t m_nRandomEncounter` at `+0x1BC`.
 * - `pRes` (`CResGFF*`, `[esp+4]` -> `edi`) and `pStruct` (`CResStruct*`, `[esp+8]` -> `esi`): Active GFF reader and area root struct.
 * - `CCombatArea` (allocated at `0xA4` bytes when `CombatArea` is nonzero):
 *   - `+0x20`: `int32_t m_bCombatActive` (`CombatActive` BYTE)
 *   - `+0x54`: `float m_fInitialCamAngle` (`InitialCamAngle` FLOAT, default `90.0f` = `0x42B40000`)
 *   - `+0x64..+0x98`: Random-reward fields (`RRewardXP`, `RRewardSilver`, `RRewardTreasure`, `RRewardPUpClass` CExoString at `+0x74`, `RRewardPUpChance` at `+0x80`, `RRewardWeight` at `+0x84`, `RRewardRefresh` default `1` at `+0x88`, `RRewardWOver` at `+0x94`, `RRewardActive` default `1` at `+0x98`)
 *   - `+0x9C`: `int32_t m_nCombatMusicState` (`CombatMusicState` INT)
 *   - `+0xA0`: `int32_t m_nArenaId` (looked up from 2DA table `0xB4` column `0` using `m_sTag`)
 * 
 * Algorithm and Side Effects:
 * 1. Calls `CNWSObject::LoadObject(pRes, pStruct)`; returns `0` immediately on failure.
 * 2. Reads `RandomEncounter` into `m_nRandomEncounter`, then loads `m_cSubArea`; returns `0` on failure.
 * 3. Reads `CombatArea` (BYTE). If nonzero, allocates `new CCombatArea(m_oidSelf)` (passing `CGameObjectId` by value with self-assignment guard inside EH state `0`), populates `m_bCombatActive`, `m_nCombatMusicState`, all nine `RReward*` fields, and `m_fInitialCamAngle`.
 * 4. Queries `g_pTwoDimArrays->m_pTable->Get2DA(0xB4)->GetINTEntry(m_sTag, 0, &nArenaId)` and stores `nArenaId` (or `0` if missing) into `m_pCombatArea->m_nArenaId`.
 * 5. Returns `1` on completion.
 * 
 * Compiler and Codegen Details:
 * - Inline setters `CCombatArea::SetCombatActive` and `CCombatArea::SetCombatMusicState` preserve exact scheduling around `ReadFieldBYTE`/`ReadFieldINT` without leaking `lea [esp+0x14]` past the `[ecx+0x20]` store.
 * - Caching `CCombatArea* pCombat = m_pCombatArea` keeps `ebp` pinned across all `RReward*` reads while `CTwoDimArrayTable* pTable = g_pTwoDimArrays->m_pTable` matches the exact `Get2DA(0xB4)->GetINTEntry` call sequence.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* szText);
    CExoString(const CExoString& sOther);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
};

class CResStruct;

class CResGFF {
public:
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szField, int32_t& bSuccess, uint8_t nDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, int32_t nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szField, int32_t& bSuccess, float fDefault);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szField, int32_t& bSuccess, const CExoString& sDefault);
};

struct CGameObjectId {
    uint32_t m_nId;

    CGameObjectId() {}
    CGameObjectId(const CGameObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class C2DA {
public:
    int32_t GetINTEntry(const CExoString& sRow, int32_t nColumn, int32_t* pOutValue);
};

class CTwoDimArrayTable {
public:
    C2DA* Get2DA(int32_t nTableId);
};

class CTwoDimArrays {
public:
    CTwoDimArrayTable* m_pTable;
};

extern CTwoDimArrays* g_pTwoDimArrays;

class CCombatArea {
public:
    uint8_t m_pad00[0x20];
    int32_t m_bCombatActive;
    uint8_t m_pad24[0x30];
    float m_fInitialCamAngle;
    uint8_t m_pad58[0x0C];
    int32_t m_nRewardXP;
    int32_t m_nRewardSilver;
    int32_t m_nRewardTreasure;
    uint8_t m_pad70[0x04];
    CExoString m_sRewardPUpClass;
    int32_t m_nRewardPUpChance;
    int32_t m_nRewardWeight;
    int32_t m_nRewardRefresh;
    uint8_t m_pad8C[0x08];
    int32_t m_nRewardWOver;
    int32_t m_nRewardActive;
    int32_t m_nCombatMusicState;
    int32_t m_nArenaId;

    void SetCombatActive(int32_t bActive) { m_bCombatActive = bActive; }
    void SetCombatMusicState(int32_t nState) { m_nCombatMusicState = nState; }
    CCombatArea(CGameObjectId oidArea);
};

class CNWSObject {
public:
    uint8_t m_pad00[0x08];
    CGameObjectId m_oidSelf;
    uint8_t m_pad0C[0x14];
    CExoString m_sTag;

    int32_t LoadObject(CResGFF* pRes, CResStruct* pStruct);
};

class CNWSSubArea {
public:
    uint8_t m_pad00[0x20];

    int32_t Load(CResGFF* pRes, CResStruct* pStruct);
};

class CNWSArea : public CNWSObject {
public:
    uint8_t m_pad2C[0x198 - 0x2C];
    CNWSSubArea m_cSubArea;
    CCombatArea* m_pCombatArea;
    int32_t m_nRandomEncounter;

    int32_t LoadAreaCombatData(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CNWSArea::LoadAreaCombatData(CResGFF* pRes, CResStruct* pStruct) {
    int32_t bSuccess = 1;

    if (!LoadObject(pRes, pStruct)) {
        return 0;
    }

    m_nRandomEncounter = pRes->ReadFieldINT(pStruct, "RandomEncounter", bSuccess, 0);

    if (!m_cSubArea.Load(pRes, pStruct)) {
        return 0;
    }

    int32_t bCombatArea = pRes->ReadFieldBYTE(pStruct, "CombatArea", bSuccess, 0);
    if (bCombatArea) {
        m_pCombatArea = new CCombatArea(m_oidSelf);
        m_pCombatArea->SetCombatActive(pRes->ReadFieldBYTE(pStruct, "CombatActive", bSuccess, 0));
        m_pCombatArea->SetCombatMusicState(pRes->ReadFieldINT(pStruct, "CombatMusicState", bSuccess, 0));

        CCombatArea* pCombat = m_pCombatArea;
        pCombat->m_nRewardXP = pRes->ReadFieldINT(pStruct, "RRewardXP", bSuccess, 0);
        pCombat->m_nRewardSilver = pRes->ReadFieldINT(pStruct, "RRewardSilver", bSuccess, 0);
        pCombat->m_nRewardTreasure = pRes->ReadFieldINT(pStruct, "RRewardTreasure", bSuccess, 0);
        pCombat->m_nRewardPUpChance = pRes->ReadFieldINT(pStruct, "RRewardPUpChance", bSuccess, 0);
        {
            CExoString sDefault("");
            pCombat->m_sRewardPUpClass = pRes->ReadFieldCExoString(pStruct, "RRewardPUpClass", bSuccess, sDefault);
        }
        pCombat->m_nRewardWeight = pRes->ReadFieldINT(pStruct, "RRewardWeight", bSuccess, 0);
        pCombat->m_nRewardRefresh = pRes->ReadFieldINT(pStruct, "RRewardRefresh", bSuccess, 1);
        pCombat->m_nRewardWOver = pRes->ReadFieldINT(pStruct, "RRewardWOver", bSuccess, 0);
        pCombat->m_nRewardActive = pRes->ReadFieldINT(pStruct, "RRewardActive", bSuccess, 1);

        m_pCombatArea->m_fInitialCamAngle = pRes->ReadFieldFLOAT(pStruct, "InitialCamAngle", bSuccess, 90.0f);

        int32_t nArenaId;
        CTwoDimArrayTable* pTable = g_pTwoDimArrays->m_pTable;
        if (!pTable->Get2DA(0xB4)->GetINTEntry(m_sTag, 0, &nArenaId)) {
            m_pCombatArea->m_nArenaId = 0;
        } else {
            m_pCombatArea->m_nArenaId = nArenaId;
        }
    }

    return 1;
}
