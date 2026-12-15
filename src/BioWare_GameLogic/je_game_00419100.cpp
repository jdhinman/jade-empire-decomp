// Function: je_game_00419100
// Address:  0x00419100 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:41:20.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419100
/*
 * Notes:
 * Function Role & Subsystem:
 * Scaled duration/rate accessor in BioWare_GameLogic.cpp (CAuroraCombatAction::GetScaledDuration) that queries a polymorphic stats sub-object and returns a mode-dependent fraction of its base float value.
 * 
 * Parameters & Data Structures:
 * - this (CAuroraCombatAction*, ecx):
 *   - +0x38: CAuroraCombatStats* m_pStats (polymorphic object with virtual float GetBaseDuration() at vtable index 22, offset +0x58).
 * - nScaleMode (unsigned char, [esp+0x04]): Byte selector controlling the scaling factor (0, 1, 2, or other).
 * 
 * Algorithm & Side Effects:
 * Read-only query switching on nScaleMode:
 * - case 0 (and default): returns 0.0f without dereferencing m_pStats.
 * - case 1: calls m_pStats->GetBaseDuration() and multiplies the result by 1.0f / 6.0f (0.16666667f).
 * - case 2: calls m_pStats->GetBaseDuration() and multiplies the result by 0.25f.
 * 
 * Edge Cases & Codegen Notes:
 * Returns 0.0f for mode 0 or any value >= 3 without invoking the virtual method. Compiled as __thiscall (ret 0x4) with /Oy; MSVC 7.1 lowers the 3-case switch on zero-extended byte into a cascading `sub eax, 0; je; sub eax, 1; je; sub eax, 1; jne` chain, performs x87 `fmul DWORD PTR` directly on ST(0) returned by the virtual call, and loads 0.0f from the float constant pool via `fld DWORD PTR`.
 */

class CAuroraCombatStats {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual float GetBaseDuration();
};

class CAuroraCombatAction {
public:
    unsigned char m_pad000[0x38];
    CAuroraCombatStats* m_pStats;

    float GetScaledDuration(unsigned char nScaleMode);
};

float CAuroraCombatAction::GetScaledDuration(unsigned char nScaleMode) {
    switch (nScaleMode) {
    case 0:
        return 0.0f;
    case 1:
        return m_pStats->GetBaseDuration() * (1.0f / 6.0f);
    case 2:
        return m_pStats->GetBaseDuration() * 0.25f;
    default:
        return 0.0f;
    }
}
