// Function: je_game_00499400
// Address:  0x00499400 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:04:34.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499400
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine NWScript virtual machine command handler in CNWVirtualMachineCommands (BioWare_GameLogic.cpp). Queries either the active camera position (command ID 0x164 / 356) or camera orientation vector (alternate command ID) from the primary player's camera controller and pushes the resulting 3D vector onto the NWScript VM stack.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* instance.
 * - nCommandId ([esp+0x18] after frame/saves): int NWScript VM command ID; 0x164 selects GetPosition(), any other ID selects GetOrientation().
 * - nParameters: Unused standard __thiscall VM command argument (cleaned via ret 0x8).
 * - g_pAppManager->m_pVirtualMachine (+0x9C): CVirtualMachine* target stack.
 * - g_pAppManager->m_pGameWorld (+0xA0): CGameWorld* with uint32_t m_nPlayerCount at +0x1EC.
 * - CGamePlayer::m_pCamera (+0x38): CCameraController* with virtual Vector3 GetPosition() at vtable offset +0x28 (slot 10).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes a default zero Vector3(0.0f, 0.0f, 0.0f).
 * 2. If m_nPlayerCount > 0, fetches the primary player via GetPrimaryPlayer() and retrieves either m_pCamera->GetPosition() (for command 0x164) or player->GetOrientation() (otherwise).
 * 3. Pushes the resulting Vector3 by value onto the VM stack via StackPushVector(vResult) and returns 0 on success or -99 (VM stack overflow error) on failure via branchless neg/sbb/and/add.
 * 
 * Compiler Codegen Notes:
 * The default-argument Vector3 constructor combined with inline GetAppManager/GetVirtualMachine/GetGameWorld accessors and inline CGamePlayer::GetPosition() reproduces the exact single 0x0C stack frame, register-passed SRA copy into mov edi, esp, and exact load ordering across all 48 instructions.
 */

struct Vector3 {
    float x, y, z;
    Vector3(float _x = 0.0f, float _y = 0.0f, float _z = 0.0f) : x(_x), y(_y), z(_z) {}
};

class CCameraController {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual Vector3 GetPosition();
};

class CGamePlayer {
public:
    unsigned char m_pad00[0x38];
    CCameraController* m_pCamera;

    Vector3 GetPosition() { return m_pCamera->GetPosition(); }
    Vector3 GetOrientation();
};

class CVirtualMachine {
public:
    int StackPushVector(Vector3 vValue);
};

class CGameWorld {
public:
    unsigned char m_pad00[0x1ec];
    uint32_t m_nPlayerCount;

    CGamePlayer* GetPrimaryPlayer();
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorld* m_pGameWorld;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern CAppManager* g_pAppManager;

inline CAppManager* GetAppManager() {
    return g_pAppManager;
}

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetCameraVector(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCameraVector(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = GetAppManager()->GetVirtualMachine();
    Vector3 vResult;
    if (GetAppManager()->GetGameWorld()->m_nPlayerCount > 0) {
        if (nCommandId == 0x164) {
            vResult = GetAppManager()->GetGameWorld()->GetPrimaryPlayer()->GetPosition();
        } else {
            vResult = GetAppManager()->GetGameWorld()->GetPrimaryPlayer()->GetOrientation();
        }
    }
    return pVM->StackPushVector(vResult) ? 0 : -99;
}
