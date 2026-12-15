// Function: je_game_00467a80
// Address:  0x00467a80 (432 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:35:56.804Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467a80
/*
 * Notes:
 * Looks up the row index in 2DA table `0xa1` matching the current active area's name and a caller-supplied room name (`CRoomTableLookup::FindRoomEntryIndex`, `__thiscall`, 1 arg `const CExoString& sRoomName`, returns `int` row index or `-1`).
 * 
 * Algorithm & data access:
 * - Fetches `g_pGameApp->m_pServer` (`g_pGameApp+0xa0`); if null, returns `-1`.
 * - Queries the active `CArea*` via `pServer->GetCurrentArea()` (`0x4246d0`) and retrieves 2DA table `0xa1` via `g_pRules->m_p2DAManager->Get2DA(0xa1)` (`0x65e030`). If either pointer is null, returns `-1`.
 * - Constructs local `CExoString` buffers `sArea` and `sRoom` (12 bytes each, SEH states `0` and `1`), then queries the 2DA row count via `p2DA->m_rowTable.GetNumRows()` (`C2DA+0x1c`, vtable slot `+0x08`).
 * - Iterates rows `0 .. nNumRows - 1`: reads the `"Area"` column into `sArea` and compares case-insensitively (`0x654780`) against `pArea->m_sAreaName` (`CArea+0x20`). On match, reads the `"Room"` column into `sRoom` and compares against `sRoomName`; on match, destroys `sRoom`/`sArea` and returns `i`.
 * - Falls through after the loop to destroy `sRoom`/`sArea` and return `-1`.
 * 
 * Codegen notes:
 * - Nested `if` statements destroy each implicit `CExoString("Area")` / `CExoString("Room")` temporary immediately after `GetCExoStringEntry` (SEH states `2` and `3`), avoiding conditional-destruction bitmasks.
 * - Implicit `const char*` -> `const CExoString&` conversion reloads `&temp` via `lea ecx` rather than reusing the constructor's `eax` return value.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* pszText);
    ~CExoString();

    int CompareNoCase(const CExoString& sOther) const;
};

class C2DARowTable {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual int GetNumRows();
};

class C2DA {
public:
    unsigned char m_pad04[0x18];
    C2DARowTable m_rowTable;

    virtual ~C2DA();
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOut);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    C2DAManager* m_p2DAManager;
};

class CArea {
public:
    unsigned char m_pad00[0x20];
    CExoString m_sAreaName;
};

class CServerExoApp {
public:
    CArea* GetCurrentArea();
};

class CGameApp {
public:
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServer;
};

extern CGameApp* g_pGameApp;
extern CRules* g_pRules;

class CRoomTableLookup {
public:
    int FindRoomEntryIndex(const CExoString& sRoomName);
};

int CRoomTableLookup::FindRoomEntryIndex(const CExoString& sRoomName) {
    CServerExoApp* pServer = g_pGameApp->m_pServer;
    if (pServer) {
        CArea* pArea = pServer->GetCurrentArea();
        C2DA* p2DA = g_pRules->m_p2DAManager->Get2DA(0xa1);
        if (p2DA && pArea) {
            CExoString sArea;
            CExoString sRoom;
            int nNumRows = p2DA->m_rowTable.GetNumRows();
            for (int i = 0; i < nNumRows; ++i) {
                if (p2DA->GetCExoStringEntry(i, "Area", &sArea)) {
                    if (sArea.CompareNoCase(pArea->m_sAreaName)) {
                        if (p2DA->GetCExoStringEntry(i, "Room", &sRoom)) {
                            if (sRoom.CompareNoCase(sRoomName)) {
                                return i;
                            }
                        }
                    }
                }
            }
        }
    }

    return -1;
}
