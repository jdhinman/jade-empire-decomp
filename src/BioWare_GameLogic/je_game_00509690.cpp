// Function: je_game_00509690
// Address:  0x00509690 (586 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:06:51.606Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509690
/*
 * Notes:
 * BioWare_GameLogic.cpp __stdcall creature resurrection/revive script handler (VA 0x00509690, 586 bytes, ret 0xc, 3 stack args). Purpose: Validates the ScriptParams pointer (arg2) and queries the ScriptContext (arg1) vtable slot +0x18 for the target Creature instance; if either is null, returns the global script status code immediately. Otherwise restores inactive creature state via vtable +0x94/+0xac, resets combat/temporary state (je_game_004b6d20, je_game_004b6d40), zeroes Creature::m_nField74C (+0x74c), and resets embedded SubObject678 (+0x678, je_crt_0058b7a0). If params->GetFlag(0) (je_game_0050f860) is non-zero, clears the effect list at Creature+0x550 (je_crt_004fcbe0). Reads unsigned max health from vtable +0xe0 into a uint32_t local and restores current health via SetHealth((float)maxHealth, 0) (je_crt_004c8da0), which triggers MSVC 2003 x87 fild + negative-sign 2^32 adjustment while scheduling push 0x0 between fild and jge. Struct offsets & animation logic: If Creature::m_nStateFlag (+0x588) is non-zero, resets ActionQueue at Creature+0x358 with (0, -1) (je_ui_0043fa80); otherwise queries ModelController (vtable +0xcc) -> AnimChannel 0xff (vtable +0x0c) -> GetCurrentAnimInfo (vtable +0x3c) into five stack outputs and uses MSVC /Oi inline strcmp (9-byte repz cmpsb) to check for an 8-character death-loop animation name: matching plays animation 0x104 (speed 1.0f, flags 0x40), otherwise 0x139 (speed 1.0f, flags 0). Finally resumes (vtable +0x12c) and sets playback rate 1.0f (vtable +0x114) on animation channels 0xff and, if present, 0xfe. ABI/codegen notes: Combining both guard checks into a single `if (params == 0 || context->GetCreature() == 0) return ...` prevents MSVC 7.1 from shrink-wrapping `push esi` past the first branch (keeping `push esi; push edi` unified in the prologue while shrink-wrapping `push ebx`), and dead parameter slots (+0x08/+0x0c) are coalesced with the x87 conversion temp and two of the five GetCurrentAnimInfo output locals, leaving a 0xc local frame.
 */

#include "je_common.h"
#include <string.h>

struct AnimChannel {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual int32_t GetCurrentAnimInfo(const char** outName, int32_t* out2, int32_t* out3, int32_t* out4, int32_t* out5);
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void vfn_e4();
    virtual void vfn_e8();
    virtual void vfn_ec();
    virtual void vfn_f0();
    virtual void vfn_f4();
    virtual void vfn_f8();
    virtual void vfn_fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void SetPlaybackRate(float rate);
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void ResumeChannel();
};

struct ModelController {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual AnimChannel* GetChannel(int32_t channelId);
};

struct ActionQueue {
    void Reset(int32_t a1, int32_t a2);
};

struct EffectList {
    void Clear(int32_t a1);
};

struct SubObject678 {
    int32_t m_nValue;
    void Reset(int32_t a1);
};

struct Creature {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual int32_t IsStateActive();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void RestoreState();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual ModelController* GetModel();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual uint32_t GetMaxHealth();

    uint8_t m_pad004[0x354];
    ActionQueue* m_pActionQueue;
    uint8_t m_pad35c[0x1f4];
    EffectList* m_pEffectList;
    uint8_t m_pad554[0x34];
    int32_t m_nStateFlag;
    uint8_t m_pad58c[0xec];
    SubObject678 m_subObj678;
    uint8_t m_pad67c[0xd0];
    int32_t m_nField74C;

    void ResetCombatState();
    void ClearTemporaryState();
    void SetHealth(float health, int32_t flag);
    void PlayAnimation(int32_t animId, float speed, int32_t flags, int32_t a4, int32_t a5);
};

struct ScriptContext {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual Creature* GetCreature();
};

struct ScriptParams {
    int32_t GetFlag(int32_t index);
};

extern int32_t g_nScriptReturnValue;

int32_t __stdcall sub_00509690(ScriptContext* context, ScriptParams* params, int32_t unusedParam) {
    if (params == 0 || context->GetCreature() == 0) {
        return g_nScriptReturnValue;
    }
    Creature* creature = context->GetCreature();
        if (creature->IsStateActive() == 0) {
            creature->RestoreState();
        }
        creature->ResetCombatState();
        creature->ClearTemporaryState();
        creature->m_nField74C = 0;
        creature->m_subObj678.Reset(0);
        if (params->GetFlag(0) != 0) {
            creature->m_pEffectList->Clear(0);
        }
        uint32_t maxHealth = creature->GetMaxHealth();
        creature->SetHealth((float)maxHealth, 0);
        if (creature->m_nStateFlag != 0) {
            creature->m_pActionQueue->Reset(0, -1);
        } else {
            const char* animName;
            int32_t out2;
            int32_t out3;
            int32_t out4;
            int32_t out5;
            if (creature->GetModel() != 0 &&
                creature->GetModel()->GetChannel(0xff) != 0 &&
                creature->GetModel()->GetChannel(0xff)->GetCurrentAnimInfo(&animName, &out2, &out3, &out4, &out5) != 0 &&
                strcmp(animName, "deadloop") == 0) {
                creature->PlayAnimation(0x104, 1.0f, 0x40, 0, 0);
            } else {
                creature->PlayAnimation(0x139, 1.0f, 0, 0, 0);
            }
        }
        if (creature->GetModel() != 0) {
            if (creature->GetModel()->GetChannel(0xff) != 0) {
                creature->GetModel()->GetChannel(0xff)->ResumeChannel();
                creature->GetModel()->GetChannel(0xff)->SetPlaybackRate(1.0f);
                if (creature->GetModel()->GetChannel(0xfe) != 0) {
                    creature->GetModel()->GetChannel(0xfe)->ResumeChannel();
                    creature->GetModel()->GetChannel(0xfe)->SetPlaybackRate(1.0f);
                }
            }
        }

    return g_nScriptReturnValue;
}
