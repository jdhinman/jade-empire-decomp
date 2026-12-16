// Function: je_crt_004fcdb0
// Address:  0x004fcdb0 (399 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:34:06.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fcdb0
/*
 * Notes:
 * Subsystem & Purpose: CCombatAreaInfo::ActivateSubCombatStart() (VA 0x004fcdb0, 399 bytes, Engine_Runtime_CRT.cpp / CCombatAreaInfo, paired with AddParticipant at 0x004fd400) initiates combat or sub-combat state in a combat area: validates area combat-start script hooks (slot 0x1C when sub-combat is already active, slot 0x1D otherwise), optionally resets the camera mode to 0, activates combat music/input state, and dispatches a type-6 script event onto CAIMaster.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX, preserved in ESI; 0 stack args, plain ret; local frame 0x8 bytes with 1-state SEH guarding operator new + CScriptEventData constructor; returns void).
 * 
 * Struct Layout & Callees:
 * - CCombatAreaInfo: +0x04 int m_bSubCombatActive; +0x0C int m_bCombatMusicActive; +0x18 CObjectId m_oidArea; +0x24 int m_bSuppressMusic.
 * - CGameObject: vtable +0x24 virtual CArea* AsArea(); CArea: vtable +0xC0 virtual CResRefScript* GetScript(int nSlot).
 * - CAppManager (g_pAppManager): +0xA0 CObjectArray* (GetGameObject at je_game_00461950); +0xA8 CAIMaster* (AddEventDeltaTime at je_render_00402b20); +0xAC CInputSystem* (+0x14 int* m_pInputLock, cleared to 0).
 * - CScriptEventData (0x34 bytes, ctor je_crt_00478f90): +0x00 uint16_t m_nEventType = 6, wrapped in 8-byte CAIVariantData (ctor je_ai_004012c0).
 * - Callees: CResRefScript::IsValid (je_res_00654ed0), HasValidCombatants (je_crt_004fba80), SetCameraMode (je_crt_00409ee0), SetCombatStateFlag (je_crt_004fbcf0), StartSubCombatTransition (je_crt_004fbd80), PrepareCombatStart (je_crt_004fca00).
 * 
 * Edge Cases & Invariants: When m_bSubCombatActive is already nonzero, exits immediately after StartSubCombatTransition() without dispatching the type-6 area combat-start event or clearing the input lock. Null area lookup or invalid script ref safely short-circuits.
 * 
 * MSVC .NET 2003 Codegen Notes: Using inline CAppManager::GetAIMaster() fixes the `mov edx, ds:g_nEventIdScriptEvent; mov ecx, [reg+0xa8]; push edx` schedule (98.47%), and reading g_pAppManager through a cast-free `CAppManager* const volatile&` inline helper prevents MSVC 7.1 from coalescing the g_pAppManager load into ecx, yielding `mov eax, ds:g_pAppManager; mov edx, ds:g_nEventIdScriptEvent; mov ecx, [eax+0xa8]; push edx` for an exact 131/131 (100%) full-TU match.
 */

#include "je_common.h"

struct CObjectId {
    unsigned int m_nId;
};

class CResRefScript {
public:
    int IsValid();
};

class CArea {
public:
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
    virtual CResRefScript* GetScript(int nScriptSlot) = 0;
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual CArea* AsArea() = 0;
};

class CObjectArray {
public:
    CGameObject* GetGameObject(CObjectId* pOid);
};

class CScriptEventData {
public:
    unsigned short m_nEventType;
    unsigned char m_pad02[0x32];

    CScriptEventData();
};

class CAIVariantData {
public:
    int m_nFlags;
    CScriptEventData* m_pData;

    CAIVariantData(CScriptEventData* pData);
    CAIVariantData(const CAIVariantData& other);
    ~CAIVariantData() {}
};

class CAIMaster {
public:
    void AddEventDeltaTime(int nDays, int nTime, CObjectId* pCaller, CObjectId* pObject, int nEventId, CAIVariantData payload);
};

struct CInputSystem {
    unsigned char m_pad00[0x14];
    int* m_pInputLock;
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CObjectArray* m_pObjectArray;
    unsigned char m_padA4[0x4];
    CAIMaster* m_pAIMaster;
    CInputSystem* m_pInputSystem;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
    CAIMaster* GetAIMaster() { return m_pAIMaster; }
    CInputSystem* GetInputSystem() { return m_pInputSystem; }
    void SetCameraMode(int nMode);
};

extern CAppManager* g_pAppManager;
extern int g_nEventIdScriptEvent;

inline CAppManager* AcquireAppManager(CAppManager* const volatile& rpApp) { return rpApp; }

class CCombatAreaInfo {
public:
    unsigned char m_pad00[0x4];
    int m_bSubCombatActive;
    unsigned char m_pad08[0x4];
    int m_bCombatMusicActive;
    unsigned char m_pad10[0x8];
    CObjectId m_oidArea;
    unsigned char m_pad1c[0x8];
    int m_bSuppressMusic;

    int IsSubCombatActive() const { return m_bSubCombatActive; }
    int IsMusicSuppressed() const { return m_bSuppressMusic; }
    int HasValidCombatants();
    void SetCombatStateFlag(int nFlag);
    void StartSubCombatTransition();
    void PrepareCombatStart();

    void ActivateSubCombatStart();
};

void CCombatAreaInfo::ActivateSubCombatStart() {
    CGameObject* pObj;
    CResRefScript* pScript;

    if ((IsSubCombatActive()
            && (pObj = g_pAppManager->GetObjectArray()->GetGameObject(&m_oidArea)) != 0
            && pObj->AsArea() != 0
            && (pScript = pObj->AsArea()->GetScript(0x1c)) != 0
            && pScript->IsValid())
        || (!IsSubCombatActive()
            && (pObj = g_pAppManager->GetObjectArray()->GetGameObject(&m_oidArea)) != 0
            && pObj->AsArea() != 0
            && (pScript = pObj->AsArea()->GetScript(0x1d)) != 0
            && pScript->IsValid()))
    {
        if (HasValidCombatants()) {
            g_pAppManager->SetCameraMode(0);
        }
        SetCombatStateFlag(1);
    }

    if (IsSubCombatActive()) {
        StartSubCombatTransition();
        return;
    }

    PrepareCombatStart();
    m_bCombatMusicActive = (IsMusicSuppressed() == 0);
    *g_pAppManager->GetInputSystem()->m_pInputLock = 0;

    CScriptEventData* pEventData = new CScriptEventData();
    pEventData->m_nEventType = 6;
    AcquireAppManager(g_pAppManager)->GetAIMaster()->AddEventDeltaTime(
        0, 0, &m_oidArea, &m_oidArea, g_nEventIdScriptEvent, CAIVariantData(pEventData)
    );
}
