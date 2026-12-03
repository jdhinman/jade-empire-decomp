// Function: je_game_0044ee20
// Address:  0x0044ee20 (283 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:45:07.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044ee20
/*
 * Notes:
 * ### Overview
 * `sub_0044ee20` (`CController::SyncPanels`) coordinates two UI panels identified by IDs `0x16` and `0x17` through the global UI panel manager (`g_pApp->m_pB4`, queried via `sub_0055d9f0`).
 * 
 * ### Behavior
 * 1. **Assertion / Error Logging:** Queries `GetPanel(0x16)` and `GetPanel(0x17)`. If both return null, logs error code `0x507` through `g_pApp->m_p08` (`sub_006531f0`) with source file/message string pointers.
 * 2. **Panel `0x16` Update:** Calls `sub_00560540(a2, a3, a4)` on panel `0x16` (the first parameter `nUnused` is ignored), clears bit 1 (`~0x2`) in `panel16->m_nFlags` at offset `0x10C`, and invokes `sub_0055e260(0)` to refresh panel `0x16`.
 * 3. **Panel `0x16` -> `0x17` Data Transfer:** Calls `sub_0055bf80` on panel `0x16`, which returns a 12-byte dynamic array (`CExoArrayList`-layout: `{ m_pData, m_nNum, m_nAlloc }`) by value into a stack temporary under EH `trylevel 0`. Passes that temporary by `const` reference alongside `this->m_n44` into panel `0x17`'s `sub_00560950`, then destroys the temporary via `sub_005a1a50`.
 * 
 * ### Modding Notes
 * - Panel `0x16` must be non-null after the assertion check because subsequent calls dereference `GetPanel(0x16)` and `GetPanel(0x17)` unconditionally; custom UI mods hiding or replacing either panel ID must keep both registered or hook `sub_0044f290`.
 */

#include "je_common.h"

struct CArray0C {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    ~CArray0C();
};

struct CPanel {
    uint8_t m_pad00[0x10c];
    uint32_t m_nFlags;

    int32_t SetData(int32_t a2, int32_t a3, int32_t a4);
    int32_t Update(int32_t nVal);
    CArray0C GetList();
    void ApplyList(const CArray0C& list, int32_t nVal);
};

struct CLogger {
    void Log(int32_t nCode, const char* sFile, const char* sMsg);
};

struct CPanelManager {
    CPanel* GetPanel(int32_t nId);
};

struct CAppManager {
    uint8_t m_pad00[0x08];
    CLogger* m_p08;
    uint8_t m_pad0C[0xa8];
    CPanelManager* m_pB4;
};

extern CAppManager* g_pApp;

class CController {
public:
    uint8_t m_pad00[0x44];
    int32_t m_n44;

    void ApplyToPanel17(const CArray0C& list) {
        CPanel* p17 = g_pApp->m_pB4->GetPanel(0x17);
        p17->ApplyList(list, m_n44);
    }

    void SyncPanels(int32_t nUnused, int32_t a2, int32_t a3, int32_t a4);
};

void CController::SyncPanels(int32_t nUnused, int32_t a2, int32_t a3, int32_t a4) {
    if (!g_pApp->m_pB4->GetPanel(0x16) && !g_pApp->m_pB4->GetPanel(0x17)) {
        g_pApp->m_p08->Log(0x507, "file.cpp", "msg");
    }
    CPanelManager* pMgr = g_pApp->m_pB4;
    pMgr->GetPanel(0x16)->SetData(a2, a3, a4);
    CPanel* pPanel = g_pApp->m_pB4->GetPanel(0x16);
    pPanel->m_nFlags &= ~2;
    pPanel->Update(0);
    CPanelManager* pMgr2 = g_pApp->m_pB4;
    ApplyToPanel17(pMgr2->GetPanel(0x16)->GetList());
}
