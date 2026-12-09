// Function: je_crt_0040d010
// Address:  0x0040d010 (2450 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T13:47:14.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040d010
/*
 * Notes:
 * CInputManager::SetupDefaultControls (0x0040d010) binds 105 default control-to-action mappings across six input contexts by invoking CInputContext::BindControl(controlId, actionId, modeId) (from exoinput/inputclass.h, line 0xb4).
 * 
 * Object layout (CInputManager):
 * - +0xb8: CKeyMap* m_pKeyMap — provides user-rebindable control IDs via GetControlId(group, slot) (0x00457ab0) for 15 dynamic bindings (group 0 = combat, group 1 = exploration).
 * - +0xd7a4: m_MiniGameInput (CInputContext, 0x160 bytes) — 19 bindings for shooter/minigame controls.
 * - +0xdd74: m_CombatInput (CInputContext, 0x160 bytes) — 38 bindings (including 7 dynamic bindings via m_pKeyMap group 0).
 * - +0xe38c: m_ExploreInput (CInputContext, 0x160 bytes) — 26 bindings (including 8 dynamic bindings via m_pKeyMap group 1).
 * - +0xe65c: m_DialogInput (CInputContext, 0x160 bytes) — 13 bindings for dialogue/radial selection.
 * - +0xe824: m_MenuInput (CInputContext, 0x160 bytes) — 3 bindings for menu navigation.
 * - +0xea34: m_CameraInput (CInputContext, 0x160 bytes) — 6 bindings for camera control.
 * 
 * Per-context layout (CInputContext, 0x160 bytes):
 * - +0x00: int m_aActionMap[44] (0x2c slots) — action enum triggered by each control ID.
 * - +0xb0: int m_aModeMap[44] (0x2c slots) — trigger mode (0 = analog/axis, 2 = repeat, 4 = press, 5 = hold/toggle).
 * 
 * Behavior & modding notes:
 * - BindControl bounds-checks controlId in [0, 43] and invokes CExoDebug::AssertMsg (0x005a3290) with "control_id out of range" on failure; compile-time constant control IDs fold the check away while dynamic GetControlId results retain the runtime guard.
 * - Modders remapping hardcoded keys (such as quick-slots or camera toggles) can patch the literal action/mode pairs here or redirect static BindControl calls through m_pKeyMap->GetControlId.
 */

struct CExoDebug {
    void AssertMsg(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_Pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CKeyMap {
public:
    int GetControlId(int nGroup, int nSlot);
};

struct CInputContext {
    int m_aActionMap[0x2c];
    int m_aModeMap[0x2c];

    void BindControl(int nControlId, int nAction, int nMode) {
        if (nControlId < 0 || nControlId >= 0x2c) {
            g_pExoBase->m_pDebug->AssertMsg(
                0xb4,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\../exoinput/inputclass.h",
                "control_id out of range"
            );
        } else {
            m_aActionMap[nControlId] = nAction;
            m_aModeMap[nControlId] = nMode;
        }
    }
};

class CInputManager {
public:
    unsigned char m_Pad00[0xb8];
    CKeyMap* m_pKeyMap;              // +0xb8
    unsigned char m_PadBc[0xd6e8];
    CInputContext m_MiniGameInput;   // +0xd7a4
    unsigned char m_PadD904[0x470];
    CInputContext m_CombatInput;     // +0xdd74
    unsigned char m_PadDed4[0x4b8];
    CInputContext m_ExploreInput;    // +0xe38c
    unsigned char m_PadE4ec[0x170];
    CInputContext m_DialogInput;     // +0xe65c
    unsigned char m_PadE7bc[0x68];
    CInputContext m_MenuInput;       // +0xe824
    unsigned char m_PadE984[0xb0];
    CInputContext m_CameraInput;     // +0xea34

    void SetupDefaultControls();
};

void CInputManager::SetupDefaultControls() {
    m_MenuInput.BindControl(6, 0, 4);
    m_MenuInput.BindControl(0, 1, 4);
    m_MenuInput.BindControl(1, 1, 4);
    m_DialogInput.BindControl(17, 11, 0);
    m_DialogInput.BindControl(0, 11, 0);
    m_DialogInput.BindControl(1, 11, 0);
    m_DialogInput.BindControl(16, 2, 0);
    m_DialogInput.BindControl(2, 2, 0);
    m_DialogInput.BindControl(3, 2, 0);
    m_DialogInput.BindControl(4, 0, 5);
    m_DialogInput.BindControl(6, 7, 5);
    m_DialogInput.BindControl(7, 8, 5);
    m_DialogInput.BindControl(11, 4, 4);
    m_DialogInput.BindControl(10, 9, 4);
    m_DialogInput.BindControl(12, 3, 5);
    m_DialogInput.BindControl(13, 6, 5);
    m_CombatInput.BindControl(17, 10, 0);
    m_ExploreInput.BindControl(0, 24, 2);
    m_ExploreInput.BindControl(1, 20, 2);
    m_CombatInput.BindControl(16, 17, 0);
    m_CombatInput.BindControl(2, 21, 5);
    m_CombatInput.BindControl(3, 22, 5);
    m_CombatInput.BindControl(0, 23, 5);
    m_CombatInput.BindControl(1, 20, 5);
    m_ExploreInput.BindControl(2, 21, 2);
    m_ExploreInput.BindControl(3, 23, 2);
    m_CombatInput.BindControl(19, 3, 0);
    m_CombatInput.BindControl(18, 2, 0);
    m_CombatInput.BindControl(m_pKeyMap->GetControlId(0, 0), 0, 4);
    m_CombatInput.BindControl(m_pKeyMap->GetControlId(0, 2), 13, 5);
    m_CombatInput.BindControl(m_pKeyMap->GetControlId(0, 9), 19, 4);
    m_CombatInput.BindControl(m_pKeyMap->GetControlId(0, 7), 18, 5);
    m_CombatInput.BindControl(10, 16, 5);
    m_CombatInput.BindControl(m_pKeyMap->GetControlId(0, 1), 7, 5);
    m_CombatInput.BindControl(14, 6, 4);
    m_CombatInput.BindControl(20, 34, 4);
    m_CombatInput.BindControl(23, 35, 4);
    m_CombatInput.BindControl(39, 36, 4);
    m_CombatInput.BindControl(40, 37, 4);
    m_CombatInput.BindControl(41, 38, 4);
    m_CombatInput.BindControl(42, 39, 4);
    m_CombatInput.BindControl(43, 40, 4);
    m_CombatInput.BindControl(29, 24, 5);
    m_CombatInput.BindControl(30, 25, 5);
    m_CombatInput.BindControl(31, 26, 5);
    m_CombatInput.BindControl(32, 27, 5);
    m_CombatInput.BindControl(33, 28, 5);
    m_CombatInput.BindControl(34, 29, 5);
    m_CombatInput.BindControl(35, 30, 5);
    m_CombatInput.BindControl(36, 31, 5);
    m_CombatInput.BindControl(37, 32, 5);
    m_CombatInput.BindControl(38, 33, 5);
    m_CombatInput.BindControl(m_pKeyMap->GetControlId(0, 5), 15, 4);
    m_CombatInput.BindControl(m_pKeyMap->GetControlId(0, 6), 14, 4);
    m_CombatInput.BindControl(11, 11, 4);
    m_ExploreInput.BindControl(17, 15, 0);
    m_ExploreInput.BindControl(16, 19, 0);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 0), 17, 5);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 2), 0, 5);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 1), 14, 5);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 5), 11, 4);
    m_ExploreInput.BindControl(10, 18, 5);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 3), 13, 5);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 4), 3, 5);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 6), 25, 5);
    m_ExploreInput.BindControl(m_pKeyMap->GetControlId(1, 7), 26, 5);
    m_ExploreInput.BindControl(19, 1, 0);
    m_ExploreInput.BindControl(18, 2, 0);
    m_ExploreInput.BindControl(11, 16, 4);
    m_ExploreInput.BindControl(42, 41, 4);
    m_ExploreInput.BindControl(29, 28, 5);
    m_ExploreInput.BindControl(30, 29, 5);
    m_ExploreInput.BindControl(31, 30, 5);
    m_ExploreInput.BindControl(32, 31, 5);
    m_ExploreInput.BindControl(33, 32, 5);
    m_ExploreInput.BindControl(34, 33, 5);
    m_ExploreInput.BindControl(35, 34, 5);
    m_ExploreInput.BindControl(36, 35, 5);
    m_ExploreInput.BindControl(37, 36, 5);
    m_ExploreInput.BindControl(38, 37, 5);
    m_MiniGameInput.BindControl(13, 27, 2);
    m_MiniGameInput.BindControl(12, 15, 2);
    m_MiniGameInput.BindControl(15, 28, 2);
    m_MiniGameInput.BindControl(14, 16, 2);
    m_MiniGameInput.BindControl(0, 5, 4);
    m_MiniGameInput.BindControl(1, 6, 4);
    m_MiniGameInput.BindControl(2, 11, 4);
    m_MiniGameInput.BindControl(3, 12, 4);
    m_MiniGameInput.BindControl(6, 9, 4);
    m_MiniGameInput.BindControl(7, 7, 4);
    m_MiniGameInput.BindControl(8, 20, 5);
    m_MiniGameInput.BindControl(9, 24, 5);
    m_MiniGameInput.BindControl(5, 10, 4);
    m_MiniGameInput.BindControl(4, 8, 4);
    m_MiniGameInput.BindControl(20, 0, 5);
    m_MiniGameInput.BindControl(21, 1, 5);
    m_MiniGameInput.BindControl(22, 2, 5);
    m_MiniGameInput.BindControl(23, 3, 4);
    m_MiniGameInput.BindControl(24, 4, 4);
    m_CameraInput.BindControl(12, 2, 2);
    m_CameraInput.BindControl(11, 1, 2);
    m_CameraInput.BindControl(14, 5, 2);
    m_CameraInput.BindControl(13, 4, 2);
    m_CameraInput.BindControl(0, 0, 4);
    m_CameraInput.BindControl(6, 3, 4);
}
