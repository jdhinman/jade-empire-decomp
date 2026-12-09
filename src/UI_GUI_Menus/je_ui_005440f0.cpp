// Function: je_ui_005440f0
// Address:  0x005440f0 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:35:58.373Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005440f0
/*
 * Notes:
 * CGuiVideoOptionsScreen::OnApplyButton applies the selected video preset parameters into the pending client settings block, validates the block, commits it into the global client application settings, and finalizes the apply action.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiVideoOptionsScreen`, embedding a `0x32a0`-byte (`0xca8` dwords) `SClientSettingsBlob m_PendingSettings` at `+0x2d80` (with four preset detail fields at `+0x2ec..+0x2f8` within the blob, i.e., `this+0x306c..+0x3078`).
 * - Global `g_nSelectedVideoPreset` (`0x75d03c`) indexes into the global `0x154`-byte-stride `SVideoPresetEntry g_aVideoPresets[]` table (`0x703784`).
 * - Global `g_pClientApp` stores the active `SClientSettingsBlob m_Settings` at `+0x604`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `void* pControl`, `int nEventType`.
 * 
 * Algorithm & Side Effects:
 * - If `g_nSelectedVideoPreset != -1`, copies four preset ints (`m_nResolutionMode`, `m_nTextureDetail`, `m_nShadowDetail`, `m_nAntiAliasing`) from `g_aVideoPresets[g_nSelectedVideoPreset]` into `m_PendingSettings` at `+0x2ec..+0x2f8`.
 * - Calls `m_PendingSettings.ValidateSettings()`, copies the full `0x32a0`-byte `m_PendingSettings` into `g_pClientApp->m_Settings`, and calls `FinalizeApply(pControl, nEventType)`.
 * 
 * Compiler Codegen:
 * - `0x154`-byte array indexing lowers to `((idx << 4) + idx) * 5 * 4` (`shl 4 / add / lea [eax+eax*4] / [reg*4+addr]`), and struct assignment lowers to `mov ecx, 0xca8; rep movsd` (`51/51`).
 */

#include "je_common.h"

struct SVideoPresetEntry {
    int m_nResolutionMode;
    int m_nTextureDetail;
    int m_nShadowDetail;
    int m_nAntiAliasing;
    unsigned char m_pad[0x144];
};

extern int g_nSelectedVideoPreset;
extern SVideoPresetEntry g_aVideoPresets[];

struct SClientSettingsBlob {
    unsigned char m_aData[0x32a0];
    void ValidateSettings();
};

class CClientApp {
public:
    unsigned char m_pad[0x604];
    SClientSettingsBlob m_Settings;
};

extern CClientApp* g_pClientApp;

class CGuiVideoOptionsScreen {
public:
    void FinalizeApply(void* pControl, int nEventType);
    void OnApplyButton(void* pControl, int nEventType);

    unsigned char m_padA[0x2d80];
    SClientSettingsBlob m_PendingSettings;
};

void CGuiVideoOptionsScreen::OnApplyButton(void* pControl, int nEventType) {
    if (g_nSelectedVideoPreset != -1) {
        int* pDst = (int*)(&m_PendingSettings.m_aData[0x2ec]);
        pDst[0] = g_aVideoPresets[g_nSelectedVideoPreset].m_nResolutionMode;
        pDst[1] = g_aVideoPresets[g_nSelectedVideoPreset].m_nTextureDetail;
        pDst[2] = g_aVideoPresets[g_nSelectedVideoPreset].m_nShadowDetail;
        pDst[3] = g_aVideoPresets[g_nSelectedVideoPreset].m_nAntiAliasing;
    }

    m_PendingSettings.ValidateSettings();
    g_pClientApp->m_Settings = m_PendingSettings;
    FinalizeApply(pControl, nEventType);
}
