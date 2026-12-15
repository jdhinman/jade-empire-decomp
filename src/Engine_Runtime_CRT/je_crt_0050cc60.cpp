// Function: je_crt_0050cc60
// Address:  0x0050cc60 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:30:13.942Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cc60
/*
 * Notes:
 * CGameEventHandler::OnObjectStateChanged (Engine_Runtime_CRT.cpp, 0x0050cc60) handles an object state-change callback by triggering animation/event 0x5B (91) on the target object's animation controller when enabled.
 * 
 * Parameters & Key Globals (2 stack args, ret 0x8):
 * - pObject (CGameObject*, [esp+0x8] after push esi): target polymorphic game object; may be null.
 * - nEnabled (int, [esp+0xC] after push esi): non-zero flag enabling the event trigger.
 * - g_nDefaultCallbackResult (0x006f4e74, int, initialized to 1): global return code returned unconditionally after processing.
 * 
 * Algorithm & Side Effects:
 * Validates that pObject is non-null, invokes its 7th virtual method (vtable + 0x18, GetAnimController) to ensure a controller is present, and checks that nEnabled is non-zero. When all three conditions hold, it calls GetAnimController() a second time and invokes TriggerAnimEvent (0x004be030) on the returned controller with arguments (0x5B, 0, -1, 2.0f). Finally returns g_nDefaultCallbackResult.
 * 
 * Codegen Notes:
 * Because the receiver expression pObject->GetAnimController() is evaluated after pushing the four call arguments right-to-left (0x40000000 = 2.0f, 0xFFFFFFFF = -1, 0, 0x5B), MSVC 7.1 (/O2) emits the four pushes before the second virtual call [edx+0x18] and passes its EAX result directly into ECX for the callee at 0x004be030.
 */

#include "je_common.h"

class CAnimController {
public:
    void TriggerAnimEvent(int nEventId, int nParam1, int nParam2, float fSpeed);
};

class CGameObject {
public:
    virtual ~CGameObject();
    virtual int GetObjectType();
    virtual uint32_t GetObjectId();
    virtual void Update();
    virtual void Render();
    virtual void Reset();
    virtual CAnimController* GetAnimController();
};

extern int g_nDefaultCallbackResult;

class CGameEventHandler {
public:
    int OnObjectStateChanged(CGameObject* pObject, int nEnabled);
};

int CGameEventHandler::OnObjectStateChanged(CGameObject* pObject, int nEnabled) {
    if (pObject != 0 && pObject->GetAnimController() != 0 && nEnabled != 0) {
        pObject->GetAnimController()->TriggerAnimEvent(0x5B, 0, -1, 2.0f);
    }
    return g_nDefaultCallbackResult;
}
