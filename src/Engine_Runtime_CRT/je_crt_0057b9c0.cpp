// Function: je_crt_0057b9c0
// Address:  0x0057b9c0 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:00:20.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b9c0
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiStyleMenu::PopulateAvailableStyles` (0x0057b9c0, 243 bytes) is a `__thiscall` UI population method (called from 0x0057cc40) in `Engine_Runtime_CRT.cpp` / style-selection menu subsystem. It iterates over the active player's martial-arts style slots, filters for valid styles whose associated 2DA table (`0x2b`) has a non-zero integer flag in column 2, and appends matching slot pointers into `m_aFilteredSlots`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, spilled to `[esp+0x10]` / `[esp+0x18]`): `CGuiStyleMenu*`:
 *   - `+0x390c` (`m_aFilteredSlots`): Array/list of `CStyleSlot*` appended via `Add(CStyleSlot* const&)` (`0x004064a0`).
 * - `g_pRules` (0x0076c928): `+0x00` `m_p2DAManager` (`Get2DA(0x2b)` at `0x0065e030`; `C2DA::GetINTEntry` at `0x00658500`).
 * - `g_pClientExoApp` (0x0076c924): `+0xa0` `m_pClientState` (`GetCurrentPlayer` at `0x00424700`), `+0xac` `m_pStyleManager` -> `+0x0c` `m_pTable` -> `+0x4c` `CStyleRecordArray` (`+0x00` `m_pElements`, `+0x04` `m_nCount`, stride `0xbc` = 188 bytes; `+0x74` `m_n2DARow`).
 * - `CPlayerObject`: `+0x464` embedded `CStyleSlotArray` (`+0x464` `m_nNumElements`, `+0x468` `m_nArraySize`, `+0x46c` `m_pElements`).
 * - `g_pExoBase` (0x0076c588): `+0x08` `m_pDebug` (`Assert(0x72b, "../commoninclude\\exobase.h", 0)` at `0x006531f0`).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves 2DA `0x2b` and the current player object (`pPlayer`). Returns early if `pPlayer == 0`.
 * 2. Loops `i` from `0` to `pPlayer->m_aStyleSlots.m_nNumElements - 1`, indexing via bounds-checked `operator[]` (which invokes `Assert` on line `0x72b` of `../commoninclude\exobase.h` if out of range).
 * 3. Reads `pSlot->m_nStyleId` and checks `(~((uint32_t)m_nStyleId >> 31)) & 1` (sign bit clear).
 * 4. Bounds-checks `(uint32_t)nStyleId < m_nCount`, computes `&m_pElements[nStyleId]` (stride 188 = `(n*3*16 - n)*4`), reads `pRecord->Get2DARow()` (`+0x74`), and calls `pStyle2DA->GetINTEntry(nRow, 2, &nSelectable)`.
 * 5. If `GetINTEntry` succeeds and `nSelectable != 0`, adds `pSlot` to `m_aFilteredSlots`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Negative style IDs (sign bit set) and out-of-range style indices are skipped cleanly.
 * - Expressing the sign-bit test as `(~((uint32_t)m_nStyleId >> 31)) & 1` produces the exact `shr ecx, 0x1f; not ecx; test cl, 1; je` sequence, and calling inline `pRecord->Get2DARow()` aligns the MSVC 7.1 `/O2` scratch register phase (`eax` for `m_n2DARow`, `edx` for `&pSlot`) to 100% (`78/78` instructions, `stack_delta = 0`).
 */

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t    m_pad00[0x8];
    CExoDebug* m_pDebug;
};

class C2DA {
public:
    int32_t GetINTEntry(int32_t nRow, int32_t nColumn, int32_t* pOutValue);
};

class C2DAManager {
public:
    C2DA* Get2DA(int32_t nIndex);
};

class CRules {
public:
    C2DAManager* m_p2DAManager;
};

struct CStyleSlot {
    int32_t m_nStyleId;

    int32_t IsValidStyle() const {
        return (~((uint32_t)m_nStyleId >> 31)) & 1;
    }
};

struct CStyleRecord {
    uint8_t m_pad00[0x74];
    int32_t m_n2DARow;
    uint8_t m_pad78[0x44];

    int32_t Get2DARow() const {
        return m_n2DARow;
    }
};

struct CStyleRecordArray {
    CStyleRecord* m_pElements;
    uint32_t      m_nCount;

    CStyleRecord* GetElement(uint32_t nIndex) {
        if (nIndex >= m_nCount) {
            return 0;
        }
        return &m_pElements[nIndex];
    }
};

class CStyleTable {
public:
    uint8_t           m_pad00[0x4c];
    CStyleRecordArray m_aRecords;
};

class CStyleManager {
public:
    uint8_t      m_pad00[0xc];
    CStyleTable* m_pTable;
};

extern CExoBase* g_pExoBase;

struct CStyleSlotArray {
    int32_t      m_nNumElements;
    int32_t      m_nArraySize;
    CStyleSlot** m_pElements;

    CStyleSlot* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CPlayerObject {
public:
    uint8_t         m_pad00[0x464];
    CStyleSlotArray m_aStyleSlots;
};

class CClientState {
public:
    CPlayerObject* GetCurrentPlayer();
};

class CClientExoApp {
public:
    uint8_t        m_pad00[0xa0];
    CClientState*  m_pClientState;
    uint8_t        m_padA4[0x8];
    CStyleManager* m_pStyleManager;
};

class CStyleSlotList {
public:
    void Add(CStyleSlot* const& pSlot);
};

extern CRules* g_pRules;
extern CClientExoApp* g_pClientExoApp;

class CGuiStyleMenu {
public:
    uint8_t        m_pad00[0x390c];
    CStyleSlotList m_aFilteredSlots;

    void PopulateAvailableStyles();
};

void CGuiStyleMenu::PopulateAvailableStyles() {
    C2DA* pStyle2DA = g_pRules->m_p2DAManager->Get2DA(0x2b);
    CPlayerObject* pPlayer = g_pClientExoApp->m_pClientState->GetCurrentPlayer();
    if (pPlayer == 0) {
        return;
    }

    int32_t nCount = pPlayer->m_aStyleSlots.m_nNumElements;
    for (int32_t i = 0; i < nCount; ++i) {
        CStyleSlot* pSlot = pPlayer->m_aStyleSlots[i];
        int32_t nStyleId = pSlot->m_nStyleId;
        if (pSlot->IsValidStyle()) {
            CStyleRecord* pRecord = g_pClientExoApp->m_pStyleManager->m_pTable->m_aRecords.GetElement((uint32_t)nStyleId);
            if (pRecord != 0) {
                int32_t nSelectable;
                if (pStyle2DA->GetINTEntry(pRecord->Get2DARow(), 2, &nSelectable) && nSelectable != 0) {
                    m_aFilteredSlots.Add(pSlot);
                }
            }
        }
    }
}
