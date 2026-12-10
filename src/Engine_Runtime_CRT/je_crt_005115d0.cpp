// Function: je_crt_005115d0
// Address:  0x005115d0 (423 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:07:34.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005115d0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora Engine in-game tutorial queue manager (`CTutorialManager::EnqueueTutorial` in `Engine_Runtime_CRT.cpp`). Validates global combat/pause restrictions, verifies the tutorial ID range, enforces uniqueness for non-repeatable tutorials, and appends a 16-byte `CTutorialQueueEntry` to the manager's `CExoArrayList`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CTutorialManager*` in `ecx` (preserved in `ebx`); `(int nTutorialId, int nPriority, int bForce)` on stack (`ret 0xc`).
 * - `+0x00` (`m_nTutorialCount`, `int`): total number of registered tutorial definitions.
 * - `+0x0c` (`m_aQueue`, `CExoArrayList<CTutorialQueueEntry>`): `+0x0c` = `m_nNum`, `+0x10` = `m_nArraySize`, `+0x14` = `m_pElements` (16-byte entries: `+0x0` `m_nTutorialId`, `+0x4` `m_nElapsed`, `+0x8` `m_bActive`, `+0xc` `m_nPriority`).
 * - `+0x18` (`m_bEnabled`, `int`), `+0x1c` (`m_bAllowDuringCombat`, `int`).
 * - `g_pAppManager` (`0x76c924`) -> `+0xa0` (`m_pClientExoApp`, `m_nPausedCount` at `+0x1ec`, `GetPlayerCharacter()` at `0x424700` with `m_bInCombat` at `+0x588`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bAllowDuringCombat == 0`, checks `pApp != 0 && pApp->m_nPausedCount == 0 && pApp->GetPlayerCharacter() != 0`; if the player's `m_bInCombat == 0` and `bForce == 0`, returns `0`.
 * 2. Returns `0` if `m_bEnabled == 0` or `nTutorialId` is outside `[0, m_nTutorialCount)`.
 * 3. Queries `GetTutorialRecord(nTutorialId)` (`0x510f70`); if `m_bUnique` (`+0x20`) is non-zero, scans `m_aQueue[0..nOldCount-1]` and returns `0` if `nTutorialId` is already queued.
 * 4. Resizes `m_aQueue` via `SetSize(nOldCount + 1)` (`0x511410`), populates the four 32-bit fields of `m_aQueue[nOldCount]` (`nTutorialId`, `0`, `1`, `nPriority`), and returns `1`.
 * 
 * Modding & Codegen Notes:
 * Modders wanting to suppress or force tutorial popups can hook `m_bEnabled` (`+0x18`) or `bForce`. Each of the five `m_aQueue[...]` accesses inlines the full `../commoninclude\exobase.h:1835` bounds assertion check (`0x6531f0`), and MSVC 7.1 maintains a parallel byte-offset induction variable (`add ebp, 0x10`) in the duplicate-scan loop.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CPlayerCharacter {
public:
    unsigned char m_pad00[0x588];
    int m_bInCombat;
};

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0x1EC];
    unsigned int m_nPausedCount;

    CPlayerCharacter* GetPlayerCharacter();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

struct CTutorialRecord {
    unsigned char m_pad00[0x20];
    int m_bUnique;
};

struct CTutorialQueueEntry {
    int m_nTutorialId;
    int m_nElapsed;
    int m_bActive;
    int m_nPriority;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void SetSize(int nNewSize);
};

class CTutorialManager {
public:
    int m_nTutorialCount;
    unsigned char m_pad04[8];
    CExoArrayList<CTutorialQueueEntry> m_aQueue;
    int m_bEnabled;
    int m_bAllowDuringCombat;

    CTutorialRecord* GetTutorialRecord(int nTutorialId);
    int EnqueueTutorial(int nTutorialId, int nPriority, int bForce);
};

int CTutorialManager::EnqueueTutorial(int nTutorialId, int nPriority, int bForce) {
    if (m_bAllowDuringCombat == 0) {
        CClientExoAppInternal* pApp = g_pAppManager->m_pClientExoApp;
        if (pApp != 0 && pApp->m_nPausedCount <= 0 && pApp->GetPlayerCharacter() != 0) {
            if (g_pAppManager->m_pClientExoApp->GetPlayerCharacter()->m_bInCombat == 0 && bForce == 0) {
                return 0;
            }
        }
    }
    if (m_bEnabled == 0) {
        return 0;
    }
    if (nTutorialId < 0 || nTutorialId >= m_nTutorialCount) {
        return 0;
    }
    int nOldCount = m_aQueue.m_nNum;
    if (GetTutorialRecord(nTutorialId)->m_bUnique != 0) {
        for (int i = 0; i < nOldCount; ++i) {
            if (m_aQueue[i].m_nTutorialId == nTutorialId) {
                return 0;
            }
        }
    }
    m_aQueue.SetSize(nOldCount + 1);
    m_aQueue[nOldCount].m_nTutorialId = nTutorialId;
    m_aQueue[nOldCount].m_nElapsed = 0;
    m_aQueue[nOldCount].m_bActive = 1;
    m_aQueue[nOldCount].m_nPriority = nPriority;
    return 1;
}
