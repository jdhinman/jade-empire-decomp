// Function: je_game_0048e8f0
// Address:  0x0048e8f0 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:39:30.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e8f0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandCheckVisualLocation (0x0048E8F0) implements an NWScript virtual machine command handler that tests a script location structure against a creature's visual controller part (falling back to the player creature when the target creature or its visual slot is absent).
 * 
 * Parameters (thiscall):
 * - this (ECX): CNWVirtualMachineCommands* command dispatcher instance.
 * - nCommandId ([esp+4]): int32_t VM command ID.
 * - nParameters ([esp+8]): int32_t script parameter count.
 * 
 * Key Structure Offsets:
 * - CAppManager + 0x9C: CVirtualMachine* m_pVirtualMachine.
 * - CAppManager + 0xA0: CServerExoApp* m_pServerExoApp.
 * - CServerExoApp + 0x124: void* m_pAreaContext passed as the second parameter to CheckVisualLocation.
 * - CServerCreature vtable + 0xCC: CVisualController* GetVisualController().
 * - CVisualController vtable + 0x0C: CVisualPart* GetPartBySlot(int32_t nSlot), queried with slot 0xFF.
 * - CVisualPart vtable + 0x178: bool CheckVisualLocation(void* pLocStruct, void* pAreaContext).
 * 
 * Algorithm & Side Effects:
 * 1. Pops engine structure type 2 (location) via CVirtualMachine::StackPopEngineStructure(2, &pLocStruct) and object ID via StackPopObject(&oidTarget); returns -100 (0xFFFFFF9C) if either pop fails.
 * 2. Looks up the target creature via CServerExoApp::GetCreatureById(CObjectId(oidTarget)).
 * 3. If the creature exists, has a visual controller, and has a valid visual part at slot 0xFF, invokes CheckVisualLocation on that part; otherwise falls back to the player creature returned by CServerExoApp::GetPlayerCreature().
 * 4. Pushes the integer-converted boolean result onto the VM stack via StackPushInteger; returns 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Compiler Codegen Notes:
 * Calling `GetPartBySlot(0xFF)->CheckVisualLocation(pLocStruct, GetAreaContext())` in both branches of the `if/else` gives `pLocStruct` three pre-optimization uses so MSVC 7.1 assigns stack slots `[pLocStruct, oidTarget, temp CObjectId]` at `esp+0x4/0x8/0xc`, then tail-merges the common `GetPartBySlot(0xFF)` and `CheckVisualLocation` sequence automatically. Using `if (!StackPushInteger(nRes)) return -99; return 0;` preserves the inline `-100` early-return epilogue between the two `StackPop` calls.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

class CVirtualMachine {
public:
    int32_t StackPushInteger(int32_t nValue);
    int32_t StackPopEngineStructure(int32_t nType, void** ppStruct);
    int32_t StackPopObject(uint32_t* pOutObjectId);
};

class CVisualPart {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93();
    virtual bool CheckVisualLocation(void* pLocStruct, void* pAreaContext);
};

class CVisualController {
public:
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual CVisualPart* GetPartBySlot(int32_t nSlot);
};

class CServerCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual CVisualController* GetVisualController();
};

class CServerExoApp {
public:
    uint8_t m_pad00[0x124];
    void* m_pAreaContext;

    void* GetAreaContext() { return m_pAreaContext; }
    CServerCreature* GetCreatureById(const CObjectId& oid);
    CServerCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandCheckVisualLocation(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandCheckVisualLocation(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    uint32_t oidTarget;
    void* pLocStruct;

    if (!pVM->StackPopEngineStructure(2, &pLocStruct)) {
        return -100;
    }
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CServerCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureById(CObjectId(oidTarget));
    int32_t nRes;
    if (pCreature && pCreature->GetVisualController() && pCreature->GetVisualController()->GetPartBySlot(0xFF)) {
        nRes = pCreature->GetVisualController()->GetPartBySlot(0xFF)->CheckVisualLocation(pLocStruct, g_pAppManager->GetServerExoApp()->GetAreaContext());
    } else {
        nRes = g_pAppManager->GetServerExoApp()->GetPlayerCreature()->GetVisualController()->GetPartBySlot(0xFF)->CheckVisualLocation(pLocStruct, g_pAppManager->GetServerExoApp()->GetAreaContext());
    }
    if (!pVM->StackPushInteger(nRes)) {
        return -99;
    }
    return 0;
}
