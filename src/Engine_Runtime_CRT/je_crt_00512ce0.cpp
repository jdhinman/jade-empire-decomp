// Function: je_crt_00512ce0
// Address:  0x00512ce0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:47:45.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512ce0
/*
 * Notes:
 * Subsystem & Role:
 * `CObjectLinkController::NotifyTargetCreature` is a `__thiscall` object-lookup dispatch helper in `Engine_Runtime_CRT.cpp` that resolves a stored game object ID through the global `CGameObjectArray`, dynamically casts it to a creature/sub-object via virtual slot `+0xCC`, and invokes its virtual update method at vtable offset `+0x20`.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CObjectLinkController`, storing a 32-bit object identifier `uint32_t m_oidTarget` at offset `+0x3C`.
 * - `g_pClientExoApp`: global `CClientExoApp*` singleton holding `CGameObjectArray* m_pObjectArray` at offset `+0xA0`.
 * - `CGameObject`: polymorphic engine object whose virtual slot `+0xCC` (`AsCreature`) returns a `CGameCreature*` or `NULL`.
 * - `CGameCreature`: polymorphic subclass whose virtual slot `+0x20` (`UpdateAttachment`) performs the target notification.
 * 
 * Algorithm & Side Effects:
 * The method copies `m_oidTarget` into a 4-byte stack local and passes its address to `g_pClientExoApp->m_pObjectArray->GetGameObject(&oidTarget)`. If the lookup returns a non-null `CGameObject*`, it calls `pObject->AsCreature()`; if that also returns non-null, it invokes `pCreature->UpdateAttachment()`.
 * 
 * Edge Cases & Codegen:
 * Missing or non-creature object IDs safely no-op without dereferencing null pointers. Under MSVC 7.1 `/O2`, the 4-byte stack slot for `oidTarget` is allocated via `push ecx` and released via `pop ecx`, avoiding `sub esp, 4` / `add esp, 4`, with both virtual calls dispatched through `EDX` and `ECX`.
 */

#include "je_common.h"

class CGameCreature {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void UpdateAttachment();
};

class CGameObject {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3C();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4C();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5C();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6C();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7C();
    virtual void Slot80(); virtual void Slot84(); virtual void Slot88(); virtual void Slot8C();
    virtual void Slot90(); virtual void Slot94(); virtual void Slot98(); virtual void Slot9C();
    virtual void SlotA0(); virtual void SlotA4(); virtual void SlotA8(); virtual void SlotAC();
    virtual void SlotB0(); virtual void SlotB4(); virtual void SlotB8(); virtual void SlotBC();
    virtual void SlotC0(); virtual void SlotC4(); virtual void SlotC8();
    virtual CGameCreature* AsCreature();
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const uint32_t* pObjectId);
};

class CClientExoApp {
public:
    uint8_t m_aHeader[0xA0];
    CGameObjectArray* m_pObjectArray;
};

extern CClientExoApp* g_pClientExoApp;

class CObjectLinkController {
public:
    uint8_t m_aHeader[0x3C];
    uint32_t m_oidTarget;

    void NotifyTargetCreature();
};

void CObjectLinkController::NotifyTargetCreature() {
    uint32_t oidTarget = m_oidTarget;
    CGameObjectArray* pArray = g_pClientExoApp->m_pObjectArray;
    CGameObject* pObject = pArray->GetGameObject(&oidTarget);
    if (pObject) {
        CGameCreature* pCreature = pObject->AsCreature();
        if (pCreature) {
            pCreature->UpdateAttachment();
        }
    }
}
