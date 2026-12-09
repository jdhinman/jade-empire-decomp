// Function: je_crt_00552cd0
// Address:  0x00552cd0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:04:21.433Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552cd0
/*
 * Notes:
 * Subsystem: GUI Style Selection / Player Style Eligibility (`CGuiStyleList`, `CCreature`, `CStyleData`).
 * 
 * Role: `CGuiStyleList::IsStyleSelectable(int nStyleID)` (`__thiscall`, 1 stack parameter) determines whether combat style `nStyleID` is eligible for selection by the active player, checking ownership, excluded IDs (`1`, `12`), excluded categories (`1`, `2`), and per-style restriction flags.
 * 
 * Parameters & Key Struct Offsets:
 * - `nStyleID` (`[esp+0x18]`, cached in `edi`): Style identifier to test.
 * - `g_pApp` (`0x76c924`) -> `m_pGame` (`+0xa0`): `CGameManager::GetActivePlayer()` (`0x424700`).
 * - `CCreature` (`esi`):
 *   - `HasStyle(int nSlot, int nCategory)` (`0x4e6ad0`, returns `bool`).
 *   - `GetStyleCategory(int nSlot)` (`0x4e6c60`).
 *   - `GetStyleData(int nStyleID)` (`0x4e8220`) -> `CStyleData::IsRestricted()` (`0x40ee80`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `bResult = 1` (`ebp`) and decodes `nStyleID` into `(nSlot, nCategory)` via same-TU `DecodeStyleID` (`0x552c50`).
 * 2. Fetches `pPlayer = g_pApp->m_pGame->GetActivePlayer()`.
 * 3. Sets `bResult = 0` if `!pPlayer->HasStyle(nSlot, nCategory)`, or `nStyleID` is `1` or `12`, or `pPlayer->GetStyleCategory(nSlot)` is `1` or `2`.
 * 4. Otherwise queries `pData = pPlayer->GetStyleData(nStyleID)` and clears `bResult = 0` if `pData != NULL && pData->IsRestricted()`.
 * 5. Returns `bResult`.
 * 
 * Compiler Codegen Notes:
 * Defining `DecodeStyleID` (`0x552c50`, located 0x80 bytes earlier in the same TU) as `__declspec(noinline)` lets MSVC 7.1 `/O2` prove `&nSlot` and `&nCategory` do not escape, caching `nSlot` in `ebx` across subsequent calls; initializing `bResult = 1` before `DecodeStyleID` places `mov ebp, 1` right before the call and reuses `ebp` for both `cmp eax, ebp` and `mov eax, ebp`.
 */

struct CStyleData {
    int IsRestricted();
};

struct CCreature {
    bool HasStyle(int nSlot, int nCategory);
    int GetStyleCategory(int nSlot);
    CStyleData* GetStyleData(int nStyleID);
};

struct CGameManager {
    CCreature* GetActivePlayer();
};

struct CClientApp {
    unsigned char m_pad00[0xa0];
    CGameManager* m_pGame;
};

extern CClientApp* g_pApp;

class CGuiStyleList {
public:
    __declspec(noinline) void DecodeStyleID(int nStyleID, int* pnSlot, int* pnCategory) {
        if (pnSlot && pnCategory) {
            *pnSlot = nStyleID;
            *pnCategory = 0;
        }
    }

    int IsStyleSelectable(int nStyleID);
};

int CGuiStyleList::IsStyleSelectable(int nStyleID) {
    int bResult = 1;
    int nSlot;
    int nCategory;
    DecodeStyleID(nStyleID, &nSlot, &nCategory);

    CCreature* pPlayer = g_pApp->m_pGame->GetActivePlayer();
    if (pPlayer->HasStyle(nSlot, nCategory) != true ||
        nStyleID == 1 || nStyleID == 12 ||
        pPlayer->GetStyleCategory(nSlot) == 1 || pPlayer->GetStyleCategory(nSlot) == 2) {
        bResult = 0;
    } else {
        CStyleData* pData = pPlayer->GetStyleData(nStyleID);
        if (pData && pData->IsRestricted()) {
            bResult = 0;
        }
    }
    return bResult;
}
