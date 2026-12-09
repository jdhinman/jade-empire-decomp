// Function: je_ui_00440060
// Address:  0x00440060 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:39:45.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00440060
/*
 * Notes:
 * Registers one or more mapped key-binding action entries into an input context's action list (UI_GUI_Menus.cpp / input subsystem), walking chained key mappings from CKeyMapper until sentinel -1.
 * 
 * Parameters and Struct Layout (CInputContext::RegisterKeyAction, __thiscall, ret 0x18):
 * - this (+0x14): CInputActionList m_aBindings (Add at 0x00435ec0).
 * - nKeyCode (int), nModifier (int), nSubMode (uint8_t), nActionId (int), bIsSecondary (int), nPriority (int).
 * - SInputActionEntry (0x40 bytes, default ctor 0x00435aa0): +0x00 m_nMappedKey, +0x04 m_nPriority, +0x08 m_nModifier, +0x0c m_nSubMode, +0x10 float m_fHoldDelay, +0x20 m_nActionId, +0x30 m_bEnabled, +0x38 m_bActive.
 * - Global g_pApp (0x0076c924): +0xa0 CGameSession* (+0x1ec uint32_t m_nModeCounter), +0xac CInputManager* (+0xc CKeyMapper*, MapNextKey at 0x0044b8c0, +0x54 CKeyLayoutInfo* with +0x4 int m_nSecondaryOffset).
 * 
 * Algorithm and Side Effects:
 * - Returns immediately if nActionId == 0xe.
 * - Queries MapNextKey(nKeyCode, nModifier); if the result is not -1, constructs a 0x40-byte SInputActionEntry on the stack.
 * - If nKeyCode == 0x41 and m_nModeCounter <= 0, sets entry.m_fHoldDelay = 1.5f (0x3fc00000).
 * - Populates entry fields (m_nSubMode, m_nModifier, m_bEnabled = 1, m_nActionId, m_bActive = 1, m_nPriority) and loops while nMapped != -1: optionally adds m_nSecondaryOffset when bIsSecondary != 0, sets entry.m_nMappedKey = nMapped, appends entry to m_aBindings, and advances via MapNextKey(nMapped, nModifier).
 * 
 * Compiler Codegen Notes:
 * - Avoiding char-array padding inside SInputActionEntry prevents MSVC 7.1 (/GS) from emitting a stack security cookie, and accessing g_pApp through inline GetInputManager()/GetGameSession() helpers aligns the eax/ecx/edx scratch phase across the entire function.
 */

struct SInputActionEntry {
    int m_nMappedKey;          // +0x00
    int m_nPriority;           // +0x04
    int m_nModifier;           // +0x08
    uint8_t m_nSubMode;        // +0x0c
    uint8_t m_nPad0D;
    uint8_t m_nPad0E;
    uint8_t m_nPad0F;
    float m_fHoldDelay;        // +0x10
    int m_nPad14;
    int m_nPad18;
    int m_nPad1C;
    int m_nActionId;           // +0x20
    int m_nPad24;
    int m_nPad28;
    int m_nPad2C;
    int m_bEnabled;            // +0x30
    int m_nReserved34;         // +0x34
    int m_bActive;             // +0x38
    int m_nReserved3C;         // +0x3c

    SInputActionEntry();
};

struct CInputActionList {
    void Add(const SInputActionEntry& rEntry);
};

struct CKeyLayoutInfo {
    int m_nReserved00;
    int m_nSecondaryOffset; // +0x4
};

struct CKeyMapper {
    unsigned char m_pad00[0x54];
    CKeyLayoutInfo* m_pLayout; // +0x54

    int MapNextKey(int nKey, int nModifier);
};

struct CInputManager {
    unsigned char m_pad00[0xc];
    CKeyMapper* m_pKeyMapper; // +0xc
};

struct CGameSession {
    unsigned char m_pad00[0x1ec];
    uint32_t m_nModeCounter; // +0x1ec
};

struct CGameApplication {
    unsigned char m_pad00[0xa0];
    CGameSession* m_pGameSession;   // +0xa0
    unsigned char m_padA4[0x8];
    CInputManager* m_pInputManager; // +0xac

    CGameSession* GetGameSession() { return m_pGameSession; }
    CInputManager* GetInputManager() { return m_pInputManager; }
};

extern CGameApplication* g_pApp;

struct CInputContext {
    unsigned char m_pad00[0x14];
    CInputActionList m_aBindings; // +0x14

    void RegisterKeyAction(int nKeyCode, int nModifier, uint8_t nSubMode, int nActionId, int bIsSecondary, int nPriority);
};

void CInputContext::RegisterKeyAction(
    int nKeyCode,
    int nModifier,
    uint8_t nSubMode,
    int nActionId,
    int bIsSecondary,
    int nPriority)
{
    if (nActionId == 0xe) {
        return;
    }

    int nMapped = g_pApp->GetInputManager()->m_pKeyMapper->MapNextKey(nKeyCode, nModifier);
    if (nMapped != -1) {
        SInputActionEntry entry;
        if (nKeyCode == 0x41 && g_pApp->GetGameSession()->m_nModeCounter <= 0) {
            entry.m_fHoldDelay = 1.5f;
        }
        entry.m_nSubMode = nSubMode;
        entry.m_nModifier = nModifier;
        entry.m_bEnabled = 1;
        entry.m_nActionId = nActionId;
        entry.m_bActive = 1;
        entry.m_nPriority = nPriority;
        do {
            if (bIsSecondary != 0) {
                nMapped += g_pApp->GetInputManager()->m_pKeyMapper->m_pLayout->m_nSecondaryOffset;
            }
            entry.m_nMappedKey = nMapped;
            m_aBindings.Add(entry);
            nMapped = g_pApp->GetInputManager()->m_pKeyMapper->MapNextKey(nMapped, nModifier);
        } while (nMapped != -1);
    }
}
