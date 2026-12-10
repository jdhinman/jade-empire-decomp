// Function: je_crt_0042cdd0
// Address:  0x0042cdd0 (334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:49:04.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042cdd0
/*
 * Notes:
 * CGameSession::UpdateSessionState (0x0042cdd0, 334 bytes) executes per-tick session maintenance: updating the active area and checking a 64-bit expiry timer, resolving queued area-load names, and firing deferred GUI/world transitions once the global 64-bit world clock reaches the scheduled timestamp.
 * 
 * Parameters:
 * - this (CGameSession*, ecx): Game session object holding m_areaId (+0x11C), m_bPaused (+0x120), m_bPendingLoad (+0x178), m_nPendingAreaIndex (+0x1A4), m_sPendingAreaName (+0x1A8), m_sPendingWaypoint (+0x1B4), m_nTransitionState (+0x1EC), m_bDeferredTransition (+0x22C), m_nTransitionTime (+0x230, uint64_t), m_bTimerActive (+0x344), and m_nTimerExpiry (+0x348, uint64_t).
 * 
 * Algorithm & Side Effects:
 * 1. Resolves m_areaId via ResolveObject [0x004610b0] into local CGameObject* pObj, and casts via pObj->AsArea() (vtable +0x2C). When !m_bPaused && pArea != NULL, invokes pArea->UpdateArea() (vtable +0x0C); if m_bTimerActive != 0 and g_pExoBase->m_pTimer->GetTimestamp() [0x00653190] >= m_nTimerExpiry, calls ClearTimer(0) [0x00426200].
 * 2. When !m_sPendingAreaName.IsEmpty(), resolves m_nPendingAreaIndex = ResolvePendingArea(&m_sPendingAreaName) [0x00429690]. If != -1, sets m_bPendingLoad = 1; otherwise clears m_sPendingAreaName and m_sPendingWaypoint to "" via CExoString::operator= [0x006537b0] and resets m_nPendingAreaIndex = -1.
 * 3. When m_bDeferredTransition == 1 && m_nTransitionTime <= g_nCurrentWorldTime (0x0076c918/0x0076c91c): if m_nTransitionState > 0, sets m_nTransitionState = 1 and calls g_pAppManager->m_pObjectManager->TriggerTransition(1, 0, 1) [0x0042ae90]; shows GUI screen 0x40 via ShowScreen(0x40, 0) [0x005653b0]; sets g_pAppManager->m_bTransitionFlag (+0x40) = 1, m_nTransitionParam (+0x44) = 0, and clears m_bDeferredTransition = 0.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 keeps constant 1 in ebp across the second and third blocks, lowers both 64-bit unsigned comparisons to hi-dword jb/ja + lo-dword jb/ja pairs, and shares a single g_pAppManager pointer load when setting m_bTransitionFlag and m_nTransitionParam.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned __int64 uint64_t;

struct CExoObjectId {
    uint32_t m_nId;
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nLength;

    CExoString& operator=(const char* szStr);

    bool IsEmpty() const {
        return !m_sString || m_sString[0] == '\0';
    }
};

class CExoTimer {
public:
    uint64_t GetTimestamp();
};

struct CExoBase {
    uint8_t m_pad00[0x04];
    CExoTimer* m_pTimer;
};

extern CExoBase* g_pExoBase;
extern uint64_t g_nCurrentWorldTime;

class CAreaObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void UpdateArea();
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual CAreaObject* AsArea();
};

class CObjectManager {
public:
    void TriggerTransition(int32_t a1, int32_t a2, int32_t a3);
};

class CGuiManager {
public:
    void ShowScreen(int32_t nScreenId, int32_t nParam);
};

struct CAppManager {
    uint8_t m_pad00[0x40];
    int32_t m_bTransitionFlag;
    int32_t m_nTransitionParam;
    uint8_t m_pad48[0x58];
    CObjectManager* m_pObjectManager;
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CGameSession {
public:
    uint8_t m_pad000[0x11C];
    CExoObjectId m_areaId;
    int32_t m_bPaused;
    uint8_t m_pad124[0x54];
    int32_t m_bPendingLoad;
    uint8_t m_pad17C[0x28];
    int32_t m_nPendingAreaIndex;
    CExoString m_sPendingAreaName;
    CExoString m_sPendingWaypoint;
    uint8_t m_pad1C0[0x2C];
    uint32_t m_nTransitionState;
    uint8_t m_pad1F0[0x3C];
    int32_t m_bDeferredTransition;
    uint64_t m_nTransitionTime;
    uint8_t m_pad238[0x10C];
    int32_t m_bTimerActive;
    uint64_t m_nTimerExpiry;

    void ResolveObject(CExoObjectId* pId, CGameObject** ppOutObj);
    void ClearTimer(int32_t bForce);
    int32_t ResolvePendingArea(CExoString* pAreaName);

    void UpdateSessionState();
};

void CGameSession::UpdateSessionState() {
    int32_t bPaused = m_bPaused;
    CGameObject* pObj = 0;
    ResolveObject(&m_areaId, &pObj);
    CAreaObject* pArea = !pObj ? 0 : pObj->AsArea();

    if (!bPaused && pArea) {
        pArea->UpdateArea();
        if (m_bTimerActive != 0) {
            if (g_pExoBase->m_pTimer->GetTimestamp() >= m_nTimerExpiry) {
                ClearTimer(0);
            }
        }
    }

    if (!m_sPendingAreaName.IsEmpty()) {
        m_nPendingAreaIndex = ResolvePendingArea(&m_sPendingAreaName);
        if (m_nPendingAreaIndex != -1) {
            m_bPendingLoad = 1;
        } else {
            m_sPendingAreaName = "";
            m_sPendingWaypoint = "";
            m_nPendingAreaIndex = -1;
        }
    }

    if (m_bDeferredTransition == 1 && m_nTransitionTime <= g_nCurrentWorldTime) {
        if (m_nTransitionState > 0) {
            m_nTransitionState = 1;
            g_pAppManager->m_pObjectManager->TriggerTransition(1, 0, 1);
        }
        g_pAppManager->m_pGuiManager->ShowScreen(0x40, 0);
        CAppManager* pApp = g_pAppManager;
        pApp->m_bTransitionFlag = 1;
        pApp->m_nTransitionParam = 0;
        m_bDeferredTransition = 0;
    }
}
