// Function: je_anim_004ec620
// Address:  0x004ec620 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:29:23.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ec620
/*
 * Notes:
 * Purpose: Restores an actor's three primary resource pools (Health, Chi, and Focus) to their maximum values after looking up the actor instance by object identifier via je_game_004e8220 (__stdcall). Vtable layout & callees: On a non-null ActorStats* pointer (esi), the function invokes three consecutive virtual getters returning unsigned 32-bit integers at vtable offsets +0xe0 (slot 56, GetMaxHealth), +0xe4 (slot 57, GetMaxChi), and +0xe8 (slot 58, GetMaxFocus). Each unsigned integer is widened to single-precision float and applied via __thiscall member setters: je_crt_004c8da0(float, int=0), je_crt_004bb980(float, int=0), and je_crt_004bbb00(float). ABI & codegen rationale: Both sub_004ec620 and LookupActor use __stdcall (ret 0x4), allowing MSVC 7.1 (/O2 /Oy) to reuse the dead incoming parameter slot [esp+0x8] as the 32-bit scratch slot for unsigned int-to-float fild + conditional fadd 2^32 conversion. Assigning each getter result to a uint32_t local prior to the setter call prevents MSVC from pushing the trailing 0 argument before the virtual call, reproducing the exact push 0x0 placement between fild and jge. Edge cases: Null lookup results short-circuit cleanly to epilogue (pop esi; ret 0x4); high-bit uint32_t values (>= 0x80000000) are handled accurately via the x87 sign-fixup fadd path.
 */

#include "je_common.h"

struct ActorStats {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual uint32_t GetMaxHealth();
    virtual uint32_t GetMaxChi();
    virtual uint32_t GetMaxFocus();

    void SetHealth(float value, int flag);
    void SetChi(float value, int flag);
    void SetFocus(float value);
};

extern ActorStats* __stdcall LookupActor(uint32_t objectId);

void __stdcall sub_004ec620(uint32_t objectId) {
    ActorStats* actor = LookupActor(objectId);
    if (actor != 0) {
        uint32_t maxHealth = actor->GetMaxHealth();
        actor->SetHealth(static_cast<float>(maxHealth), 0);
        uint32_t maxChi = actor->GetMaxChi();
        actor->SetChi(static_cast<float>(maxChi), 0);
        uint32_t maxFocus = actor->GetMaxFocus();
        actor->SetFocus(static_cast<float>(maxFocus));
    }
}
