// Function: je_crt_004ffc20
// Address:  0x004ffc20 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:52.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffc20
/*
 * Notes:
 * Subsystem & Role:
 * Combat controller action dispatcher CCombatController::TriggerAction. Checks whether the controller's owner pointer at offset +0x40 is non-null; if present, invokes virtual slot 115 (vtable offset +0x1CC) on the owner and returns 1, otherwise returns 0.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CCombatController* with CCombatOwner* m_pOwner at +0x40.
 * - CCombatOwner vtable +0x1CC (slot 115): virtual void OnTriggerAction().
 * 
 * Algorithm & Side Effects:
 * 1. Compares m_pOwner (+0x40) against NULL; returns 0 immediately if NULL.
 * 2. Loads m_pOwner into ECX, calls virtual OnTriggerAction() via [eax+0x1CC], and returns 1.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 9-instruction zero-frame null-checked virtual dispatch with return 1.
 */

class CCombatOwner {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114();
    virtual void OnTriggerAction();
};

class CCombatController {
public:
    unsigned char m_pad00[0x40];
    CCombatOwner* m_pOwner;

    int TriggerAction();
};

int CCombatController::TriggerAction() {
    if (m_pOwner == 0) {
        return 0;
    }
    m_pOwner->OnTriggerAction();
    return 1;
}
