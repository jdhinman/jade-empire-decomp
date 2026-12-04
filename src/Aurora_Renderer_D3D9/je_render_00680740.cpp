// Function: je_render_00680740
// Address:  0x00680740 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:34:50.687Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00680740
/*
 * Notes:
 * Purpose: Virtual destructor for a managed resource handle wrapper (CResourceHandle, 76 B) in Aurora_Renderer_D3D9.cpp that cancels any pending/loaded data on the underlying CResource and releases its reference through the global resource manager.
 * Inputs & ABI: __thiscall destructor taking this in ecx (no stack arguments, plain ret). Restores the CResourceHandle vtable pointer at [this+0x00] on entry while loading m_pRes ([this+0x08]) into ecx.
 * Behavior: If m_pRes (+0x08) is non-null, checks m_pData (+0x04); if non-null, invokes m_pRes->CancelPendingData() (sub_00657890, __thiscall receiving m_pRes in ecx) and clears m_pData to nullptr. It then calls g_pResManager->ReleaseResource(m_pRes) (sub_00657dd0); if that returns 0 (last reference released / not owned by cache), it invokes the virtual scalar deleting destructor on m_pRes (delete m_pRes, vtable slot +0x00 with flag 1). Finally clears m_pRes to nullptr.
 * Modding Relevance: Essential for asset-streaming hooks and custom resource lifetime management in Jade Empire, clarifying why m_pData must be nulled before or alongside resource teardown and how ownership transfer between CResourceHandle and g_pResManager prevents double-free crashes.
 */

#include "je_common.h"

struct CResource {
    virtual ~CResource();
    void CancelPendingData();
};

struct CResourceManager {
    int ReleaseResource(CResource* pRes);
};

extern CResourceManager* g_pResManager;

class CResourceHandle {
public:
    void* m_pData;
    CResource* m_pRes;

    virtual ~CResourceHandle();
};

CResourceHandle::~CResourceHandle() {
    if (m_pRes != 0) {
        if (m_pData != 0) {
            m_pRes->CancelPendingData();
            m_pData = 0;
        }
        if (g_pResManager->ReleaseResource(m_pRes) == 0) {
            delete m_pRes;
        }
        m_pRes = 0;
    }
}
