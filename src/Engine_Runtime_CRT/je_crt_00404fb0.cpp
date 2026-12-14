// Function: je_crt_00404fb0
// Address:  0x00404fb0 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:33:06.892Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00404fb0
/*
 * Notes:
 * Checks whether a creature or combat entity's truncated current health ratio is below the 30% low-health threshold.
 * 
 * Parameters & Struct Layout:
 * - this (CGameCreature* in ECX): float m_fCurrentHealth at offset +0x470.
 * - Virtual method at vtable +0xe0 (slot 56): virtual uint32_t GetMaxHealth().
 * - Return value (int): 1 if (float)(int)m_fCurrentHealth / (float)GetMaxHealth() < 0.3f, else 0.
 * 
 * Algorithm & Side Effects:
 * - Truncates m_fCurrentHealth to a 32-bit signed integer and converts back to float.
 * - Calls virtual GetMaxHealth() and converts the unsigned 32-bit result to float.
 * - Divides the truncated current health by maximum health and compares strictly less than 0.3f, returning 1 when below threshold and 0 otherwise.
 * 
 * Compiler Codegen:
 * - Under MSVC 7.1 (/O2 /G7), the (int) float truncation is inlined directly using fnstcw / or ah, 0xc / fldcw / fistp / fldcw rather than calling __ftol2, while the unsigned int conversion uses the standard test/fild/jge/fadd 2^32 guard followed by fdivr and fcomp 0.3f.
 */

#include "je_common.h"

class CGameCreature {
public:
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6C() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0; virtual void V8C() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9C() = 0;
    virtual void VA0() = 0; virtual void VA4() = 0; virtual void VA8() = 0; virtual void VAC() = 0;
    virtual void VB0() = 0; virtual void VB4() = 0; virtual void VB8() = 0; virtual void VBC() = 0;
    virtual void VC0() = 0; virtual void VC4() = 0; virtual void VC8() = 0; virtual void VCC() = 0;
    virtual void VD0() = 0; virtual void VD4() = 0; virtual void VD8() = 0; virtual void VDC() = 0;
    virtual uint32_t GetMaxHealth() = 0;

    unsigned char m_pad04[0x46c];
    float m_fCurrentHealth;

    int IsHealthLow();
};

int CGameCreature::IsHealthLow() {
    float fCur = (float)(int)m_fCurrentHealth;
    float fMax = (float)GetMaxHealth();
    if (fCur / fMax < 0.3f) {
        return 1;
    }
    return 0;
}
