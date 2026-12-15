// Function: je_game_004b82b0
// Address:  0x004b82b0 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:01:29.255Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b82b0
/*
 * Notes:
 * Role: CGameObject::ProcessAndNotify(int32_t nParam1, int32_t nParam2, int32_t bSuppressNotify) in BioWare_GameLogic.cpp (VA 0x004b82b0, 133 B). Optionally dispatches a feedback notification for the object (strref 0xA331, category 3) and then delegates to the object's result/effect list via vtable +0x78.
 * 
 * ABI & Struct Layout (`this` in ECX, __thiscall, 3 stack args, `ret 0xc`, SEH frame):
 * - CGameObject vtable +0x28 (slot 10): IsFeedbackEnabled(), returns non-zero when notifications are active.
 * - CGameObject vtable +0x78 (slot 30): 0-arg getter GetResultList(), returning a CScriptResultList* receiver for 0x004e2370.
 * - CFeedbackNotifier (4-byte polymorphic stack object, vtable 0x006e2878, inline virtual destructor): NotifyFeedback(void* pObject, int32_t nCategory, int32_t nStrRef) at 0x0051a1c0.
 * - CScriptResultList::RemoveAll(int32_t nParam1, int32_t nParam2, int32_t bFlag) at 0x004e2370 (`ret 0xc`, 3 stack arguments).
 * 
 * Algorithm & Codegen:
 * If IsFeedbackEnabled() && !bSuppressNotify, constructs a stack CFeedbackNotifier (reusing bSuppressNotify's slot [esp+0x1c] under SEH state 0), calls NotifyFeedback(this, 3, 0xa331), and runs its inline destructor. Then evaluates GetResultList()->RemoveAll(nParam1, nParam2, 0), pushing all 3 arguments before the 0-arg virtual getter so MSVC 7.1 loads nParam2 into ECX, nParam1 into EDX, and the vtable into EAX.
 */

#include "je_common.h"

struct CScriptResultList {
    int32_t RemoveAll(int32_t nParam1, int32_t nParam2, int32_t bFlag);
};

struct CFeedbackNotifier {
    virtual ~CFeedbackNotifier() {}
    void NotifyFeedback(void* pObject, int32_t nCategory, int32_t nStrRef);
};

struct CGameObject {
    virtual void Destruct();
    virtual void SetId();
    virtual void ResetUpdateTimes();
    virtual void AsGameObject();
    virtual void AsArea();
    virtual void AsModule();
    virtual void AsCreature();
    virtual void AsItem();
    virtual void AsTrigger();
    virtual void AsProjectile();
    virtual int32_t IsFeedbackEnabled();
    virtual void AsPlaceable();
    virtual void AsDoor();
    virtual void AsAreaOfEffect();
    virtual void AsWaypoint();
    virtual void AsEncounter();
    virtual void AsStore();
    virtual void AsSoundObject();
    virtual void AsCamera();
    virtual void AsLight();
    virtual void AsEmitter();
    virtual void AsTriggerVolume();
    virtual void AsStaticMesh();
    virtual void AsDynamicObject();
    virtual void AsInteractiveObject();
    virtual void AsCombatObject();
    virtual void AsDialogueObject();
    virtual void AsScriptObject();
    virtual void AsEffectObject();
    virtual void AsAudioObject();
    virtual CScriptResultList* GetResultList();

    int32_t ProcessAndNotify(int32_t nParam1, int32_t nParam2, int32_t bSuppressNotify);
};

int32_t CGameObject::ProcessAndNotify(int32_t nParam1, int32_t nParam2, int32_t bSuppressNotify) {
    if (IsFeedbackEnabled() && !bSuppressNotify) {
        CFeedbackNotifier notifier;
        notifier.NotifyFeedback(this, 3, 0xa331);
    }
    return GetResultList()->RemoveAll(nParam1, nParam2, 0);
}
