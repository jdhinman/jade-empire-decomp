// Function: je_game_004e79d0
// Address:  0x004e79d0 (986 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:18:55.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e79d0
/*
 * Notes:
 * `CPartyManager::LoadHenchList` (`0x004e79d0`, `__thiscall`, 2 parameters: `CResGFF* pGFF`, `CResStruct* pStruct`) deserializes the player's follower/henchman roster and active follower selection from a saved-game GFF structure into the party manager instance.
 * 
 * ### Data Layout & Fields
 * - `CPartyManager` stores a fixed array of 13 `CHenchmanEntry` records (each `0x8C` / 140 bytes) starting at `this + 0xA28` through `this + 0x1143`, followed by the currently selected follower index `unsigned char m_nSelected` at `this + 0x1144`.
 * - Each `CHenchmanEntry` contains: `CExoString m_sBaseResRef` (`+0x00`), `unsigned char m_nState` (`+0x0C`), `unsigned char m_nState2` (`+0x0D`), `int m_bAvailable` (`+0x10`), `int m_bAvailable2` (`+0x14`), `unsigned char m_nLevel` (`+0x18`), `CExoString m_sCombatScript` (`+0x1C`), `float m_fCombatTime` (`+0x28`), `unsigned int m_nCombatMode` (`+0x2C`), `unsigned int m_nCombatModeType` (`+0x30`), `int m_nHmPortType` (`+0x54`), `unsigned char m_nCurSubtype` (`+0x60`), `int m_bFollowPlayer` (`+0x84`), and `int m_nCurrAppearance` (`+0x88`).
 * 
 * ### Algorithm & Fallback Behavior
 * 1. Calls `pGFF->GetList(&listHench, pStruct, "HenchList")`. If present, iterates `i = 0..12`, reading each list element into a local `CResStruct` and deserializing `BaseResref` (defaulting to `GetDefaultBaseResRef(i)`), `State`, `State2`, `Available`, `Available2`, `Level`, `CombatScript`, and `CurSubtype`.
 * 2. Checks `pGFF->GetFieldType(&sHench, "CombatTime", 0)`: if legacy GFF type `4` (DWORD), reads `ReadFieldDWORD` and converts unsigned 32-bit to `float`; otherwise reads `ReadFieldFLOAT`.
 * 3. Reads `CombatMode` with default from 2DA table `0x54` (followers table) column `2`, validates it via `IsValidCombatMode(i, m_nCombatMode)`, and re-applies the table `0x54` column `2` default if invalid. Reads `CombatModeType` with default from table `0x54` column `9`, followed by `HmPortType`, `FollowPlayer`, and `CurrAppearance` (default `-1`).
 * 4. Reads `Selected` (`BYTE`, default `0`) into `m_nSelected`. If `m_nSelected != 0xFF`, ensures GUI panel `0x21` (follower HUD panel) exists via `g_pAppManager->m_pGuiManager->GetPanel(0x21)` / `CreatePanel(0x21, 0)` and updates it via `SetFollower(m_nSelected, m_aHenchmen[m_nSelected].m_nCurSubtype)`.
 * 
 * ### Compiler & Codegen Notes
 * - Compiled with MSVC 7.1 `/O2 /EHsc /G7`, allocating a `0x48`-byte stack frame with 4 SEH unwind states covering the two `CExoString` read/assign temporaries (`BaseResref` and `CombatScript`).
 * - An inline `GetTableDefaultInt(int nRow, int nCol)` helper caching `C2DA* pTable = g_pRules->m_pTables->GetTable(0x54)` ensures `GetTable` evaluates before `GetINTEntry` argument pushes, and scoping `CExoString sEmpty("")` reproduces exact stack-frame address reuse and scratch-register allocation.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* sText);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CResStruct {
    int m_nID;

    CResStruct() : m_nID(-1) {}
};

struct CResList {
    int m_nID;
    int m_nCount;

    CResList() : m_nID(-1), m_nCount(-1) {}
};

class CResGFF {
public:
    int GetList(CResList* pList, CResStruct* pStruct, const char* sLabel);
    int GetListElement(CResStruct* pOutStruct, CResList* pList, int nIndex);
    int GetFieldType(CResStruct* pStruct, const char* sLabel, int nParam);

    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* sLabel, int* pSuccess, unsigned char nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStruct, const char* sLabel, int* pSuccess, unsigned int nDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* sLabel, int* pSuccess, int nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* sLabel, int* pSuccess, float fDefault);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* sLabel, int* pSuccess, const CExoString& sDefault);
};

class C2DA {
public:
    void GetINTEntry(int nRow, int nColumn, int* pOutValue);
};

class C2DATableList {
public:
    C2DA* GetTable(int nTableId);
};

class CRules {
public:
    C2DATableList* m_pTables;
};

extern CRules* g_pRules;

class CGuiPanel {
public:
    void SetFollower(unsigned char nFollower, unsigned char nSubtype);
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelId);
    void CreatePanel(int nPanelId, int nParam);
};

class CAppManager {
public:
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager; // +0xB4
};

extern CAppManager* g_pAppManager;

struct CHenchmanEntry {
    CExoString m_sBaseResRef;      // +0x00..+0x0B
    unsigned char m_nState;        // +0x0C
    unsigned char m_nState2;       // +0x0D
    unsigned char m_pad0E[2];      // +0x0E..+0x0F
    int m_bAvailable;              // +0x10
    int m_bAvailable2;             // +0x14
    unsigned char m_nLevel;        // +0x18
    unsigned char m_pad19[3];      // +0x19..+0x1B
    CExoString m_sCombatScript;    // +0x1C..+0x27
    float m_fCombatTime;           // +0x28
    unsigned int m_nCombatMode;    // +0x2C
    unsigned int m_nCombatModeType;// +0x30
    unsigned char m_pad34[0x20];   // +0x34..+0x53
    int m_nHmPortType;             // +0x54
    unsigned char m_pad58[8];      // +0x58..+0x5F
    unsigned char m_nCurSubtype;   // +0x60
    unsigned char m_pad61[0x23];   // +0x61..+0x83
    int m_bFollowPlayer;           // +0x84
    int m_nCurrAppearance;         // +0x88
};                                 // total 0x8C (140 bytes)

class CPartyManager {
public:
    unsigned char m_pad000[0xA28];
    CHenchmanEntry m_aHenchmen[13]; // +0xA28..+0x1143
    unsigned char m_nSelected;      // +0x1144

    CExoString GetDefaultBaseResRef(int nIndex);
    int IsValidCombatMode(int nIndex, unsigned int nMode);

    int GetTableDefaultInt(int nRow, int nCol) {
        int nVal = 0;
        C2DA* pTable = g_pRules->m_pTables->GetTable(0x54);
        pTable->GetINTEntry(nRow, nCol, &nVal);
        return nVal;
    }

    void LoadHenchList(CResGFF* pGFF, CResStruct* pStruct);
};

void CPartyManager::LoadHenchList(CResGFF* pGFF, CResStruct* pStruct)
{
    int bSuccess;
    CResList listHench;
    CResStruct sHench;

    if (pGFF->GetList(&listHench, pStruct, "HenchList")) {
        for (int i = 0; i < 13; i++) {
            pGFF->GetListElement(&sHench, &listHench, i);

            m_aHenchmen[i].m_sBaseResRef = pGFF->ReadFieldCExoString(&sHench, "BaseResref", &bSuccess, GetDefaultBaseResRef(i));
            m_aHenchmen[i].m_nState = pGFF->ReadFieldBYTE(&sHench, "State", &bSuccess, 0);
            m_aHenchmen[i].m_nState2 = pGFF->ReadFieldBYTE(&sHench, "State2", &bSuccess, 0);
            m_aHenchmen[i].m_bAvailable = pGFF->ReadFieldINT(&sHench, "Available", &bSuccess, 0);
            m_aHenchmen[i].m_bAvailable2 = pGFF->ReadFieldINT(&sHench, "Available2", &bSuccess, 0);
            m_aHenchmen[i].m_nLevel = pGFF->ReadFieldBYTE(&sHench, "Level", &bSuccess, 0);
            {
                CExoString sEmpty("");
                m_aHenchmen[i].m_sCombatScript = pGFF->ReadFieldCExoString(&sHench, "CombatScript", &bSuccess, sEmpty);
            }
            m_aHenchmen[i].m_nCurSubtype = (unsigned char)pGFF->ReadFieldINT(&sHench, "CurSubtype", &bSuccess, 0);

            if (pGFF->GetFieldType(&sHench, "CombatTime", 0) == 4) {
                m_aHenchmen[i].m_fCombatTime = (float)pGFF->ReadFieldDWORD(&sHench, "CombatTime", &bSuccess, 0);
            } else {
                m_aHenchmen[i].m_fCombatTime = pGFF->ReadFieldFLOAT(&sHench, "CombatTime", &bSuccess, 0.0f);
            }

            m_aHenchmen[i].m_nCombatMode = pGFF->ReadFieldDWORD(&sHench, "CombatMode", &bSuccess, GetTableDefaultInt(i, 2));

            if (!IsValidCombatMode(i, m_aHenchmen[i].m_nCombatMode)) {
                m_aHenchmen[i].m_nCombatMode = GetTableDefaultInt(i, 2);
            }

            m_aHenchmen[i].m_nCombatModeType = pGFF->ReadFieldDWORD(&sHench, "CombatModeType", &bSuccess, GetTableDefaultInt(i, 9));

            m_aHenchmen[i].m_nHmPortType = pGFF->ReadFieldINT(&sHench, "HmPortType", &bSuccess, 0);
            m_aHenchmen[i].m_bFollowPlayer = pGFF->ReadFieldINT(&sHench, "FollowPlayer", &bSuccess, 0);
            m_aHenchmen[i].m_nCurrAppearance = pGFF->ReadFieldINT(&sHench, "CurrAppearance", &bSuccess, -1);
        }
    }

    m_nSelected = pGFF->ReadFieldBYTE(pStruct, "Selected", &bSuccess, 0);
    if (m_nSelected != 0xFF) {
        if (!g_pAppManager->m_pGuiManager->GetPanel(0x21)) {
            g_pAppManager->m_pGuiManager->CreatePanel(0x21, 0);
        }
        CGuiPanel* pPanel = g_pAppManager->m_pGuiManager->GetPanel(0x21);
        pPanel->SetFollower(m_nSelected, m_aHenchmen[m_nSelected].m_nCurSubtype);
    }
}
