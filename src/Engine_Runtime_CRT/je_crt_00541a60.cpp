// Function: je_crt_00541a60
// Address:  0x00541a60 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:24:04.374Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541a60
/*
 * Notes:
 * CGuiStylePanel::SelectSlot (0x00541a60, 317 bytes) selects a martial arts style slot in the combat style UI panel, refreshes the style detail display, and updates icon highlight tinting across all 10 style slots.
 * 
 * Parameters:
 * - this (ecx): CGuiStylePanel* containing CExoArrayList<SStyleSlotWidget> m_aSlotWidgets at +0x4C0 (length at +0x4C0, element array at +0x4C8; each SStyleSlotWidget is 0x1F0 bytes with a CGuiIconWidget at +0x1B8).
 * - nSlot (int32_t): zero-based style slot index (0..9), or negative when deselecting.
 * 
 * Algorithm and side effects:
 * 1. Retrieves the active player creature via g_pAppManager (0x0076c924)->m_pServerExoApp (+0xA0)->GetPlayerCreature() (0x00424700). Returns immediately if no player exists.
 * 2. Checks the global alternate-layout toggle g_bAltStyleSelection (0x0076cbe8). When set, dispatches to SelectAltSlotPrimary (0x00541570) if player->m_bUseAltLayout (+0x588) is non-zero, else SelectAltSlotSecondary (0x005416f0), and returns without saving ebp/esi/edi.
 * 3. In standard layout mode, if nSlot >= 0, re-fetches the player creature and calls DisplayStyleInfo (0x00540f70) with m_aStyleIds[nSlot] (+0x810).
 * 4. Iterates i = 0..9 over m_aSlotWidgets (bounds-checked via exobase.h line 0x72B assert), calling CGuiIconWidget::SetColor (0x005276a0) with golden highlight SColorRGB(0.6f, 0.48f, 0.1f) when i == nSlot and dim neutral SColorRGB(0.1f, 0.1f, 0.1f) otherwise.
 * 
 * Codegen notes: MSVC 7.1 hoists the shared 0.1f load before the slot comparison, strength-reduces the 0x1F0 stride loop counter into esi (limit 0x1360 = 10 * 0x1F0), and defers pushing ebp/esi/edi into the standard-layout branch.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CExoDebugLogger {
public:
    void AssertFailure(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoDebugSystem {
    uint8_t m_pad00[0x08];
    CExoDebugLogger* m_pLogger;
};

extern CExoDebugSystem* g_pDebugSystem;

template <typename T>
struct CExoArrayList {
    int32_t m_nLength;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pDebugSystem->m_pLogger->AssertFailure(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SColorRGB {
    float r;
    float g;
    float b;

    SColorRGB(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
};

class CGuiIconWidget {
public:
    void SetColor(const SColorRGB& color);
};

struct SStyleSlotWidget {
    uint8_t m_pad00[0x1B8];
    CGuiIconWidget m_icon;
    uint8_t m_pad1B9[0x37];
};

struct CPlayerCreature {
    uint8_t m_pad00[0x588];
    int32_t m_bUseAltLayout;
    uint8_t m_pad58C[0x284];
    int32_t m_aStyleIds[10];
};

class CServerExoApp {
public:
    CPlayerCreature* GetPlayerCreature();
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;
extern int32_t g_bAltStyleSelection;

class CGuiStylePanel {
public:
    uint8_t m_pad00[0x4C0];
    CExoArrayList<SStyleSlotWidget> m_aSlotWidgets;

    void DisplayStyleInfo(int32_t nStyleId);
    void SelectAltSlotPrimary(int32_t nSlot);
    void SelectAltSlotSecondary(int32_t nSlot);
    void SelectSlot(int32_t nSlot);
};

void CGuiStylePanel::SelectSlot(int32_t nSlot) {
    CPlayerCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerCreature();
    if (!pPlayer) {
        return;
    }

    if (!g_bAltStyleSelection) {
        if (nSlot >= 0) {
            CPlayerCreature* pCreature = g_pAppManager->m_pServerExoApp->GetPlayerCreature();
            if (pCreature) {
                DisplayStyleInfo(pCreature->m_aStyleIds[nSlot]);
            }
        }

        for (int32_t i = 0; i < 10; ++i) {
            if (i == nSlot) {
                m_aSlotWidgets[i].m_icon.SetColor(SColorRGB(0.6f, 0.48f, 0.1f));
            } else {
                m_aSlotWidgets[i].m_icon.SetColor(SColorRGB(0.1f, 0.1f, 0.1f));
            }
        }
    } else {
        if (pPlayer->m_bUseAltLayout) {
            SelectAltSlotPrimary(nSlot);
        } else {
            SelectAltSlotSecondary(nSlot);
        }
    }
}
