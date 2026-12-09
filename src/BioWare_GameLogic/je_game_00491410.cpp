// Function: je_game_00491410
// Address:  0x00491410 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:59:53.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491410
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandResetObjectSlots (0x00491410, 199 bytes) is an NWScript virtual machine command handler in BioWare's Aurora Engine that resolves a target world object by ID and resets state on its primary (0xFF) and optional secondary (0xFE) equipment/component slots.
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCommandId, int nParameters), unused because operands come from the script stack.
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) to pop oidTarget via CVirtualMachine::StackPopObject (0x00694ca0), returning -100 if the pop fails.
 * - Reads g_pGameApp->m_pObjectManager (+0xa0) and resolves oidTarget via CObjectManager::GetGameObject(const CObjectID&, CGameObject**) (0x004610b0), comparing the status byte against global g_nObjectLookupSuccess (0x006e8470).
 * - Downcasts CGameObject* to CWorldObject* via virtual slot 6 (+0x18), accesses its equipment/slot manager via virtual slot 51 (+0xcc), queries slots 0xFF and 0xFE via virtual slot 3 (+0x0c), and invokes virtual slot 122 (+0x1e8) to reset each slot.
 * 
 * Algorithm & Side Effects:
 * 1. Pops oidTarget; if StackPopObject fails, returns -100 at the function tail.
 * 2. Resolves pObj and downcasts to pWorld; if pWorld is null, returns 0 immediately.
 * 3. Unconditionally resets slot 0xFF via pWorld->GetEquipmentManager()->GetSlot(0xFF)->ResetSlotState().
 * 4. Checks whether slot 0xFE is non-null, and if so re-queries and resets slot 0xFE as well, then returns 0.
 * 
 * Codegen Notes:
 * Writing an explicit early `if (pWorld == 0) return 0;` inside the `GetGameObject` success block breaks inner SESE hammock shrink-wrapping in MSVC 7.1, keeping `push esi` right after the `StackPopObject` check and placing `pop esi` inside the shared `xor eax, eax` epilogue.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CEquipmentSlot {
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004();
    virtual void V005(); virtual void V006(); virtual void V007(); virtual void V008(); virtual void V009();
    virtual void V010(); virtual void V011(); virtual void V012(); virtual void V013(); virtual void V014();
    virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029();
    virtual void V030(); virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034();
    virtual void V035(); virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043(); virtual void V044();
    virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048(); virtual void V049();
    virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064();
    virtual void V065(); virtual void V066(); virtual void V067(); virtual void V068(); virtual void V069();
    virtual void V070(); virtual void V071(); virtual void V072(); virtual void V073(); virtual void V074();
    virtual void V075(); virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083(); virtual void V084();
    virtual void V085(); virtual void V086(); virtual void V087(); virtual void V088(); virtual void V089();
    virtual void V090(); virtual void V091(); virtual void V092(); virtual void V093(); virtual void V094();
    virtual void V095(); virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103(); virtual void V104();
    virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109();
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114();
    virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121();
    virtual void ResetSlotState(); // +0x1e8 (slot 122)
};

struct CEquipmentManager {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual CEquipmentSlot* GetSlot(int nSlotId); // +0x0c (slot 3)
};

struct CWorldObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual CEquipmentManager* GetEquipmentManager(); // +0xcc (slot 51)
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual CWorldObject* AsWorldObject(); // +0x18 (slot 6)
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
};

struct CObjectManager {
    uint8_t GetGameObject(const CObjectID& oidObject, CGameObject** ppObject);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CObjectManager* m_pObjectManager;   // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CGameApp* g_pGameApp;
extern uint8_t g_nObjectLookupSuccess;

struct CNWVirtualMachineCommands {
    int ExecuteCommandResetObjectSlots(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandResetObjectSlots(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    uint32_t oidTarget;
    if (g_pGameApp->GetVirtualMachine()->StackPopObject(&oidTarget)) {
        CGameObject* pObj;
        if (g_pGameApp->GetObjectManager()->GetGameObject(CObjectID(oidTarget), &pObj) == g_nObjectLookupSuccess) {
            CWorldObject* pWorld = pObj->AsWorldObject();
            if (pWorld == 0) {
                return 0;
            }
            pWorld->GetEquipmentManager()->GetSlot(0xFF)->ResetSlotState();
            if (pWorld->GetEquipmentManager()->GetSlot(0xFE) != 0) {
                pWorld->GetEquipmentManager()->GetSlot(0xFE)->ResetSlotState();
            }
        }
        return 0;
    }

    return -100;
}
