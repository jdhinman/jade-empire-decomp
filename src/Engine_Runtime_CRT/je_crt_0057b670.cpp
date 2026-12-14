// Function: je_crt_0057b670
// Address:  0x0057b670 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:56:34.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b670
/*
 * Notes:
 * Subsystem & Role:
 * Aurora GUI party-selection handler (`CGuiPartyPanel::OnSelectPartyEntry`). When triggered by source `(void*)1` or `&g_ConfirmTriggerTag`, retrieves the player party, bounds-checks the currently selected 16-bit index against the entry array (firing the Aurora `exobase.h` assertion handler on out-of-range access), and dispatches the selected entry to the GUI panel manager if both party and entry are non-null.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `edi`): `CGuiPartyPanel` instance.
 *   - `+0x16DE`: `short m_nSelectedIndex` (sign-extended to `esi`).
 *   - `+0x390C`: `int m_nEntryCount` (array length for bounds check).
 *   - `+0x3914`: `void** m_ppEntries` (array element buffer).
 * - `nEventId` (`[esp+0x4]`, unused), `pSource` (`[esp+0x8]`): event source discriminator (`ret 0x8`).
 * - `g_pAppManager` (`0x76C924`): `m_pObjectArray` at `+0xA0` (`GetPlayerParty` at `0x424700`), `m_pPanelManager` at `+0xB4` (`SelectEntry` at `0x533C80`).
 * - `g_pExoBase` (`0x76C588`): `m_pAssertHandler` at `+0x08` (`ReportAssertionFailure` at `0x6531F0`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless `pSource == (void*)1 || pSource == &g_ConfirmTriggerTag` (`0x75B528`).
 * 2. Loads `nIdx = m_nSelectedIndex` and queries `pParty = g_pAppManager->m_pObjectArray->GetPlayerParty()`.
 * 3. Checks `nIdx < 0 || nIdx >= m_nEntryCount`; on failure reports assertion line `0x72B` in `"../commoninclude\\exobase.h"`.
 * 4. Loads `pEntry = m_ppEntries[nIdx]`; if both `pParty` and `pEntry` are non-null, calls `g_pAppManager->m_pPanelManager->SelectEntry(pEntry)`.
 * 
 * Compiler Codegen Details:
 * - MSVC pushes `ebx` and `esi` only inside the taken branch, sign-extends `m_nSelectedIndex` with `movsx esi, WORD PTR [edi+0x16DE]`, and interleaves `test ebx, ebx` with loading `m_ppEntries[nIdx]` before both null-pointer branches.
 */

class CAssertHandler {
public:
    void ReportAssertionFailure(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBaseSystem {
    unsigned char m_pad00[0x08];
    CAssertHandler* m_pAssertHandler;
};

class CPlayerParty;

class CGameObjectArray {
public:
    CPlayerParty* GetPlayerParty();
};

class CGuiPanelManager {
public:
    void SelectEntry(void* pEntry);
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CGameObjectArray* m_pObjectArray;
    unsigned char m_padA4[0x10];
    CGuiPanelManager* m_pPanelManager;
};

extern CExoBaseSystem* g_pExoBase;
extern CAppManager* g_pAppManager;
extern int g_ConfirmTriggerTag;

class CGuiPartyPanel {
public:
    unsigned char m_pad00[0x16DE];
    short m_nSelectedIndex;
    unsigned char m_pad16E0[0x222C];
    int m_nEntryCount;
    unsigned char m_pad3910[0x04];
    void** m_ppEntries;

    void OnSelectPartyEntry(int nEventId, void* pSource);
};

void CGuiPartyPanel::OnSelectPartyEntry(int nEventId, void* pSource) {
    if (pSource == (void*)1 || pSource == &g_ConfirmTriggerTag) {
        int nIdx = m_nSelectedIndex;
        CPlayerParty* pParty = g_pAppManager->m_pObjectArray->GetPlayerParty();
        if (nIdx < 0 || nIdx >= m_nEntryCount) {
            g_pExoBase->m_pAssertHandler->ReportAssertionFailure(0x72B, "../commoninclude\\exobase.h", 0);
        }
        void* pEntry = m_ppEntries[nIdx];
        if (pParty != 0 && pEntry != 0) {
            g_pAppManager->m_pPanelManager->SelectEntry(pEntry);
        }
    }
}
