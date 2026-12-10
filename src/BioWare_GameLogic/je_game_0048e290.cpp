// Function: je_game_0048e290
// Address:  0x0048e290 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:01:45.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e290
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetCombatStyle (0x0048E290, 287 bytes, BioWare_GameLogic.cpp) is an NWScript virtual machine command handler that updates a combat style slot on the main player character and resets the associated style model animation to the pause state.
 * 
 * Parameters & Key Offsets:
 * - this (CNWVirtualMachineCommands*, ecx, unused): command dispatch host.
 * - nCommandId (int32_t, [esp+4], unused): NWScript command index.
 * - nParameters (int32_t, [esp+8]): number of script arguments pushed on the VM stack (1 or 2).
 * - g_pAppManager (0x0076C924): +0x9C CVirtualMachine* (StackPopInteger at 0x006948F0); +0xA0 CServerExoApp* (GetMainPlayer at 0x00424700 returns CNWSCreature*).
 * - CNWSCreature: +0xAB0 m_aStyleSlots array (0x8C-byte entries, +0x00 m_nStyleId), +0x1144 m_nActiveStyleSlot (uint8_t), GetCombatStyle(nSlot) at 0x004E8220.
 * - CNWSCombatStyle vtable: +0x94 IsValid(), +0xCC GetModel() -> +0x0C GetAnimController(0xFF) -> +0x18 PlayAnimation("pause", 1.0f, 1, 0, -1.0f, 0), +0x104 SetActiveStyle(nStyleId, -1).
 * 
 * Algorithm & Side Effects:
 * 1. Pops required integer nStyleId from the NWScript VM stack; returns -100 (0xFFFFFF9C) on stack underflow.
 * 2. If nParameters > 1, pops optional integer nSlot (returning -100 on error); otherwise defaults to the main player's m_nActiveStyleSlot byte.
 * 3. Fetches the CNWSCombatStyle for nSlot; if non-null and IsValid() returns non-zero, writes nStyleId into m_aStyleSlots[nSlot].m_nStyleId via inline SetSlotStyleId.
 * 4. Re-checks IsValid() and, if valid, calls SetActiveStyle(nStyleId, -1) and triggers the "pause" animation on channel 0xFF with speed 1.0f and blend -1.0f. Returns 0.
 * 
 * Codegen Details:
 * - Using an inline CNWSCreature::SetSlotStyleId(nSlot, nStyleId) helper causes MSVC 7.1 to evaluate and shrink-wrap nStyleId (ebx) and nSlot (edi) across the GetMainPlayer() call, and binding CServerExoApp* pServer before GetCombatStyle aligns the edx/eax scratch coloring at L27-L30.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CAnimController {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int32_t bLoop, int32_t nFlags, float fBlend, int32_t nPriority);
};

class CStyleModel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAnimController* GetAnimController(uint32_t nChannel);
};

class CNWSCombatStyle {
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
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual int32_t IsValid();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CStyleModel* GetModel();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void SetActiveStyle(int32_t nStyleId, int32_t nParam);
};

struct SCombatStyleSlot {
    int32_t m_nStyleId;
    unsigned char m_pad04[0x88];
};

class CNWSCreature {
public:
    unsigned char m_pad00[0xAB0];
    SCombatStyleSlot m_aStyleSlots[12];
    unsigned char m_pad1140[0x04];
    uint8_t m_nActiveStyleSlot;

    CNWSCombatStyle* GetCombatStyle(int32_t nSlot);
    void SetSlotStyleId(int32_t nSlot, int32_t nStyleId) {
        m_aStyleSlots[nSlot].m_nStyleId = nStyleId;
    }
};

class CServerExoApp {
public:
    CNWSCreature* GetMainPlayer();
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetCombatStyle(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetCombatStyle(int32_t nCommandId, int32_t nParameters) {
    int32_t nStyleId;
    int32_t nSlot;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nStyleId)) {
        return -100;
    }

    if (nParameters > 1) {
        if (!pVM->StackPopInteger(&nSlot)) {
            return -100;
        }
    } else {
        nSlot = g_pAppManager->m_pServerExoApp->GetMainPlayer()->m_nActiveStyleSlot;
    }

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CNWSCombatStyle* pStyle = pServer->GetMainPlayer()->GetCombatStyle(nSlot);
    if (pStyle && pStyle->IsValid()) {
        g_pAppManager->m_pServerExoApp->GetMainPlayer()->SetSlotStyleId(nSlot, nStyleId);
        if (pStyle->IsValid()) {
            pStyle->SetActiveStyle(nStyleId, -1);
            pStyle->GetModel()->GetAnimController(0xFF)->PlayAnimation("pause", 1.0f, 1, 0, -1.0f, 0);
        }
    }

    return 0;
}
