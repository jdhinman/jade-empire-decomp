// Function: je_game_00499110
// Address:  0x00499110 (378 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:10:49.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499110
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetWeaponEffects implements a NWScript command that enables or disables weapon visual effects on both primary (slot 0xff) and secondary (slot 0xfe) equipped items of a target object. Parameters: implicit this pointer in ecx (CVirtualMachineCmds*), int nCommandId, and int nNumParams. It pops an object ID via StackPopObject and an integer boolean bEnable via StackPopInteger from g_pAppManager->m_pVirtualMachine, returning -100 on any stack underflow. When g_pAppManager->m_pServerExoApp->m_nActiveSessionCount (+0x1ec) is non-zero, it resolves the target CGameObject via GetGameObject(CObjectId(nObjectId)). If non-null, it queries pObj->GetInventory() (virtual slot 0xcc) and GetItemInSlot (virtual slot 0xc) for slots 0xff and 0xfe, calling virtual slot 0x1bc (EnableWeaponEffect) when bEnable is non-zero or virtual slot 0x1c0 (DisableWeaponEffect) when bEnable is zero on each occupied slot. Returns 0 on success.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

struct CEquippedItem {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc174() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc17C() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc184() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc18C() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc194() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc19C() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A4() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1AC() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B4() = 0;
    virtual void VFunc1B8() = 0;
    virtual void EnableWeaponEffect() = 0;
    virtual void DisableWeaponEffect() = 0;
};

struct CInventory {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual CEquippedItem* GetItemInSlot(int nSlot) = 0;
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual CInventory* GetInventory() = 0;
};

struct CVirtualMachine {
    int StackPopInteger(int* pOutVal);
    int StackPopObject(unsigned int* pOutObjId);
};

struct CServerExoApp {
    unsigned int m_pad00[123];
    unsigned int m_nActiveSessionCount;

    CGameObject* GetGameObject(const CObjectId& cObjectId);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteSetWeaponEffects(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetWeaponEffects(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nObjectId;
    int bEnable;
    if (!pVM->StackPopObject(&nObjectId) || !pVM->StackPopInteger(&bEnable)) {
        return -100;
    }
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    if (pServer->m_nActiveSessionCount > 0) {
        CGameObject* pObj = pServer->GetGameObject(CObjectId(nObjectId));
        if (pObj != 0) {
            if (bEnable != 0) {
                if (pObj->GetInventory()->GetItemInSlot(0xff) != 0) {
                    pObj->GetInventory()->GetItemInSlot(0xff)->EnableWeaponEffect();
                }
                if (pObj->GetInventory()->GetItemInSlot(0xfe) != 0) {
                    pObj->GetInventory()->GetItemInSlot(0xfe)->EnableWeaponEffect();
                }
            } else {
                if (pObj->GetInventory()->GetItemInSlot(0xff) != 0) {
                    pObj->GetInventory()->GetItemInSlot(0xff)->DisableWeaponEffect();
                }
                if (pObj->GetInventory()->GetItemInSlot(0xfe) != 0) {
                    pObj->GetInventory()->GetItemInSlot(0xfe)->DisableWeaponEffect();
                }
            }
        }
    }
    return 0;
}
