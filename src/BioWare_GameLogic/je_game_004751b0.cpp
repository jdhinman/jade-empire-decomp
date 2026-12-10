// Function: je_game_004751b0
// Address:  0x004751b0 (402 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:22:04.208Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004751b0
/*
 * Notes:
 * CHexGridParser::GetHexGridPatches (BioWare_GameLogic.cpp / `.\hexgridparser.cpp`, 0x004751b0, 402 bytes) parses text-based hex-grid navigation patch definitions for area placeable objects, binding each state's collision patch block to its corresponding runtime `CPlaceableObject`.
 * 
 * Parameters & Key Struct Layout:
 * - Implicit `this` (`CHexGridParser*`) exposes `FindNextToken(const char* pStart, const char* pEnd, int* pnTokenLen)` (`0x00474d90`) and `ParseStateBlock(const char* pStart, const char* pEnd, int* pnTokenLen, void* pState)` (`0x00474f70`).
 * - `pBuffer` and `pBufferEnd` delimit the parsed HEX text buffer.
 * - Global `g_pAppManager` (`0x0076c924`) provides `m_pClientExoApp` at +0xA0 (`CClientExoApp::GetPlaceableByUniqueId` at `0x00461440`), which returns a `CPlaceableObject*` supporting `AllocateHexGridStates` (`0x004a8d20`) and `GetHexGridState` (`0x004a8e00`).
 * - Global `g_pExoDebug` (`0x0076c588`) holds `CExoDebugInternal* m_pInternal` at +0x08 (`WriteToErrorFile` at `0x005a3290`).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches the first token via `FindNextToken` and loops while `pToken != NULL`, `pToken != (const char*)-1`, and `bResult != 0`.
 * 2. Parses an unsigned placeable unique ID with `sscanf(pToken, "%u", &nUniqueId)`. On success, looks up the placeable; on failure, logs an error at `.\hexgridparser.cpp` line `0x10F` (`271`) and leaves `pPlaceable = NULL`.
 * 3. Advances to the next token and validates the `"StateCount"` prefix (`strncmp(pToken, "StateCount", 10) == 0`). If missing, logs an error at line `0x13D` (`317`) and sets `bResult = 0`.
 * 4. Otherwise converts `atoi(pToken + 10)` into `nStateCount`, allocates state slots on `pPlaceable`, iterates `while (pToken != 0 && i < nStateCount)` calling `ParseStateBlock` (clearing `nTokenLen = 0` between states), then fetches the next placeable token and sets `bResult = 1`.
 * 
 * Modding & Codegen Notes:
 * - Even when a placeable ID cannot be found, the parser still consumes all `nStateCount` blocks with `pState = NULL` so subsequent valid placeables in the HEX file continue parsing cleanly.
 * - Writing `while (pToken != 0 && i < nStateCount)` allows MSVC 7.1 to eliminate the redundant entry null-check on `pToken` (already checked by the outer `if`) and emit the exact `cmp edi, ebx` header and `test esi, esi; jne` latch.
 */

#include "je_common.h"

extern "C" {
int __cdecl sscanf(const char* pBuffer, const char* pFormat, ...);
int __cdecl strncmp(const char* pStr1, const char* pStr2, unsigned int nCount);
int __cdecl atoi(const char* pStr);
}

class CExoDebugInternal {
public:
    void WriteToErrorFile(int nLine, const char* pFile, const char* pMessage);
};

struct CExoDebug {
    unsigned char m_pad00[0x08];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

class CPlaceableObject {
public:
    int AllocateHexGridStates(int nStateCount);
    void* GetHexGridState(int nStateIndex);
};

class CClientExoApp {
public:
    CPlaceableObject* GetPlaceableByUniqueId(unsigned int nUniqueId);
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CHexGridParser {
public:
    const char* FindNextToken(const char* pStart, const char* pEnd, int* pnTokenLen);
    const char* ParseStateBlock(const char* pStart, const char* pEnd, int* pnTokenLen, void* pState);
    int GetHexGridPatches(const char* pBuffer, const char* pBufferEnd);
};

int CHexGridParser::GetHexGridPatches(const char* pBuffer, const char* pBufferEnd) {
    int nTokenLen;
    int bResult = 1;
    const char* pToken = FindNextToken(pBuffer, pBufferEnd, &nTokenLen);
    while (pToken != 0 && pToken != (const char*)-1 && bResult) {
        unsigned int nUniqueId;
        CPlaceableObject* pPlaceable;
        if (sscanf(pToken, "%u", &nUniqueId) == 1) {
            CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
            pPlaceable = pClient->GetPlaceableByUniqueId(nUniqueId);
        } else {
            g_pExoDebug->m_pInternal->WriteToErrorFile(
                0x10F,
                ".\\hexgridparser.cpp",
                "CHexGridParser::GetHexGridPatches(): Could not find placeable by the given unique id"
            );
            pPlaceable = 0;
        }
        pToken = FindNextToken(pToken + nTokenLen, pBufferEnd, &nTokenLen);
        if (pToken != 0 && strncmp(pToken, "StateCount", 10) == 0) {
            int nStateCount = atoi(pToken + 10);
            int bAllocOk;
            if (pPlaceable != 0) {
                bAllocOk = pPlaceable->AllocateHexGridStates(nStateCount);
            } else {
                bAllocOk = 0;
            }
            int i = 0;
            while (pToken != 0 && i < nStateCount) {
                void* pState;
                if (pPlaceable != 0 && bAllocOk != 0) {
                    pState = pPlaceable->GetHexGridState(i);
                } else {
                    pState = 0;
                }
                pToken = ParseStateBlock(pToken + nTokenLen, pBufferEnd, &nTokenLen, pState);
                ++i;
                if (i < nStateCount) {
                    nTokenLen = 0;
                }
            }
            pToken = FindNextToken(pToken, pBufferEnd, &nTokenLen);
            bResult = 1;
        } else {
            g_pExoDebug->m_pInternal->WriteToErrorFile(
                0x13D,
                ".\\hexgridparser.cpp",
                "CHexGridParser::GetHexGridPatches(): HEX parser did not find expected tag \"StateCount\"."
            );
            bResult = 0;
        }
    }
    return bResult;
}
