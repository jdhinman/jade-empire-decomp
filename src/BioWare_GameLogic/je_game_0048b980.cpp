// Function: je_game_0048b980
// Address:  0x0048b980 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:10:58.060Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048b980
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandGetBloomPower(int nCommandId, int nParameters) is an NWScript virtual machine command handler in the BioWare Aurora/Odyssey engine game logic subsystem. It exposes the renderer's current post-process bloom power/exponent float to scripts.
 * 
 * The method uses the __thiscall convention (two unused 32-bit stack parameters, ret 0x8) and accesses the global CAppManager instance pointer to retrieve both CVirtualMachine* (at +0x9c) and CServerExoApp* (at +0xa0). It calls CServerExoApp::GetActiveClient() to obtain the active client object, dereferences its CRenderScene* pointer at +0x1c8, and invokes virtual slot 1 (vtable +0x4, SyncBloomState) to ensure bloom parameters are synchronized. It then calls the __cdecl renderer helper GetBloomParams(&fRed, &fGreen, &fBlue, &fPower) to read the four global bloom floats into a 16-byte local stack frame. Finally, it discards the RGB components and pushes fPower onto the NWScript VM stack via CVirtualMachine::StackPushFloat(float).
 * 
 * If StackPushFloat succeeds (returns non-zero), the handler returns 0 (VM_ERROR_NONE); otherwise it returns -99 (VM_ERROR_STACK_OVERFLOW). Under MSVC 7.1 /O2 /Oy, the compiler caches the CVirtualMachine pointer in ESI, allocates the four float locals in reverse order (fPower at lowest offset [esp+0x4]), and converts the boolean return check into the branchless sequence neg eax / sbb eax, eax / and eax, 0x63 / add eax, 0xffffff9d.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushFloat(float fValue);
};

class CRenderScene {
public:
    virtual void Reset();
    virtual void SyncBloomState();
};

class CClientExoAppInternal {
public:
    uint8_t m_pad00[0x1c8];
    CRenderScene* m_pRenderScene;
};

class CServerExoApp {
public:
    CClientExoAppInternal* GetActiveClient();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;
extern "C" void GetBloomParams(float* pRed, float* pGreen, float* pBlue, float* pPower);

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandGetBloomPower(int nCommandId, int nParameters);
};

int CSWVirtualMachineCommands::ExecuteCommandGetBloomPower(int nCommandId, int nParameters)
{
    float fPower;
    float fBlue;
    float fGreen;
    float fRed;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CClientExoAppInternal* pClient = g_pAppManager->m_pServerExoApp->GetActiveClient();
    pClient->m_pRenderScene->SyncBloomState();

    GetBloomParams(&fRed, &fGreen, &fBlue, &fPower);
    if (!pVM->StackPushFloat(fPower)) {
        return -99;
    }
    return 0;
}
