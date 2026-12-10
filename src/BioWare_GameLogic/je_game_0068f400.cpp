// Function: je_game_0068f400
// Address:  0x0068f400 (990 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:32:39.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068f400
/*
 * Notes:
 * `CMiniGame::LoadEnemyTemplates` (`0x0068f400`, `__thiscall`, 1 parameter: `C2DA* pModelsTable`, returns `int`) loads the shooting minigame's enemy definitions from the `"mgenemies"` 2DA table into a dynamically allocated array on `CMiniGame`, resolving each enemy's pickup type and model scale factor.
 * 
 * ### Data Layout & Fields
 * - `CMiniGame` stores `CMiniGameEnemyTemplate* m_pEnemyTemplates` at `this + 0x2097C` and `int m_nNumEnemyTemplates` at `this + 0x20980`.
 * - Each `CMiniGameEnemyTemplate` record is `0x54` (84) bytes with non-trivial constructor (`0x0068e200`) and destructor (`0x00681850`): `CExoString m_sName` (`+0x00`), `int m_nHitPoints` (`+0x0C`), `int m_nPoints` (`+0x10`), `int m_nModelType` (`+0x14`), `int m_nWeaponType` (`+0x18`), `int m_nFireRate` (`+0x1C`), `CExoString m_sFireSound` (`+0x20`), `int m_nDamage` (`+0x2C`), `int m_nArmor` (`+0x30`), `CExoString m_sModelName` (`+0x34`), `float m_fScale` (`+0x40`), `CExoString m_sDeathSound` (`+0x44`), and `int m_nPickupType` (`+0x50`).
 * 
 * ### Algorithm & Side Effects
 * 1. Allocates `C2DA* pTable = new C2DA("mgenemies", 0)` and loads it via `Load2DArray()`. On success, allocates `new CMiniGameEnemyTemplate[pTable->GetNumRows()]` into `m_pEnemyTemplates`.
 * 2. Loops `i = 0 .. pTable->GetNumRows() - 1`, reading columns `1..7` (`Name`, `ModelType`, `HitPoints`, `Points`, `WeaponType`, `FireRate`, `FireSound`) in a short-circuiting boolean chain; normalizes `"*"` in `m_sFireSound` to `""`.
 * 3. Continues the short-circuiting `bSuccess` chain across columns `8..11` (`Damage`, `Armor`, `ModelName`, `DeathSound`), normalizing `"*"` in `m_sDeathSound` to `""`, then reads column `12` into a local `CExoString sPickupType`.
 * 4. Maps `sPickupType` against the global string pointers (`"BODY"` -> `1`, `"MIND"` -> `2`, `"SPIRIT"` -> `3`, otherwise `0`) into `m_nPickupType`.
 * 5. Calls `FindModelRow(pEntry, pModelsTable)` (`0x0068e260`): if a valid row (`!= -1`) is found, reads column `1` via `pModelsTable->GetFLOATEntry(nModelRow, 1, &pEntry->m_fScale)`, defaulting `m_fScale` to `1.0f` on failure or missing row.
 * 6. If `bSuccess` holds after the loop, records `m_nNumEnemyTemplates = pTable->GetNumRows()`; otherwise destroys `m_pEnemyTemplates` via `delete[]` and sets `m_nNumEnemyTemplates = 0`. Deletes `pTable` and returns `bSuccess`.
 * 
 * ### Compiler & Codegen Notes
 * - Compiled with MSVC 7.1 `/O2 /EHsc /G7`, `0x1C`-byte local frame and 3 SEH states (0: `new C2DA`, 1: `new[] CMiniGameEnemyTemplate` via `__ehvec_ctor`, 2: local `CExoString sPickupType`).
 * - Inline `C2DA::GetNumRows()` / `GetCExoStringEntry()` forwarding through the embedded `C2DATableBase` subobject at `+0x1C` and implicit `CResRef("mgenemies")` construction directly into outgoing stack arguments reproduce all 325/325 instructions identically.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* sText);
    int operator==(const char* sText) const;
};

class CResRef {
public:
    unsigned int m_nData[4];

    CResRef(const char* sName);
};

class C2DATableBase {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOutValue);
};

class C2DA {
public:
    virtual ~C2DA();

    unsigned char m_pad04[0x18];
    C2DATableBase m_tableBase;   // +0x1C
    unsigned char m_pad20[0x64]; // total 0x84

    C2DA(CResRef resRef, int bAutoRequest);

    int Load2DArray();
    int GetINTEntry(int nRow, int nCol, int* pOutValue);
    int GetFLOATEntry(int nRow, int nCol, float* pOutValue);

    int GetNumRows() {
        return m_tableBase.GetNumRows();
    }

    int GetCExoStringEntry(int nRow, int nCol, CExoString* pOutValue) {
        return m_tableBase.GetCExoStringEntry(nRow, nCol, pOutValue);
    }
};

struct CMiniGameEnemyTemplate {
    CExoString m_sName;       // +0x00..+0x0B
    int m_nHitPoints;         // +0x0C
    int m_nPoints;            // +0x10
    int m_nModelType;         // +0x14
    int m_nWeaponType;        // +0x18
    int m_nFireRate;          // +0x1C
    CExoString m_sFireSound;  // +0x20..+0x2B
    int m_nDamage;            // +0x2C
    int m_nArmor;             // +0x30
    CExoString m_sModelName;  // +0x34..+0x3F
    float m_fScale;           // +0x40
    CExoString m_sDeathSound; // +0x44..+0x4F
    int m_nPickupType;        // +0x50

    CMiniGameEnemyTemplate();
    ~CMiniGameEnemyTemplate();
};                            // total 0x54 (84 bytes)

extern const char* g_sPickupBody;
extern const char* g_sPickupMind;
extern const char* g_sPickupSpirit;

class CMiniGame {
public:
    unsigned char m_pad00000[0x2097C];
    CMiniGameEnemyTemplate* m_pEnemyTemplates; // +0x2097C
    int m_nNumEnemyTemplates;                  // +0x20980

    int FindModelRow(CMiniGameEnemyTemplate* pTemplate, C2DA* pModelsTable);
    int LoadEnemyTemplates(C2DA* pModelsTable);
};

int CMiniGame::LoadEnemyTemplates(C2DA* pModelsTable)
{
    int bSuccess = 0;
    C2DA* pTable = new C2DA("mgenemies", 0);
    if (pTable) {
        if (pTable->Load2DArray()) {
            m_pEnemyTemplates = new CMiniGameEnemyTemplate[pTable->GetNumRows()];
            if (m_pEnemyTemplates) {
                for (int i = 0; i < pTable->GetNumRows(); i++) {
                    CMiniGameEnemyTemplate* pEntry = &m_pEnemyTemplates[i];

                    bSuccess =
                        pTable->GetCExoStringEntry(i, 1, &pEntry->m_sName) &&
                        pTable->GetINTEntry(i, 2, &pEntry->m_nModelType) &&
                        pTable->GetINTEntry(i, 3, &pEntry->m_nHitPoints) &&
                        pTable->GetINTEntry(i, 4, &pEntry->m_nPoints) &&
                        pTable->GetINTEntry(i, 5, &pEntry->m_nWeaponType) &&
                        pTable->GetINTEntry(i, 6, &pEntry->m_nFireRate) &&
                        pTable->GetCExoStringEntry(i, 7, &pEntry->m_sFireSound);

                    if (pEntry->m_sFireSound == "*") {
                        pEntry->m_sFireSound = "";
                    }

                    bSuccess =
                        bSuccess &&
                        pTable->GetINTEntry(i, 8, &pEntry->m_nDamage) &&
                        pTable->GetINTEntry(i, 9, &pEntry->m_nArmor) &&
                        pTable->GetCExoStringEntry(i, 10, &pEntry->m_sModelName) &&
                        pTable->GetCExoStringEntry(i, 11, &pEntry->m_sDeathSound);

                    if (pEntry->m_sDeathSound == "*") {
                        pEntry->m_sDeathSound = "";
                    }

                    CExoString sPickupType;
                    bSuccess = bSuccess && pTable->GetCExoStringEntry(i, 12, &sPickupType);

                    if (sPickupType == g_sPickupBody) {
                        pEntry->m_nPickupType = 1;
                    } else if (sPickupType == g_sPickupMind) {
                        pEntry->m_nPickupType = 2;
                    } else if (sPickupType == g_sPickupSpirit) {
                        pEntry->m_nPickupType = 3;
                    } else {
                        pEntry->m_nPickupType = 0;
                    }

                    int nModelRow = FindModelRow(pEntry, pModelsTable);
                    if (nModelRow != -1) {
                        if (!pModelsTable->GetFLOATEntry(nModelRow, 1, &pEntry->m_fScale)) {
                            pEntry->m_fScale = 1.0f;
                        }
                    } else {
                        pEntry->m_fScale = 1.0f;
                    }
                }

                if (bSuccess) {
                    m_nNumEnemyTemplates = pTable->GetNumRows();
                } else {
                    if (m_pEnemyTemplates) {
                        delete[] m_pEnemyTemplates;
                    }
                    m_nNumEnemyTemplates = 0;
                }
            }
        }
        delete pTable;
    }
    return bSuccess;
}
