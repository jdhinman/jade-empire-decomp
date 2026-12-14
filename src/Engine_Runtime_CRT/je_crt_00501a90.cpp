// Function: je_crt_00501a90
// Address:  0x00501a90 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:12:37.621Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501a90
/*
 * Notes:
 * CObjectHandle::ResolveObject resolves the object identifier stored at offset +0x18 by delegating to CClientExoApp::GetGameObjectByRef via the global application manager.
 * 
 * Subsystem & Parameters:
 * - Part of the Aurora game object / handle resolution subsystem (__thiscall, takes no explicit arguments, returns CGameObject*).
 * 
 * Key Struct Layout & Offsets:
 * - Global g_pAppManager (0x76C924) holds CClientExoApp* m_pClientExoApp at +0xA0.
 * - CObjectHandle::m_nObjectId resides at +0x18 and is passed by pointer (&m_nObjectId) to CClientExoApp::GetGameObjectByRef (0x4611B0).
 * 
 * Algorithm & Side Effects:
 * - Computes &m_nObjectId via add eax, 0x18, loads g_pAppManager->m_pClientExoApp into ecx, pushes &m_nObjectId, calls 0x4611B0, and returns its CGameObject* result in eax.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), saving this into eax before loading g_pAppManager into ecx and adding 0x18 to eax emits the exact 7-instruction sequence (without tail-call optimization because of the stack argument push), matching identically.
 */

class CGameObject;

class CClientExoApp {
public:
    CGameObject* GetGameObjectByRef(unsigned int* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CObjectHandle {
public:
    unsigned char m_pad00[0x18];
    unsigned int m_nObjectId;

    CGameObject* ResolveObject();
};

CGameObject* CObjectHandle::ResolveObject()
{
    CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
    return pClient->GetGameObjectByRef(&m_nObjectId);
}
