// Function: je_render_0060c230
// Address:  0x0060c230 (251 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:24:17.028Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060c230
/*
 * Notes:
 * CAuroraModel::AddAddInAnimModel (0x0060c230, Aurora_Renderer_D3D9.cpp) registers or reprioritizes an add-in animation model on a host `CAuroraModel`, maintaining the add-in list in descending priority order.
 * 
 * ABI & Struct Layout:
 * - `__thiscall` (`ret 0x8`): `this` (`CAuroraModel*`, ECX), `const char* sModelName` (`[esp+0x114]`), `int nPriority` (`[esp+0x120]`). Returns `int` (`1` on success, `0` if the animation model cannot be found).
 * - `CAuroraModel` embeds `CAddInAnimArray m_aAddInModels` at `+0x50`:
 *   - `+0x50`: `SAddInAnimEntry* m_pEntries` (8-byte entries: `CAnimModel* m_pModel` at `+0x0`, `int m_nPriority` at `+0x4`).
 *   - `+0x54`: `int m_nNumEntries`.
 *   - `+0x58`: `int m_nAllocatedSize`.
 * 
 * Algorithm & Side Effects:
 * 1. Searches existing add-in models via `FindAddInModel(sModelName)` (`0x607d70`).
 * 2. If found (`nIndex != -1`), saves `pModel = m_pEntries[nIndex].m_pModel` and removes the entry in-place by decrementing `m_nNumEntries` and shifting subsequent 8-byte entries down.
 * 3. Otherwise loads `pModel = FindOrLoadAnimModel(sModelName)` (`0x5bffd0`). If null, formats `"Could not find requested add in animation model "` + `sModelName` into a 256-byte stack buffer via `FormatModelError` (`0x5d5030`) and returns `0`. If found, attaches it via `pModel->AttachToModel(this)` (`0x59d000`).
 * 4. Scans `m_aAddInModels` to find the first index where `m_nPriority < nPriority`, inserts `{ pModel, nPriority }` via `InsertAt` (`0x60b590`), and returns `1`.
 * 
 * Compiler Notes:
 * The 256-byte `sErrorBuf` triggers a `/GS` security cookie (`sub esp, 0x10c`, `__security_check_cookie` at `0x6b2a40`), and using `while (nIndex < m_nNumEntries)` inside `RemoveAt` reproduces `cmp eax, [esi+0x54]` directly without an extra register load.
 */

struct CAuroraModel;

struct CAnimModel {
    void AttachToModel(CAuroraModel* pHost);
};

struct SAddInAnimEntry {
    CAnimModel* m_pModel;
    int m_nPriority;
};

struct CAddInAnimArray {
    SAddInAnimEntry* m_pEntries;
    int m_nNumEntries;
    int m_nAllocatedSize;

    void RemoveAt(int nIndex) {
        --m_nNumEntries;
        while (nIndex < m_nNumEntries) {
            m_pEntries[nIndex] = m_pEntries[nIndex + 1];
            ++nIndex;
        }
    }

    void InsertAt(const SAddInAnimEntry& entry, int nIndex);
};

extern "C" CAnimModel* __cdecl FindOrLoadAnimModel(const char* sModelName);
extern "C" void __cdecl FormatModelError(char* sDest, int nDestSize, const char* sPrefix, const char* sName);

struct CAuroraModel {
    unsigned char m_pad00[0x50];
    CAddInAnimArray m_aAddInModels;

    int FindAddInModel(const char* sModelName);
    int AddAddInAnimModel(const char* sModelName, int nPriority);
};

int CAuroraModel::AddAddInAnimModel(const char* sModelName, int nPriority) {
    int nIndex = FindAddInModel(sModelName);
    CAnimModel* pModel;
    if (nIndex != -1) {
        pModel = m_aAddInModels.m_pEntries[nIndex].m_pModel;
        m_aAddInModels.RemoveAt(nIndex);
    } else {
        pModel = FindOrLoadAnimModel(sModelName);
        if (!pModel) {
            char sErrorBuf[256];
            FormatModelError(sErrorBuf, 256, "Could not find requested add in animation model ", sModelName);
            return 0;
        }
        pModel->AttachToModel(this);
    }

    SAddInAnimEntry entry;
    entry.m_pModel = pModel;
    entry.m_nPriority = nPriority;

    int nInsertIdx = 0;
    int nCount = m_aAddInModels.m_nNumEntries;
    while (nInsertIdx < nCount && m_aAddInModels.m_pEntries[nInsertIdx].m_nPriority >= nPriority) {
        ++nInsertIdx;
    }

    m_aAddInModels.InsertAt(entry, nInsertIdx);
    return 1;
}
