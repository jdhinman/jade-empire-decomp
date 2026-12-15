// Function: je_game_0048ac10
// Address:  0x0048ac10 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:24:36.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ac10
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetGuiOption is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops a single integer argument from the script VM stack and forwards it to the active in-game GUI controller.
 * 
 * Calling convention and layout: __thiscall member function taking `this` (CNWVirtualMachineCommands*) in ECX and two 4-byte stack arguments (`int nCommandId` at [esp+0x4], `int nParameters` at [esp+0x8], cleaned via `ret 0x8`), returning an NWScript VM status code in EAX. It accesses the global `CAppManager* g_pAppManager` (0x76C924), which holds `CVirtualMachine* m_pVirtualMachine` at +0x9C and `CClientExoAppInternal* m_pClientExoApp` at +0xA0. `CClientExoAppInternal::GetGuiManager()` (0x4246D0) returns a `CGuiManager*` containing `CInGameGuiController* m_pInGameGui` at offset +0x1C8, whose virtual `ApplyScriptOption(int)` resides at vtable slot 55 (+0xDC).
 * 
 * Algorithm and invariants: Pops an integer `nOption` via `CVirtualMachine::StackPopInteger(&nOption)` (0x694970). If the pop fails (returns 0), returns `-100` (`0xFFFFFF9C`, VM stack underflow error). Otherwise retrieves `m_pInGameGui` from the client's GUI manager, invokes its virtual slot +0xDC with `nOption`, and returns `0` (success). Assumes `g_pAppManager`, `m_pVirtualMachine`, `m_pClientExoApp`, `GetGuiManager()`, and `m_pInGameGui` are non-NULL.
 * 
 * Codegen details: Under MSVC 7.1 /O2, a single 4-byte stack slot (`push ecx` / `pop ecx`) holds `nOption`. Binding `m_pVirtualMachine` to a local `CVirtualMachine* pVM` aligns the scratch register phase (`eax/ecx/edx`) for both global loads, and binding `GetGuiManager()` to a local `CGuiManager* pGuiMgr` lets MSVC load `m_pInGameGui` directly into ECX (`mov ecx, [eax+0x1c8]`) without an extra register-to-register move.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CInGameGuiController {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void ApplyScriptOption(int nOption);
};

struct CGuiManager {
    unsigned char m_pad000[0x1c8];
    CInGameGuiController* m_pInGameGui;
};

class CClientExoAppInternal {
public:
    CGuiManager* GetGuiManager();
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetGuiOption(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetGuiOption(int nCommandId, int nParameters) {
    int nOption;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nOption)) {
        return -100;
    }
    CGuiManager* pGuiMgr = g_pAppManager->m_pClientExoApp->GetGuiManager();
    pGuiMgr->m_pInGameGui->ApplyScriptOption(nOption);
    return 0;
}
