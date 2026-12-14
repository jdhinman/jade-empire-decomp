// Function: je_crt_00428ec0
// Address:  0x00428ec0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:06:50.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00428ec0
/*
 * Notes:
 * CObjectManager::UpdateActiveTarget (0x00428ec0, 50 bytes, Engine_Runtime_CRT.cpp) resolves an object identifier stored in the owning manager instance, downcasts the resolved game object through its virtual interface, and forwards a notification call to the resulting entity.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the object manager instance. Offset +0x11c (`m_oidActiveTarget`) stores a packed 32-bit Aurora/Odyssey object identifier.
 * - Local stack variable `pObject` ([esp+0x0]): Receives the resolved `CGameObject*` output pointer from `GetGameObject` (0x004610b0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `pObject` to null on the stack and invokes `this->GetGameObject(&m_oidActiveTarget, &pObject)` (0x004610b0), which decodes the high-bit object type tag (`0xf8000000 >> 0x1b`) to look up the object.
 * 2. If `pObject` is non-null, dispatches virtual slot 11 (`vtable + 0x2c`, `AsGameEntity()`) to obtain the concrete entity pointer.
 * 3. If the downcast returns a non-null `CGameEntity*`, invokes `CGameEntity::NotifyAreaManager()` (0x004ad6f0), which extracts bits 19..26 from `[entity+0x08]` and dispatches into the global application subsystem at `[g_pApp + 0xa0]`.
 * 
 * Edge Cases & Codegen:
 * Both null checks guard safely against missing/destroyed object IDs or objects that do not implement the target entity interface. MSVC 7.1 `/O2` allocates the 4-byte local with `push ecx`, defers the zero-store `mov DWORD PTR [esp+0x8], 0` until after argument pushes, and cleans up with `pop ecx; ret`, matching all 18 instructions and 50 bytes.
 */

#include "je_common.h"

class CGameEntity {
public:
    void NotifyAreaManager();
};

class CGameObject {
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
    virtual CGameEntity* AsGameEntity();
};

class CObjectManager {
public:
    uint8_t  m_pad00[0x11c];
    uint32_t m_oidActiveTarget;

    int GetGameObject(uint32_t* pObjectId, CGameObject** ppObject);
    void UpdateActiveTarget();
};

void CObjectManager::UpdateActiveTarget() {
    CGameObject* pObject = 0;
    GetGameObject(&m_oidActiveTarget, &pObject);
    if (pObject) {
        CGameEntity* pEntity = pObject->AsGameEntity();
        if (pEntity) {
            pEntity->NotifyAreaManager();
        }
    }
}
