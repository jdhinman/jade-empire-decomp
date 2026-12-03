// Function: je_game_0041f280
// Address:  0x0041f280 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:53:59.005Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f280
/*
 * Notes:
 * Activates a Jade Empire combat stance/camera controller mode: records stanceMode (+0x44), resets the default tracking arc (+0x40) to 90.0 degrees (0x42B40000), queries m_pTargetActor->CanTransitionStance() (vtable +0x180), triggers SetCombatAnimState(0, 3) (vtable +0x8C) when allowed, and marks m_bModeActive (+0x50) = 1. Note that m_pTargetActor (+0x38) is dereferenced without a null check and the second stack parameter is unused.
 */

#include "je_common.h"

struct BioCreatureActor {
    virtual void vfn0();  virtual void vfn1();  virtual void vfn2();  virtual void vfn3();
    virtual void vfn4();  virtual void vfn5();  virtual void vfn6();  virtual void vfn7();
    virtual void vfn8();  virtual void vfn9();  virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn30(); virtual void vfn31();
    virtual void vfn32(); virtual void vfn33(); virtual void vfn34();
    virtual void SetCombatAnimState(int channel, int state);
    virtual void vfn36(); virtual void vfn37(); virtual void vfn38(); virtual void vfn39();
    virtual void vfn40(); virtual void vfn41(); virtual void vfn42(); virtual void vfn43();
    virtual void vfn44(); virtual void vfn45(); virtual void vfn46(); virtual void vfn47();
    virtual void vfn48(); virtual void vfn49(); virtual void vfn50(); virtual void vfn51();
    virtual void vfn52(); virtual void vfn53(); virtual void vfn54(); virtual void vfn55();
    virtual void vfn56(); virtual void vfn57(); virtual void vfn58(); virtual void vfn59();
    virtual void vfn60(); virtual void vfn61(); virtual void vfn62(); virtual void vfn63();
    virtual void vfn64(); virtual void vfn65(); virtual void vfn66(); virtual void vfn67();
    virtual void vfn68(); virtual void vfn69(); virtual void vfn70(); virtual void vfn71();
    virtual void vfn72(); virtual void vfn73(); virtual void vfn74(); virtual void vfn75();
    virtual void vfn76(); virtual void vfn77(); virtual void vfn78(); virtual void vfn79();
    virtual void vfn80(); virtual void vfn81(); virtual void vfn82(); virtual void vfn83();
    virtual void vfn84(); virtual void vfn85(); virtual void vfn86(); virtual void vfn87();
    virtual void vfn88(); virtual void vfn89(); virtual void vfn90(); virtual void vfn91();
    virtual void vfn92(); virtual void vfn93(); virtual void vfn94(); virtual void vfn95();
    virtual int CanTransitionStance();
};

struct BioCombatCameraMode {
    uint8_t pad00[0x38];
    BioCreatureActor* targetActor;
    uint32_t reserved3C;
    float arcDegrees;
    int stanceMode;
    uint32_t pad48;
    uint32_t pad4C;
    int modeActive;

    void sub_0041f280(int mode, int unusedParam);
};

void BioCombatCameraMode::sub_0041f280(int mode, int unusedParam) {
    (void)unusedParam;
    stanceMode = mode;
    arcDegrees = 90.0f;
    if (targetActor->CanTransitionStance()) {
        targetActor->SetCombatAnimState(0, 3);
    }
    modeActive = 1;
}
