// Function: je_game_004f1b90
// Address:  0x004f1b90 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:02:24.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f1b90
/*
 * Notes:
 * CPlayerCreature::RestoreDefRoomCameraBehavior restores the player camera to the default camera behavior configured for the room containing the player's current world position, deferring fallback camera reset when in combat.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CPlayerCreature*` (defined in `.\cplayercreature.cpp`) with layout:
 *   - `+0x0044`: `Vector3 m_vPosition`
 *   - `+0x0990`: `int m_bInCombat`
 *   - `+0x0994`: `int m_bPendingCameraRestore`
 *   - `+0x117C`: `CCameraController* m_pCameraController` (`ApplyBehavior(int, CCameraBehavior*)`)
 *   - `+0x1180`: `int m_bDefaultRoomCameraActive`
 * - `g_pGameApp`: global application singleton holding `CObjectManager* m_pObjectManager` (`+0xA0`, accessed via inline `GetObjectManager()`), resolving `CAreaObject*` and `CRoomObject*` (`m_pDefaultCameraBehavior` at `+0x19C`).
 * - `g_pExoBase`: global engine base singleton exposing `CExoDebug* m_pDebug` (`+0x08`).
 * 
 * Algorithm and Side Effects:
 * 1. Marks `m_bDefaultRoomCameraActive = 1`.
 * 2. Queries `pRoom = g_pGameApp->GetObjectManager()->GetCurrentArea()->GetRoomAtPosition(&m_vPosition, 0, 0)`. If null, logs a debug warning at `.\cplayercreature.cpp` line `0x1DB8` (`"RestoreDefRoomCameraBehavior: No room found when"`) and returns `0`.
 * 3. Reads `pBehavior = pRoom->m_pDefaultCameraBehavior`. If non-null and `pBehavior->m_nFlags != 0`, applies behavior ID `0x1071` with `pBehavior` and returns `0`.
 * 4. Otherwise, if `m_bInCombat != 0`, sets `m_bPendingCameraRestore = 1` and returns `0`.
 * 5. Otherwise, applies fallback behavior ID `0x106E` with `pBehavior` and returns `0`.
 * 
 * Compiler Notes:
 * Accessing `m_pObjectManager` via inline `GetObjectManager()` sets MSVC 7.1 `/O2` scratch register allocation to `eax`/`ecx`/`edx` for both the room query and warning logger, matching all 48 instructions identically.
 */

#include "je_common.h"

struct CExoDebug {
    void Warning(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CCameraBehavior {
    int m_nFlags;
};

struct CRoomObject {
    uint8_t m_pad00[0x19C];
    CCameraBehavior* m_pDefaultCameraBehavior;
};

struct CAreaObject {
    CRoomObject* GetRoomAtPosition(const Vector3* pPos, int nParam1, int nParam2);
};

struct CObjectManager {
    CAreaObject* GetCurrentArea();
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager;

    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApp* g_pGameApp;

struct CCameraController {
    void ApplyBehavior(int nBehaviorID, CCameraBehavior* pBehavior);
};

struct CPlayerCreature {
    uint8_t m_pad00[0x44];
    Vector3 m_vPosition;                    // +0x44
    uint8_t m_pad50[0x940];
    int m_bInCombat;                        // +0x990
    int m_bPendingCameraRestore;            // +0x994
    uint8_t m_pad998[0x7E4];
    CCameraController* m_pCameraController; // +0x117C
    int m_bDefaultRoomCameraActive;         // +0x1180

    int RestoreDefRoomCameraBehavior();
};

int CPlayerCreature::RestoreDefRoomCameraBehavior() {
    m_bDefaultRoomCameraActive = 1;

    CRoomObject* pRoom = g_pGameApp->GetObjectManager()->GetCurrentArea()->GetRoomAtPosition(&m_vPosition, 0, 0);
    if (pRoom == 0) {
        g_pExoBase->m_pDebug->Warning(0x1DB8, ".\\cplayercreature.cpp", "RestoreDefRoomCameraBehavior: No room found when");
        return 0;
    }

    CCameraBehavior* pBehavior = pRoom->m_pDefaultCameraBehavior;
    if (pBehavior != 0 && pBehavior->m_nFlags != 0) {
        m_pCameraController->ApplyBehavior(0x1071, pBehavior);
        return 0;
    }

    if (m_bInCombat != 0) {
        m_bPendingCameraRestore = 1;
        return 0;
    }

    m_pCameraController->ApplyBehavior(0x106E, pBehavior);
    return 0;
}
