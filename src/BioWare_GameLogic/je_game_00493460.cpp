// Function: je_game_00493460
// Address:  0x00493460 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:06:42.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493460
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetHudToggleFlag is an Aurora NWScript command handler (taking nCommandId and nNumParams) that pops an integer boolean flag from the virtual machine stack and updates bit 1 of the bitfield at offset +0x2fc on GUI screen ID 0x27 (39). It calls g_pAppManager->GetVirtualMachine()->StackPopInteger(&nFlag), returning -100 (0xffffff9c) on stack underflow. Otherwise, it checks g_pAppManager->GetGuiManager()->GetScreenById(0x27) (+0xb4); if non-null, it queries GetScreenById(0x27) again and writes nFlag into the 1-bit m_bToggleFlag field at bit position 1 (compiled by MSVC 7.1 as lea ecx, [edx+edx]; xor ecx, [eax+0x2fc]; and ecx, 2; xor [eax+0x2fc], ecx), then returns 0. If screen 0x27 is not currently loaded, the function skips the update and returns 0.
 */

struct CHudScreen {
    unsigned int m_pad00[191];
    unsigned int m_bBit0 : 1;
    unsigned int m_bToggleFlag : 1;
};

struct CGuiManager {
    CHudScreen* GetScreenById(int nScreenId);
};

struct CVirtualMachine {
    int StackPopInteger(int* pOutValue);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    unsigned int m_padA0[5];
    CGuiManager* m_pGuiManager;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteSetHudToggleFlag(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetHudToggleFlag(int nCommandId, int nNumParams) {
    int nFlag;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nFlag)) {
        return -100;
    }
    if (g_pAppManager->GetGuiManager()->GetScreenById(0x27) != 0) {
        CHudScreen* pScreen = g_pAppManager->m_pGuiManager->GetScreenById(0x27);
        pScreen->m_bToggleFlag = nFlag;
    }
    return 0;
}
