// Function: je_crt_0049ffa0
// Address:  0x0049ffa0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:57:53.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049ffa0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandAddUnlockedEntry`). Pops an integer entry ID from the VM stack; if non-negative, fetches the player party and inserts the ID into the party's unique integer array at offset `+0xA1C` if it is not already present.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, unused): `CNWVirtualMachineCommands` instance.
 * - `nCommandId`, `nParameters`: unused stack arguments (`ret 0x8`).
 * - `g_pAppManager` (`0x76C924`):
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (`StackPopInteger` at `0x6948F0`).
 *   - `+0xA0`: `CGameObjectArray* m_pObjectArray` (`GetPlayerParty` at `0x424700`).
 * - `CPlayerParty`: embedded `CIntSetArray m_aUnlockedEntries` at `+0xA1C` (`m_nNum` at `+0x00`, `m_nArraySize` at `+0x04`, `int* m_pElement` at `+0x08`, `Add` at `0x4064A0`).
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nEntryId` via `pVM->StackPopInteger(&nEntryId)`. Returns `-100` (`0xFFFFFF9C`) on stack underflow.
 * 2. If `nEntryId >= 0`:
 *    - Retrieves `pParty = g_pAppManager->m_pObjectArray->GetPlayerParty()`.
 *    - Linearly scans `pParty->m_aUnlockedEntries` counting matches against `nEntryId`.
 *    - If the match count is `0`, copies `nEntryId` to a local `int nVal` and calls `m_aUnlockedEntries.Add(nVal)`.
 * 3. Returns `0` (success).
 * 
 * Compiler Codegen Details:
 * - Caching `pVM` and `pArray` into locals aligns the `eax`/`edx` scratch register phase on `g_pAppManager` loads, while sinking `int nVal = nValue;` inside `if (nCount == 0)` emits `lea edx, [esp+0xC]; push edx; mov [esp+0x10], edi; call Add` cleanly without hoisting the store before the scan loop.
 */

class CIntSetArray {
public:
    int m_nNum;
    int m_nArraySize;
    int* m_pElement;

    void Add(const int& nValue);
    __forceinline void AddUnique(int nValue) {
        int nCount = 0;
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElement[i] == nValue) {
                nCount++;
            }
        }
        if (nCount == 0) {
            int nVal = nValue;
            Add(nVal);
        }
    }
};

class CPlayerParty {
public:
    unsigned char m_pad00[0xA1C];
    CIntSetArray m_aUnlockedEntries;
};

class CGameObjectArray {
public:
    CPlayerParty* GetPlayerParty();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandAddUnlockedEntry(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandAddUnlockedEntry(int nCommandId, int nParameters) {
    int nEntryId;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nEntryId)) {
        return -100;
    }
    if (nEntryId >= 0) {
        CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
        CPlayerParty* pParty = pArray->GetPlayerParty();
        pParty->m_aUnlockedEntries.AddUnique(nEntryId);
    }
    return 0;
}
