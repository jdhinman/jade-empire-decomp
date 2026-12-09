// Function: je_game_00461360
// Address:  0x00461360 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:49:42.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461360
/*
 * Notes:
 * Searches the Aurora object table for the first game object of a given type in an area whose tag matches a case-insensitive prefix (`CObjectLookupTable::FindObjectByTag`, `BioWare_GameLogic.cpp`, `__thiscall`, `ret 0xc`, called by `0x006765c0`).
 * 
 * Parameters & key globals:
 * - `pszTag`: NUL-terminated tag string compared via `_strnicmp(pObj->m_sTag.CStr(), pszTag, strlen(pszTag))` (`0x006b2c80`; `m_sTag` sits at `+0x20` on `CGameObject`, `CStr()` at `0x00653f10`).
 * - `nAreaIndex`: Area bucket index; passing `0xffffffff` resolves the active area index from `g_pAppManager->m_pGameState->m_oidCurrentArea.GetIndex()` (`g_pAppManager` at `0x0076c924`, `m_pGameState` at `+0xa0`, `m_oidCurrentArea` at `+0x11c`).
 * - `nObjectType`: Object type filter; `-1` returns `NULL`.
 * - `CObjectID::GetIndex()` bitfield masks/shifts: `g_nObjectIdTypeFlag` (`0x006e8350`), `g_nObjectIdHighMask`/`Shift` (`0x006e8368`/`0x006e836c`), and `g_nObjectIdLowMask`/`Shift` (`0x006e8360`/`0x006e8364`).
 * 
 * Algorithm & side effects:
 * 1. If `nAreaIndex == 0xffffffff`, extracts the current area index using `CObjectID::GetIndex()`.
 * 2. If `nObjectType != -1`, initializes `bFound = 0` and iterates via `GetFirstObject(nAreaIndex, nObjectType, &nIterPos)` (`0x00461200`) and `GetNextObject(nAreaIndex, nObjectType, &nIterPos)` (`0x00460410`) while `pObj && !bFound`.
 * 3. Sets `bFound = 1` on a zero `_strnicmp` match, otherwise advances to the next object. If `nObjectType == -1`, sets `pObj = NULL`.
 * 4. Returns `pObj`.
 * 
 * Compiler codegen notes:
 * - Declaring `CGameObject* pObj;` uninitialized with `else { pObj = 0; }` and a single `return pObj;` reproduces all three shrink-wrapped epilogues (post-loop `pop edi`, `nObjectType == -1` `xor eax, eax`, and null-`GetFirstObject` `mov eax, esi`) and coalesces `bFound`/`nIterPos` onto dead argument slots `[esp+0x1c]`/`[esp+0x20]`.
 */

#include <string.h>

extern "C" int _strnicmp(const char* s1, const char* s2, size_t n);

extern uint32_t g_nObjectIdTypeFlag;
extern uint32_t g_nObjectIdLowMask;
extern uint32_t g_nObjectIdLowShift;
extern uint32_t g_nObjectIdHighMask;
extern uint32_t g_nObjectIdHighShift;

struct CObjectID {
    uint32_t m_nID;

    uint32_t GetIndex() const {
        if (m_nID & g_nObjectIdTypeFlag) {
            return (m_nID & g_nObjectIdHighMask) >> g_nObjectIdHighShift;
        }
        return (m_nID & g_nObjectIdLowMask) >> g_nObjectIdLowShift;
    }
};

struct CExoStringVal {
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr() const;
};

struct CGameObject {
    uint8_t m_aPad00[0x20];
    CExoStringVal m_sTag; // +0x20
};

struct CGameState {
    uint8_t m_aPad00[0x11c];
    CObjectID m_oidCurrentArea; // +0x11c
};

struct CExoApp {
    uint8_t m_aPad00[0xa0];
    CGameState* m_pGameState; // +0xa0
};

extern CExoApp* g_pAppManager;

struct CObjectLookupTable {
    CGameObject* GetFirstObject(uint32_t nAreaIndex, int nObjectType, uint32_t* pIterPos);
    CGameObject* GetNextObject(uint32_t nAreaIndex, int nObjectType, uint32_t* pIterPos);

    CGameObject* FindObjectByTag(const char* pszTag, uint32_t nAreaIndex, int nObjectType);
};

CGameObject* CObjectLookupTable::FindObjectByTag(const char* pszTag, uint32_t nAreaIndex, int nObjectType)
{
    if (nAreaIndex == 0xffffffff) {
        nAreaIndex = g_pAppManager->m_pGameState->m_oidCurrentArea.GetIndex();
    }

    CGameObject* pObj;
    if (nObjectType != -1) {
        uint32_t nIterPos;
        int bFound = 0;
        pObj = GetFirstObject(nAreaIndex, nObjectType, &nIterPos);

        while (pObj && !bFound) {
            if (_strnicmp(pObj->m_sTag.CStr(), pszTag, strlen(pszTag)) == 0) {
                bFound = 1;
            } else {
                pObj = GetNextObject(nAreaIndex, nObjectType, &nIterPos);
            }
        }
    } else {
        pObj = 0;
    }

    return pObj;
}
