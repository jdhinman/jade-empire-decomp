// Function: je_game_0047e5c0
// Address:  0x0047e5c0 (690 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:45:48.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047e5c0
/*
 * Notes:
 * Implements CNWVirtualMachineCommands::ExecuteCommandBeginConversation (0x0047e5c0, 690 bytes), the Aurora scripting virtual machine command handler for BeginConversation() in vmachinecommands.cpp.
 * 
 * Parameters & Key Struct Layout:
 * - this (CNWVirtualMachineCommands*): m_bValidObjectRunScript (+0x04), m_oidObjectSelf (+0x08).
 * - nCommandId, nParameters: standard VM command dispatch signature (ret 0x8).
 * - g_pAppManager: m_pVirtualMachine (+0x9c), m_pClient (+0xa0).
 * - CExoString (12 bytes): char* m_sString (+0x00), m_nBufferLength (+0x04), m_nFlags (+0x08).
 * - CResRef (16 bytes): char m_resRef[16], triggering a /GS stack cookie (_$ArrayPad) alongside a 1-state C++ SEH frame for local CExoString sResRef.
 * - CGuiManager::m_pHud (+0x358) and CGameObject::AsCreature() (vtable +0x28).
 * 
 * Algorithm & Side Effects:
 * 1. Pops oidTarget (uint32_t, default 0xffffffff) and sResRef (CExoString) from CVirtualMachine; returns VM error -100 (0xffffff9c) on stack underflow.
 * 2. Logs an assertion via g_pExoBase->m_pDebug (vmachinecommands.cpp:4703) if sResRef is non-empty, warning that passing a nonblank resref to BeginConversation() is deprecated.
 * 3. When m_bValidObjectRunScript == 1, resolves pSelf from m_oidObjectSelf via CClientExoApp::GetObjectById. If pSelf is valid and not a dead creature, falls back to pSelf->GetDefaultDialogTarget() when oidTarget == 0xffffffff and resolves pTarget.
 * 4. If pTarget is valid and alive, halts movement on both participants, exits any active cutscene (re-enabling HUD visibility via m_pHud->SetVisible(1, 0)), copies sResRef into resRef (falling back to pSelf->GetConversation() if invalid), and initiates dialog via StartDialog (invoked on pSelf when pTarget is a creature, otherwise on pTarget).
 * 5. If dialog startup fails (or either participant was dead/missing), resets dialog state on pSelf (and pTarget if non-null) via ClearDialogState(-1).
 * 6. Pushes integer result bResult onto the VM stack, returning -99 (0xffffff9d) on push failure or 0 on success.
 * 
 * Compiler Codegen Notes:
 * - 12-byte CExoString layout matches the exact 0x50 local frame and slot packing (oidTarget at esp+0x10, pVM at esp+0x14, sResRef at esp+0x18, resRef at esp+0x4c).
 * - Inline CAppManager::GetClient() reproduces the exact edx/eax and ecx/edx scratch-register allocation phase on the two GetObjectById calls, and caching CGuiHud* pHud emits mov eax, [eax+0x358] before mov ecx, eax.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    ~CExoString();
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef operator=(const CExoString& sOther);
    CResRef operator=(const CResRef& resOther);
    int32_t IsValid();
};

struct CGameObjectId {
    uint32_t m_nId;
    inline CGameObjectId(uint32_t id) : m_nId(id) {}
};

struct CExoDebug {
    void LogAssertion(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

struct CCreature {
    int32_t IsDead();
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CCreature* AsCreature(); // +0x28

    void StopMovement();
    uint32_t GetDefaultDialogTarget();
    CResRef GetConversation();
    int32_t GetDialogFlag();
    int32_t StartDialog(uint32_t oidTarget, CResRef* pResRef, int32_t nParam3, int32_t nFlag);
    void ClearDialogState(int32_t nState);
};

struct CGuiHud {
    void SetVisible(int32_t bVisible, int32_t nParam2);
};

struct CGuiManager {
    unsigned char m_pad00[0x358];
    CGuiHud* m_pHud; // +0x358
};

struct CClientExoApp {
    CGameObject* GetObjectById(const CGameObjectId& oid);
    CGuiManager* GetGuiManager();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOid);
    int32_t StackPopString(CExoString* pStr);
    int32_t StackPushInteger(int32_t nVal);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CClientExoApp* m_pClient;           // +0xa0

    inline CClientExoApp* GetClient() { return m_pClient; }
    int32_t IsInCutscene();
    void EndCutscene();
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    unsigned char m_pad00[0x04];
    int32_t m_bValidObjectRunScript; // +0x04
    uint32_t m_oidObjectSelf;        // +0x08

    int32_t ExecuteCommandBeginConversation(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandBeginConversation(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidTarget = 0xffffffff;
    int32_t bResult = 0;
    CExoString sResRef;
    CResRef resRef;
    CGameObject* pTarget = 0;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopString(&sResRef)) {
        return -100;
    }

    if (sResRef.m_sString != 0 && sResRef.m_sString[0] != '\0') {
        g_pExoBase->m_pDebug->LogAssertion(
            0x125f,
            ".\\vmachinecommands.cpp",
            "You can no longer pass a nonblank resref in the script command BeginConversation()"
        );
    }

    if (m_bValidObjectRunScript == 1) {
        CGameObject* pSelf = g_pAppManager->GetClient()->GetObjectById(m_oidObjectSelf);
        if (pSelf != 0) {
            if (pSelf->AsCreature() == 0 || !pSelf->AsCreature()->IsDead()) {
                if (oidTarget == 0xffffffff) {
                    oidTarget = pSelf->GetDefaultDialogTarget();
                }
                pTarget = g_pAppManager->GetClient()->GetObjectById(oidTarget);
                if (pTarget != 0 && (pTarget->AsCreature() == 0 || !pTarget->AsCreature()->IsDead())) {
                    pSelf->StopMovement();
                    pTarget->StopMovement();
                    if (g_pAppManager->IsInCutscene()) {
                        g_pAppManager->EndCutscene();
                        CGuiHud* pHud = g_pAppManager->m_pClient->GetGuiManager()->m_pHud;
                        pHud->SetVisible(1, 0);
                    }
                    resRef = sResRef;
                    if (!resRef.IsValid()) {
                        resRef = pSelf->GetConversation();
                    }
                    if (pTarget->AsCreature() != 0) {
                        if (pSelf->StartDialog(oidTarget, &resRef, 0, pSelf->GetDialogFlag())) {
                            bResult = 1;
                        }
                    } else if (pSelf->AsCreature() != 0) {
                        if (pTarget->StartDialog(m_oidObjectSelf, &resRef, 0, pSelf->GetDialogFlag())) {
                            bResult = 1;
                        }
                    } else {
                        if (pTarget->StartDialog(m_oidObjectSelf, &resRef, 0, pSelf->GetDialogFlag())) {
                            bResult = 1;
                        }
                    }
                }
            }

            if (!bResult) {
                pSelf->ClearDialogState(-1);
                if (pTarget != 0) {
                    pTarget->ClearDialogState(-1);
                }
            }
        }
    }

    if (!pVM->StackPushInteger(bResult)) {
        return -99;
    }
    return 0;
}
