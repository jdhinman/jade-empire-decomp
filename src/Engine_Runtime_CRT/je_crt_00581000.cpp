// Function: je_crt_00581000
// Address:  0x00581000 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:17:52.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00581000
/*
 * Notes:
 * Function Role & Subsystem:
 * CRuntimeEventHandler::OnDeactivateRequest (Engine_Runtime_CRT.cpp) handles a runtime deactivation event by deactivating and clearing the active service object owned by the global application manager's subsystem whenever the requested count parameter is positive.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX (unused) and two 32-bit integer parameters (`int nEventId` at `[esp+0x4]`, `int nCount` at `[esp+0x8]`), returning `void` and cleaning 8 bytes of stack arguments (`ret 0x8`).
 * Key global and struct offsets:
 * - `g_pAppManager`: global `CAppManager*` singleton pointer.
 * - `CAppManager + 0xB4` (`CRuntimeSubsystem* m_pSubsystem`): active runtime subsystem pointer.
 * - `CRuntimeSubsystem + 0x74` (`CRuntimeServiceObject* m_pActiveService`): active service interface pointer.
 * - `CRuntimeServiceObject` vtable `+0x44` (slot 17): `virtual void Deactivate(int bPreserveState)`.
 * 
 * Algorithm, Side Effects & Invariants:
 * 1. If `nCount <= 0`, returns immediately without touching global state or saving ESI.
 * 2. Otherwise loads `pSub = g_pAppManager->m_pSubsystem`; if `pSub->m_pActiveService != NULL`, invokes `Deactivate(0)` through vtable offset `+0x44` and sets `pSub->m_pActiveService = NULL`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) shrink-wraps `push esi` / `pop esi` inside the `nCount > 0` branch so the fast-path early return executes only `cmp; jle; ret 0x8`.
 */

class CRuntimeServiceObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void Deactivate(int bPreserveState);
};

struct CRuntimeSubsystem {
    uint8_t m_pad00[0x74];
    CRuntimeServiceObject* m_pActiveService;
};

struct CAppManager {
    uint8_t m_pad00[0xB4];
    CRuntimeSubsystem* m_pSubsystem;
};

extern CAppManager* g_pAppManager;

class CRuntimeEventHandler {
public:
    void OnDeactivateRequest(int nEventId, int nCount);
};

void CRuntimeEventHandler::OnDeactivateRequest(int nEventId, int nCount) {
    if (nCount > 0) {
        CRuntimeSubsystem* pSub = g_pAppManager->m_pSubsystem;
        if (pSub->m_pActiveService != 0) {
            pSub->m_pActiveService->Deactivate(0);
            pSub->m_pActiveService = 0;
        }
    }
}
