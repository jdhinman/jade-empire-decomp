// Function: je_crt_004bfeb0
// Address:  0x004bfeb0 (1163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:32:22.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bfeb0
/*
 * Notes:
 * CCreature::DrawWeapons (0x004bfeb0, 1,163 B, .\ccreature.cpp) instantiates, scene-attaches, and hooks primary and secondary combat-style weapon visuals onto a creature's appearance model and initializes its weapon controller.
 * 
 * Parameters & layout:
 * - this (ECX): CCreature with virtual IsPlayer (vtable +0x28) and GetAppearance (vtable +0xcc), CWeaponController* m_pWeaponController (+0x37c), void** m_pAttachHooks (+0x388), m_nAttachPointCount (+0x38c), CExoArrayList<CCombatStyle*> m_aStyles (+0x464), CCreatureInventory* m_pInventory (+0x550), m_nActiveStyle (+0x584), m_bCanDrawWeapons (+0x588), and CCreatureEffectList m_effectList (+0x678).
 * - bForce ([esp+0x4]): bypasses the inventory/can-draw guard when non-zero.
 * - CCombatStyle holds bit-31 m_bWeaponsDrawn (+0x00), m_pPrimaryAnim (+0xc8), 0x58-byte CVisualObject arrays m_pPrimaryWeapons (+0xcc) and m_pSecondaryWeapons (+0xd4), weapon data pointers (+0xd0, +0xd8), and counts (+0xec, +0x100).
 * 
 * Algorithm & side effects:
 * - Exits early if player weapons are hidden (g_bHidePlayerWeapons at 0x76c9ac), triggers ApplyCombatAction(0x57, 0, -1, 2.0f) if effect 0x57 is active, or returns if m_nActiveStyle == -1, style weapons are already drawn, or (!bForce && (GetWeaponCount(1) <= 0 || !m_bCanDrawWeapons)).
 * - Calls LoadWeaponModels (0x0046c980), loops primary weapons (asserting ccreature.cpp line 0xba1 if m_pPrimaryWeapons is null) and secondary weapons up to m_nAttachPointCount, attaching each visual to GetCurrentScene()->GetWorldScene() (+0x1c8) and hooking models (mask 0xff) onto the creature appearance model via vtable +0x94.
 * - Updates m_pWeaponController via SetupWeapons (0x00453aa0), ResetWeaponState (0x0046c760), and pointer copies.
 * 
 * Codegen:
 * - Inline CCombatStyle getters, local pScene via GetWorldScene(), and out-of-line vs loop-inlined style indexing reproduce all 333 instructions and the exact 0x0c stack frame.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

class CRenderScene {
public:
    unsigned char m_pad000[0x1C8];
    void* m_pWorldScene;
    inline void* GetWorldScene() { return m_pWorldScene; }
};

class CSceneManager {
public:
    CRenderScene* GetCurrentScene();
};

class CGameAppManager {
public:
    unsigned char m_pad00[0xA0];
    CSceneManager* m_pSceneManager;
};

extern CExoBase* g_pExoBase;
extern CGameAppManager* g_pAppManager;
extern uint8_t g_bHidePlayerWeapons;

class CModelObject {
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void AttachToParent(CModelObject* pParent, void* pHook, int nParam2, int nParam3);
};

class CVisualObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void AttachToScene(void* pScene);
    virtual CModelObject* GetModel(int nMask);

    unsigned char m_pad04[0x54];
};

class CCombatStyle {
public:
    uint32_t m_nStyleFlags : 31;
    uint32_t m_bWeaponsDrawn : 1;
    inline int CanDrawWeapons() const { return !m_bWeaponsDrawn; }
    unsigned char m_pad04[0xC4];
    void* m_pPrimaryAnim;               // +0xC8
    CVisualObject* m_pPrimaryWeapons;   // +0xCC
    void* m_pPrimaryWeaponData;         // +0xD0
    CVisualObject* m_pSecondaryWeapons; // +0xD4
    void* m_pSecondaryWeaponData;       // +0xD8
    unsigned char m_padDC[0x10];
    int m_nPrimaryWeaponCount;          // +0xEC
    unsigned char m_padF0[0x10];
    int m_nSecondaryWeaponCount;        // +0x100

    void LoadWeaponModels();
    void ResetWeaponState();
    inline void* GetPrimaryAnim() const { return m_pPrimaryAnim; }
    inline CVisualObject* GetPrimaryWeapons() const { return m_pPrimaryWeapons; }
    inline void* GetPrimaryWeaponData() const { return m_pPrimaryWeaponData; }
    inline void* GetSecondaryWeaponData() const { return m_pSecondaryWeaponData; }
    inline int GetPrimaryWeaponCount() const { return m_nPrimaryWeaponCount; }
    inline int GetSecondaryWeaponCount() const { return m_nSecondaryWeaponCount; }
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
    T& GetStyleRef(int nIndex);
};

class CCreatureEffectList {
public:
    int HasEffect(int nEffectId);
};

class CCreatureInventory {
public:
    int GetWeaponCount(int nType);
};

class CWeaponController {
public:
    unsigned char m_pad00[0x04];
    void* m_pPrimaryAnim;               // +0x04
    CVisualObject* m_pPrimaryWeapons;   // +0x08
    void* m_pPrimaryWeaponData;         // +0x0C

    void SetupWeapons(void* pPrimaryData, int nPrimaryCount, void* pSecondaryData, int nSecondaryCount);
};

class CCreature {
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
    virtual int IsPlayer();          // +0x28 (slot 10)
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual CVisualObject* GetAppearance(); // +0xCC (slot 51)

    unsigned char m_pad004[0x378];
    CWeaponController* m_pWeaponController; // +0x37C
    unsigned char m_pad380[0x08];
    void** m_pAttachHooks;                  // +0x388
    int m_nAttachPointCount;                // +0x38C
    unsigned char m_pad390[0xD4];
    CExoArrayList<CCombatStyle*> m_aStyles; // +0x464
    unsigned char m_pad470[0xE0];
    CCreatureInventory* m_pInventory;       // +0x550
    unsigned char m_pad554[0x30];
    int m_nActiveStyle;                     // +0x584
    int m_bCanDrawWeapons;                  // +0x588
    unsigned char m_pad58C[0xEC];
    CCreatureEffectList m_effectList;       // +0x678

    void ApplyCombatAction(int nActionId, int nParam1, int nParam2, float fDuration);
    void DrawWeapons(int bForce);
};

void CCreature::DrawWeapons(int bForce) {
    if (IsPlayer() && g_bHidePlayerWeapons) {
        return;
    }

    if (m_effectList.HasEffect(0x57)) {
        ApplyCombatAction(0x57, 0, -1, 2.0f);
        return;
    }

    if (m_nActiveStyle == -1) {
        return;
    }

    if (!m_aStyles.GetStyleRef(m_nActiveStyle)->CanDrawWeapons()) {
        return;
    }

    if ((m_pInventory->GetWeaponCount(1) <= 0 || !m_bCanDrawWeapons) && !bForce) {
        return;
    }

    m_aStyles.GetStyleRef(m_nActiveStyle)->LoadWeaponModels();

    int nSlotIdx;
    for (nSlotIdx = 0; nSlotIdx < m_aStyles[m_nActiveStyle]->m_nPrimaryWeaponCount; ++nSlotIdx) {
        if (m_aStyles[m_nActiveStyle]->m_pPrimaryWeapons == 0) {
            g_pExoBase->m_pDebug->Assert(0xba1, ".\\ccreature.cpp", "A creature's style has weapons but the animbases");
        }
        CVisualObject* pWeapon = &m_aStyles[m_nActiveStyle]->m_pPrimaryWeapons[nSlotIdx];
        void* pScene = g_pAppManager->m_pSceneManager->GetCurrentScene()->GetWorldScene();
        pWeapon->AttachToScene(pScene);
        if (pWeapon->GetModel(0xff) != 0 && GetAppearance() != 0 && GetAppearance()->GetModel(0xff) != 0 && m_nAttachPointCount != 0) {
            pWeapon->GetModel(0xff)->AttachToParent(GetAppearance()->GetModel(0xff), m_pAttachHooks[nSlotIdx], 0, 3);
        }
    }

    for (int j = 0; nSlotIdx < m_nAttachPointCount && j < m_aStyles[m_nActiveStyle]->m_nSecondaryWeaponCount; ++nSlotIdx, ++j) {
        CVisualObject* pWeapon = &m_aStyles[m_nActiveStyle]->m_pSecondaryWeapons[j];
        void* pScene = g_pAppManager->m_pSceneManager->GetCurrentScene()->GetWorldScene();
        pWeapon->AttachToScene(pScene);
        if (pWeapon->GetModel(0xff) != 0 && GetAppearance() != 0 && GetAppearance()->GetModel(0xff) != 0) {
            pWeapon->GetModel(0xff)->AttachToParent(GetAppearance()->GetModel(0xff), m_pAttachHooks[nSlotIdx], 0, 3);
        }
    }

    if (m_pWeaponController != 0) {
        m_pWeaponController->SetupWeapons(
            m_aStyles.GetStyleRef(m_nActiveStyle)->GetPrimaryWeaponData(),
            m_aStyles.GetStyleRef(m_nActiveStyle)->GetPrimaryWeaponCount(),
            m_aStyles.GetStyleRef(m_nActiveStyle)->GetSecondaryWeaponData(),
            m_aStyles.GetStyleRef(m_nActiveStyle)->GetSecondaryWeaponCount());
        m_aStyles.GetStyleRef(m_nActiveStyle)->ResetWeaponState();
        m_pWeaponController->m_pPrimaryAnim = m_aStyles.GetStyleRef(m_nActiveStyle)->GetPrimaryAnim();
        m_pWeaponController->m_pPrimaryWeaponData = m_aStyles.GetStyleRef(m_nActiveStyle)->GetPrimaryWeaponData();
        m_pWeaponController->m_pPrimaryWeapons = m_aStyles.GetStyleRef(m_nActiveStyle)->GetPrimaryWeapons();
    }
}
