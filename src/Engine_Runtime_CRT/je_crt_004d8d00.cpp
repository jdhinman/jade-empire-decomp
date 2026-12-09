// Function: je_crt_004d8d00
// Address:  0x004d8d00 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:43:28.416Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8d00
/*
 * Notes:
 * CGameObject::ShutdownObject tears down a game object by unregistering it from the AI master, detaching and cleaning up its visual proxy, freeing its auxiliary heap buffer, and releasing or deleting its attached resource handle.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): polymorphic `CGameObject*` with:
 *   - vtable `+0x80` (slot 32): `GetVisualProxy()` returning `CVisualProxy*`
 *   - `+0x08`: `uint32_t m_nObjectID`
 *   - `+0x1C`: `CExoResource* m_pResource` (virtual destructor at slot 0, `CancelRequest()` at slot 6 / `+0x18`)
 *   - `+0x34`: `char* m_pDataBuffer`
 * - `g_pClientApp`: global singleton holding `CServerAIMaster* m_pAIMaster` at `+0xA8`.
 * - `g_pExoResMan`: global resource manager singleton exposing `ReleaseResource(CExoResource*)`.
 * 
 * Algorithm and Side Effects:
 * 1. If both `g_pClientApp` and `g_pClientApp->m_pAIMaster` are non-null, calls `m_pAIMaster->RemoveObject(&m_nObjectID)`.
 * 2. If `GetVisualProxy() != 0`, invokes `UnlinkFromScene()` and then `GetVisualProxy()->DetachResources()`.
 * 3. If `m_pDataBuffer != 0`, frees it via `delete[] m_pDataBuffer` and clears `m_pDataBuffer = 0`.
 * 4. If `m_pResource != 0`, invokes `m_pResource->CancelRequest()`, calls `g_pExoResMan->ReleaseResource(m_pResource)`, falls back to `delete m_pResource` (virtual scalar deleting destructor with flag `1`) if `ReleaseResource` returns 0, and sets `m_pResource = 0`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` loads `g_pClientApp` before saving `esi` in the prologue, emits the standard null-checked virtual deleting destructor sequence (`push 1; call [edx]`) for `delete m_pResource`, and invokes `GetVisualProxy()` twice without caching across `UnlinkFromScene()`.
 */

#include "je_common.h"

struct CServerAIMaster {
    void RemoveObject(uint32_t* pObjectID);
};

struct CClientApp {
    uint8_t m_pad00[0xA8];
    CServerAIMaster* m_pAIMaster;
};

extern CClientApp* g_pClientApp;

struct CExoResource {
    virtual ~CExoResource(); // +0x00
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void CancelRequest(); // +0x18
};

struct CExoResMan {
    int ReleaseResource(CExoResource* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CVisualProxy {
    void DetachResources();
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual CVisualProxy* GetVisualProxy(); // +0x80 (slot 32)

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectID;         // +0x08
    uint8_t m_pad0C[0x10];
    CExoResource* m_pResource;    // +0x1C
    uint8_t m_pad20[0x14];
    char* m_pDataBuffer;          // +0x34

    void UnlinkFromScene();
    void ShutdownObject();
};

void CGameObject::ShutdownObject() {
    if (g_pClientApp != 0 && g_pClientApp->m_pAIMaster != 0) {
        g_pClientApp->m_pAIMaster->RemoveObject(&m_nObjectID);
    }

    if (GetVisualProxy() != 0) {
        UnlinkFromScene();
        GetVisualProxy()->DetachResources();
    }

    if (m_pDataBuffer != 0) {
        delete[] m_pDataBuffer;
        m_pDataBuffer = 0;
    }

    if (m_pResource != 0) {
        m_pResource->CancelRequest();
        if (!g_pExoResMan->ReleaseResource(m_pResource)) {
            delete m_pResource;
        }
        m_pResource = 0;
    }
}
