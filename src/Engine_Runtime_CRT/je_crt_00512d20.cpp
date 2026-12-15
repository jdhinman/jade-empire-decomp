// Function: je_crt_00512d20
// Address:  0x00512d20 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:04:29.560Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512d20
/*
 * Notes:
 * Subsystem: Engine Runtime / Game Object Component Refresh (Engine_Runtime_CRT.cpp).
 * Role: CObjectActionNode::RefreshTargetComponent resolves the target object ID stored at +0x3C via the global application manager's game object table, queries the object's target component via virtual dispatch, and invokes its reset and refresh hooks when present.
 * 
 * Parameters & Struct Layout (__thiscall, 0 stack args):
 * - this (ECX): CObjectActionNode
 *   +0x3C: m_oidTarget (uint32_t) — target CGameObject ID.
 * - g_pAppManager (CAppManager* at 0x0076C924): global Aurora application manager singleton; +0xA0 holds CGameObjectTable* m_pObjectTable.
 * - CGameObject vtable +0xCC (slot 51): GetTargetComponent() -> returns CTargetComponent* (may be NULL).
 * - CTargetComponent vtable +0x68 (slot 26): ResetState(); vtable +0x20 (slot 8): RefreshState().
 * 
 * Algorithm & Codegen:
 * Copies m_oidTarget into a stack local (oidTarget) and caches g_pAppManager->m_pObjectTable (+0xA0) in a local pointer before calling CGameObjectTable::GetGameObject(oidTarget) (0x00461950). Caching pTable in a local after oidTarget aligns MSVC 7.1 (/O2) scratch register assignment so ECX loads g_pAppManager->m_pObjectTable while EDX takes &oidTarget. If pObject is non-null, lazily pushes ESI, calls vtable +0xCC, and if the returned component is non-null, calls vtable +0x68 followed by vtable +0x20.
 */

#include "je_common.h"

class CTargetComponent {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void RefreshState();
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
    virtual void ResetState();
};

class CGameObject {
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
    virtual CTargetComponent* GetTargetComponent();
};

class CGameObjectTable {
public:
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

class CAppManager {
public:
    uint8_t m_aPad[0xA0];
    CGameObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;

class CObjectActionNode {
public:
    uint8_t m_aPad[0x3C];
    uint32_t m_oidTarget;

    void RefreshTargetComponent();
};

void CObjectActionNode::RefreshTargetComponent() {
    uint32_t oidTarget = m_oidTarget;
    CGameObjectTable* pTable = g_pAppManager->m_pObjectTable;
    CGameObject* pObject = pTable->GetGameObject(oidTarget);
    if (pObject != 0) {
        CTargetComponent* pComponent = pObject->GetTargetComponent();
        if (pComponent != 0) {
            pComponent->ResetState();
            pComponent->RefreshState();
        }
    }
}
