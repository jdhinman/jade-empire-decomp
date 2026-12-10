// Function: je_crt_004d9370
// Address:  0x004d9370 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:58:28.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d9370
/*
 * Notes:
 * CAIState::SaveToGFF (0x004d9370, 319 bytes) serializes a creature's AI controller state into a child "AI" GFF structure within a save-game creature record, omitting fields equal to their default values before delegating sub-state serialization.
 * 
 * Parameters:
 * - this (ecx): CAIState* with m_nAILevel (+0x04), m_nFaction (+0x08), m_nPriorActivation (+0x0C), m_nStartActionCD (+0x24), m_nStartActionTOD (+0x28), m_nLastUpdateCD (+0x2C), m_nLastUpdateTOD (+0x30), m_nLockOnTarget (+0x54), m_nDelayedConver (+0x58), and m_bPlayerVisible (+0x10C).
 * - pRes (CResGFF*): target GFF archive writer.
 * - pParent (CResStruct*): parent creature GFF struct handle.
 * 
 * Algorithm and side effects:
 * 1. Initializes a local CResStruct aiStruct (-1) and registers it as child struct "AI" (type 0) under pParent via CResGFF::AddStruct (0x00652490).
 * 2. Writes default-eliding and unconditional GFF fields into aiStruct:
 *    - "PriorActivation" (INT != 0, 0x00652600), "DelayedConver" (INT != 0),
 *    - "AILevel" (DWORD unconditional, 0x00652650), "Faction" (DWORD != 5),
 *    - "StartActionCD" (INT != 0), "StartActionTOD" (INT != 0),
 *    - "LastUpdateCD" (INT unconditional), "LastUpdateTOD" (INT unconditional),
 *    - "LockOnTarget" (INT != g_nInvalidObjectId at 0x006e832c = -1),
 *    - "PlayerVisible" (BYTE != 0, 0x00652510).
 * 3. Calls CAIState::SaveSubState(pRes, &aiStruct) (0x004d90a0) and returns 1.
 * 
 * Codegen notes: Inline default-eliding CResGFF::WriteFieldINT/DWORD/BYTE wrappers reproduce both the zero/default guards and the uint8_t stack-argument spill for PlayerVisible at [esp+0x14].
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
};

class CResGFF {
public:
    void AddStruct(CResStruct* pOutStruct, CResStruct* pParent, const char* szLabel, uint32_t nType);
    void WriteFieldINT_Raw(CResStruct* pStruct, int32_t nValue, const char* szLabel);
    void WriteFieldDWORD_Raw(CResStruct* pStruct, uint32_t nValue, const char* szLabel);
    void WriteFieldBYTE_Raw(CResStruct* pStruct, uint8_t nValue, const char* szLabel);

    void WriteFieldINT(CResStruct* pStruct, int32_t nValue, const char* szLabel, int32_t nDefault) {
        if (nValue != nDefault) {
            WriteFieldINT_Raw(pStruct, nValue, szLabel);
        }
    }

    void WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szLabel, uint32_t nDefault) {
        if (nValue != nDefault) {
            WriteFieldDWORD_Raw(pStruct, nValue, szLabel);
        }
    }

    void WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, const char* szLabel) {
        if (nValue != 0) {
            WriteFieldBYTE_Raw(pStruct, nValue, szLabel);
        }
    }
};

extern int32_t g_nInvalidObjectId;

class CAIState {
public:
    uint8_t m_pad00[0x04];
    uint32_t m_nAILevel;
    uint32_t m_nFaction;
    int32_t m_nPriorActivation;
    uint8_t m_pad10[0x14];
    int32_t m_nStartActionCD;
    int32_t m_nStartActionTOD;
    int32_t m_nLastUpdateCD;
    int32_t m_nLastUpdateTOD;
    uint8_t m_pad34[0x20];
    int32_t m_nLockOnTarget;
    int32_t m_nDelayedConver;
    uint8_t m_pad5C[0xB0];
    uint8_t m_bPlayerVisible;

    void SaveSubState(CResGFF* pRes, CResStruct* pStruct);
    int32_t SaveToGFF(CResGFF* pRes, CResStruct* pParent);
};

int32_t CAIState::SaveToGFF(CResGFF* pRes, CResStruct* pParent) {
    CResStruct aiStruct;
    pRes->AddStruct(&aiStruct, pParent, "AI", 0);

    pRes->WriteFieldINT(&aiStruct, m_nPriorActivation, "PriorActivation", 0);
    pRes->WriteFieldINT(&aiStruct, m_nDelayedConver, "DelayedConver", 0);
    pRes->WriteFieldDWORD_Raw(&aiStruct, m_nAILevel, "AILevel");
    pRes->WriteFieldDWORD(&aiStruct, m_nFaction, "Faction", 5);
    pRes->WriteFieldINT(&aiStruct, m_nStartActionCD, "StartActionCD", 0);
    pRes->WriteFieldINT(&aiStruct, m_nStartActionTOD, "StartActionTOD", 0);
    pRes->WriteFieldINT_Raw(&aiStruct, m_nLastUpdateCD, "LastUpdateCD");
    pRes->WriteFieldINT_Raw(&aiStruct, m_nLastUpdateTOD, "LastUpdateTOD");
    pRes->WriteFieldINT(&aiStruct, m_nLockOnTarget, "LockOnTarget", g_nInvalidObjectId);
    pRes->WriteFieldBYTE(&aiStruct, m_bPlayerVisible, "PlayerVisible");

    SaveSubState(pRes, &aiStruct);
    return 1;
}
