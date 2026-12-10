// Function: je_game_00690bd0
// Address:  0x00690bd0 (823 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:25:07.395Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00690bd0
/*
 * Notes:
 * CMGObjManager::LoadParams (0x00690bd0, 823 bytes, mgobjmanager.cpp) loads flyer mini-game model configuration tables from mgmodels.2da and applies matching model scale overrides to the player ship and active target ship models.
 * 
 * Parameters & Layout:
 * - this (CMGObjManager*): invokes LoadEnemyModels(C2DA*) (0x0068f400) and LoadPickupModels(C2DA*) (0x0068eb70).
 * - Globals: g_pExoBase (m_pDebug at +0x08), g_PlayerResRef (CResRef at 0x8885f8), g_pMiniGameHost (CMiniGameHost* at 0x8885d4, m_pTargetObj at +0x444), g_fPlayerModelScale (float at 0x769dc0).
 * - CMGTargetObj: m_ResRef14 at +0x14, m_ResRef18C at +0x18c, methods SetScale1(float) (0x00688f20) and SetScale2(float) (0x00689500).
 * - C2DA (0x84 bytes): m_RowList at +0x1c with virtual GetCount() (+0x08) and GetStringEntry(row, col, CExoString*) (+0x0c), plus GetFloatEntry(row, col, float*) (0x00658410).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs four local CExoStrings (sModelName, sPlayerModel, sEnemyModel1, sEnemyModel2) and allocates C2DA("mgmodels", 0) (passing CResRef by value). If allocation fails, sets bResult = 0 and returns.
 * 2. Calls p2DA->Load2DArray(); on failure logs mgobjmanager.cpp:0x56 ("CMGObjManager::LoadParams(): Could not load mgmodels.2da") but continues.
 * 3. Evaluates bResult = LoadEnemyModels(p2DA) && LoadPickupModels(p2DA).
 * 4. Initializes fScale = 1.0f, converts g_PlayerResRef into sPlayerModel via GetResRefStr(), and if g_pMiniGameHost->GetTargetObj() is non-null converts its m_ResRef18C and m_ResRef14 into sEnemyModel1 and sEnemyModel2.
 * 5. Iterates every row of mgmodels.2da (m_RowList.GetCount()). For each row where column 0 string and column 1 float succeed, lowercases sModelName via AsLowerCase() and compares against the lowercased sPlayerModel (storing g_fPlayerModelScale = fScale), or if target object exists against lowercased sEnemyModel1 (SetScale1) and sEnemyModel2 (SetScale2).
 * 6. Deletes p2DA, destroys all four local CExoStrings in reverse order, and returns bResult.
 * 
 * Codegen Details:
 * - Nine C++ EH unwind states cover the four local CExoStrings (0..3), new C2DA (4), and the four by-value AsLowerCase() temporary CExoStrings (5..8) occupying esp+0x4c..0x7b.
 * - Assigning bResult = 0 in the else branch keeps ebp = 0 live from prologue through the row loop and null-p2DA fallback, matching all 216 instructions and sub esp, 0x6c exactly.
 */

struct CExoDebug {
    void LogError(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nReserved;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    int32_t operator==(const CExoString& rhs) const;
    CExoString AsLowerCase() const;
};

struct CResRef {
    char m_szName[16];

    CResRef(const char* szName);
    void GetResRefStr(CExoString* pOutStr);
};

class C2DARowList {
public:
    virtual void V00();
    virtual void V01();
    virtual int32_t GetCount(); // +0x08
    virtual int32_t GetStringEntry(int32_t nRow, int32_t nCol, CExoString* pOut); // +0x0c
};

class C2DA {
public:
    unsigned char m_pad04[0x18];
    C2DARowList m_RowList; // +0x1c
    unsigned char m_pad20[0x64];

    C2DA(CResRef resRef, int32_t bKeepLoaded);
    virtual ~C2DA();
    int32_t Load2DArray();
    int32_t GetFloatEntry(int32_t nRow, int32_t nCol, float* pOut);
};

struct CMGTargetObj {
    unsigned char m_pad00[0x14];
    CResRef m_ResRef14;  // +0x14
    unsigned char m_pad24[0x168];
    CResRef m_ResRef18C; // +0x18c

    void SetScale1(float fScale);
    void SetScale2(float fScale);
};

struct CMiniGameHost {
    unsigned char m_pad00[0x444];
    CMGTargetObj* m_pTargetObj; // +0x444
    CMGTargetObj* GetTargetObj() { return m_pTargetObj; }
};

extern CResRef g_PlayerResRef;
extern CMiniGameHost* g_pMiniGameHost;
extern float g_fPlayerModelScale;

class CMGObjManager {
public:
    int32_t LoadEnemyModels(C2DA* p2DA);
    int32_t LoadPickupModels(C2DA* p2DA);
    int32_t LoadParams();
};

int32_t CMGObjManager::LoadParams() {
    CExoString sModelName;
    CExoString sPlayerModel;
    CExoString sEnemyModel1;
    CExoString sEnemyModel2;
    int32_t bResult;

    C2DA* p2DA = new C2DA("mgmodels", 0);
    if (p2DA) {
        if (!p2DA->Load2DArray()) {
            g_pExoBase->m_pDebug->LogError(0x56, ".\\mgobjmanager.cpp",
                "CMGObjManager::LoadParams(): Could not load mgmodels.2da");
        }

        bResult = (LoadEnemyModels(p2DA) && LoadPickupModels(p2DA));

        float fScale = 1.0f;
        g_PlayerResRef.GetResRefStr(&sPlayerModel);
        if (g_pMiniGameHost->GetTargetObj()) {
            g_pMiniGameHost->GetTargetObj()->m_ResRef18C.GetResRefStr(&sEnemyModel1);
            g_pMiniGameHost->GetTargetObj()->m_ResRef14.GetResRefStr(&sEnemyModel2);
        }

        for (int32_t i = 0; i < p2DA->m_RowList.GetCount(); i++) {
            if (p2DA->m_RowList.GetStringEntry(i, 0, &sModelName) &&
                p2DA->GetFloatEntry(i, 1, &fScale)) {
                sModelName = sModelName.AsLowerCase();
                if (sModelName == sPlayerModel.AsLowerCase()) {
                    g_fPlayerModelScale = fScale;
                } else if (g_pMiniGameHost->GetTargetObj()) {
                    if (sModelName == sEnemyModel1.AsLowerCase()) {
                        g_pMiniGameHost->GetTargetObj()->SetScale1(fScale);
                    } else if (sModelName == sEnemyModel2.AsLowerCase()) {
                        g_pMiniGameHost->GetTargetObj()->SetScale2(fScale);
                    }
                }
            }
        }

        delete p2DA;
    } else {
        bResult = 0;
    }

    return bResult;
}
