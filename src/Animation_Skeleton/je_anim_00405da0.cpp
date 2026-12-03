// Function: je_anim_00405da0
// Address:  0x00405da0 (584 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:06:54.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00405da0
/*
 * Notes:
 * Purpose: Selects a creature locomotion animation ID and computes its scaled playback reference speed (*pfOutSpeed) based on current movement speed, combat-style state, and 8-way movement direction (nMoveDir 0..7), then resolves/dispatches the animation through AnimSystem::m_table.je_crt_00405020(nAnim, m_pCreature). Struct offsets: AnimationSkeleton+0x0 holds Creature*; Creature+0x454 is primary move speed, +0x458 alternate move speed, +0x45c flag selecting alternate speed when nonzero, +0x524 AppearanceInfo*; Creature vtable slots +0x28 (GetCombatController), +0x118 (IsInCombatStyle), and +0x11c (GetCombatStyleIndex). AppearanceInfo+0x44 is base walk speed, +0x48 jog speed, +0x4c run speed, and +0x60 final animation speed multiplier applied after dispatch. When IsInCombatStyle() is nonzero, StyleEntry (stride 0xbc, walk speed at +0x70) is fetched from g_pRulesSystem->m_pSub(+0xac)->m_pStyleTable(+0xc)->m_styles(+0x4c) using an unsigned bounds-checked array lookup. ABI & codegen notes: MSVC .NET 2003 __thiscall with 3 stack args (ret 0xc; second arg unused; dead third arg slot [esp+0x24] reused for fBaseSpeed). Capturing StyleArray* before calling GetCombatStyleIndex() forces edi reuse and spills this to [esp+0x14] (sub esp, 0x8), matching register allocation and /G7 shift-add stride indexing (47*4=0xbc). Using extern g_fSprintMult (1.5f) with literal 0.83333f prevents compile-time constant folding of 1.5f*0.83333f, and double literal 0.0 in the walk fallback matches fcomp QWORD PTR. Edge cases: Non-positive fSpeed or nMoveDir > 7 falls back to idle anim 8 with *pfOutSpeed = 0.0f; out-of-range combat style index returns null StyleEntry* before dereferencing +0x70.
 */

#include "je_common.h"

struct StyleEntry {
    uint8_t pad00[0x70];
    float m_fWalkSpeed;
    uint8_t pad74[0xbc - 0x74];
};

struct StyleArray {
    StyleEntry* m_pData;
    uint32_t m_nCount;
    StyleEntry* GetElement(uint32_t idx) {
        if (idx < m_nCount) {
            return &m_pData[idx];
        }
        return 0;
    }
};

struct StyleTable {
    uint8_t pad00[0x4c];
    StyleArray m_styles;
};

struct RulesSub {
    uint8_t pad00[0x0c];
    StyleTable* m_pStyleTable;
};

struct RulesSystem {
    uint8_t pad00[0xac];
    RulesSub* m_pSub;
};

struct CombatController {
    float je_game_004e80d0();
};

struct AppearanceInfo {
    uint8_t pad00[0x44];
    float m_fWalkSpeed;
    float m_fJogSpeed;
    float m_fRunSpeed;
    uint8_t pad50[0x10];
    float m_fSpeedScale;
};

struct Creature {
    virtual void vp00(); virtual void vp01(); virtual void vp02(); virtual void vp03(); virtual void vp04();
    virtual void vp05(); virtual void vp06(); virtual void vp07(); virtual void vp08(); virtual void vp09();
    virtual CombatController* GetCombatController();
    virtual void vp11(); virtual void vp12(); virtual void vp13(); virtual void vp14(); virtual void vp15();
    virtual void vp16(); virtual void vp17(); virtual void vp18(); virtual void vp19(); virtual void vp20();
    virtual void vp21(); virtual void vp22(); virtual void vp23(); virtual void vp24(); virtual void vp25();
    virtual void vp26(); virtual void vp27(); virtual void vp28(); virtual void vp29(); virtual void vp30();
    virtual void vp31(); virtual void vp32(); virtual void vp33(); virtual void vp34(); virtual void vp35();
    virtual void vp36(); virtual void vp37(); virtual void vp38(); virtual void vp39(); virtual void vp40();
    virtual void vp41(); virtual void vp42(); virtual void vp43(); virtual void vp44(); virtual void vp45();
    virtual void vp46(); virtual void vp47(); virtual void vp48(); virtual void vp49(); virtual void vp50();
    virtual void vp51(); virtual void vp52(); virtual void vp53(); virtual void vp54(); virtual void vp55();
    virtual void vp56(); virtual void vp57(); virtual void vp58(); virtual void vp59(); virtual void vp60();
    virtual void vp61(); virtual void vp62(); virtual void vp63(); virtual void vp64(); virtual void vp65();
    virtual void vp66(); virtual void vp67(); virtual void vp68(); virtual void vp69();
    virtual int IsInCombatStyle();
    virtual uint32_t GetCombatStyleIndex();

    uint8_t pad04[0x450];
    float m_fMoveSpeed;
    float m_fAltMoveSpeed;
    int m_bUseAltSpeed;
    uint8_t pad460[0xc4];
    AppearanceInfo* m_pAppearance;
};

struct AnimTable {
    int je_crt_00405020(int animId, Creature* pCreature);
};

struct AnimSystem {
    uint8_t pad00[0x18];
    AnimTable m_table;
};

extern float g_fLastMoveSpeed;
extern float g_fSprintMult;
extern RulesSystem* g_pRulesSystem;
extern AnimSystem* g_pAnimSystem;

struct AnimationSkeleton {
    Creature* m_pCreature;
    int sub_00405da0(uint32_t nMoveDir, int nUnused, float* pfOutSpeed);
};

int AnimationSkeleton::sub_00405da0(uint32_t nMoveDir, int nUnused, float* pfOutSpeed) {
    *pfOutSpeed = 0.0f;
    AppearanceInfo* pApp = m_pCreature->m_pAppearance;
    float fSpeed;
    if (m_pCreature->m_bUseAltSpeed == 0) {
        fSpeed = m_pCreature->m_fMoveSpeed;
    } else {
        fSpeed = m_pCreature->m_fAltMoveSpeed;
    }
    g_fLastMoveSpeed = fSpeed;

    float fBaseSpeed = pApp->m_fWalkSpeed;
    int bInCombat = m_pCreature->IsInCombatStyle();
    if (bInCombat) {
        StyleArray* pStyles = &g_pRulesSystem->m_pSub->m_pStyleTable->m_styles;
        StyleEntry* pStyle = pStyles->GetElement(m_pCreature->GetCombatStyleIndex());
        fBaseSpeed = pStyle->m_fWalkSpeed;
    }

    int nAnim;
    if (fSpeed <= 0.0f) {
        nAnim = 8;
        *pfOutSpeed = 0.0f;
    } else {
        switch (nMoveDir) {
        case 0:
            if (bInCombat &&
                (m_pCreature->GetCombatController() == 0 ||
                 m_pCreature->GetCombatController()->je_game_004e80d0() == 0.0f ||
                 fSpeed < pApp->m_fJogSpeed * 0.83333f)) {
                nAnim = 2;
                *pfOutSpeed = fBaseSpeed;
            } else if (fSpeed >= pApp->m_fRunSpeed * 0.83333f) {
                if (fSpeed >= g_fSprintMult * pApp->m_fRunSpeed * 0.83333f) {
                    nAnim = 0x10e;
                    *pfOutSpeed = pApp->m_fRunSpeed * 2.0f;
                } else {
                    nAnim = 4;
                    *pfOutSpeed = pApp->m_fRunSpeed;
                }
            } else if (fSpeed >= pApp->m_fJogSpeed * 0.83333f) {
                nAnim = 0x1c;
                *pfOutSpeed = pApp->m_fJogSpeed;
            } else if (fSpeed > 0.0) {
                nAnim = 0;
                *pfOutSpeed = fBaseSpeed;
            } else {
                nAnim = 8;
                *pfOutSpeed = 0.0f;
            }
            break;
        case 1:
            nAnim = 0xdd;
            *pfOutSpeed = fBaseSpeed;
            break;
        case 2:
            nAnim = 0xde;
            *pfOutSpeed = fBaseSpeed;
            break;
        case 3:
            nAnim = 0x10;
            *pfOutSpeed = fBaseSpeed;
            break;
        case 4:
            nAnim = 0xdf;
            *pfOutSpeed = fBaseSpeed;
            break;
        case 5:
            nAnim = 0xe0;
            *pfOutSpeed = fBaseSpeed;
            break;
        case 6:
            nAnim = 0x14;
            *pfOutSpeed = fBaseSpeed;
            break;
        case 7:
            nAnim = 0x18;
            *pfOutSpeed = fBaseSpeed;
            break;
        default:
            nAnim = 8;
            *pfOutSpeed = 0.0f;
            break;
        }
    }

    int nResult = g_pAnimSystem->m_table.je_crt_00405020(nAnim, m_pCreature);
    *pfOutSpeed *= pApp->m_fSpeedScale;
    return nResult;
}
