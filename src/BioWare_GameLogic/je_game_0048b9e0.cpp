// Function: je_game_0048b9e0
// Address:  0x0048b9e0 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:05:41.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048b9e0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandSetAreaLightAlpha implements an NWScript command that reads the current area's ambient/scene light RGBA color to preserve its RGB components, pops a new alpha float from the VM stack, and applies the updated RGBA color to the active area render context.
 * 
 * Subsystem & Parameters:
 * - Part of the NWScript VM command implementer subsystem (CVirtualMachineCmdImplementer, __thiscall, cleans 8 bytes via ret 0x8).
 * - Takes int nCommandId and int nParameters; returns 0 on success or -100 (0xFFFFFF9C) on StackPopFloat failure.
 * 
 * Key Struct Layout & Offsets:
 * - Global g_pAppManager (+0x9C -> CVirtualMachine*, +0xA0 -> CClientExoApp*).
 * - CClientExoApp::GetCurrentArea() returns CGameArea*, which stores CAurRenderContext* m_pRenderContext at +0x1C8.
 * - CAurRenderContext vtable slot +0x04 binds/activates the scene context before calling the __cdecl color getter (0x5D4C20) and setter (0x5D4C10).
 * 
 * Algorithm & Side Effects:
 * - Initializes a local CVector to (0, 0, 0) and calls BindScene() + GetAmbientLightColor(&vColor.x, &vColor.y, &vColor.z, &fAlpha) to capture the existing RGB channels.
 * - Pops the replacement alpha value via StackPopFloat(&fAlpha); if popping fails, returns -100 without modifying the scene.
 * - Otherwise re-binds the current area render context and calls SetAmbientLightColor(vColor.x, vColor.y, vColor.z, fAlpha), returning 0.
 * 
 * Compiler Codegen Notes:
 * - Identical twin of ExecuteCommandSetAreaLightColor (0x48B8C0), differing only in calling StackPopFloat(&fAlpha) instead of StackPopVector(&vColor). Using the inline CGameArea::GetRenderContext() getter matches all 51 instructions identically under MSVC 7.1 (/O2).
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CAurRenderContext {
public:
    virtual void Pad00();
    virtual void BindScene();
};

class CGameArea {
public:
    unsigned char m_pad00[0x1C8];
    CAurRenderContext* m_pRenderContext;

    CAurRenderContext* GetRenderContext() { return m_pRenderContext; }
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pValue);
};

class CClientExoApp {
public:
    CGameArea* GetCurrentArea();
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

extern "C" void GetAmbientLightColor(float* pR, float* pG, float* pB, float* pA);
extern "C" void SetAmbientLightColor(float fR, float fG, float fB, float fA);

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandSetAreaLightAlpha(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetAreaLightAlpha(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fAlpha;
    CVector vColor;

    g_pAppManager->m_pClientExoApp->GetCurrentArea()->GetRenderContext()->BindScene();
    GetAmbientLightColor(&vColor.x, &vColor.y, &vColor.z, &fAlpha);

    if (!pVM->StackPopFloat(&fAlpha))
    {
        return -100;
    }

    g_pAppManager->m_pClientExoApp->GetCurrentArea()->GetRenderContext()->BindScene();
    SetAmbientLightColor(vColor.x, vColor.y, vColor.z, fAlpha);
    return 0;
}
