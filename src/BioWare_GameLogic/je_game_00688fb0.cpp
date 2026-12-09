// Function: je_game_00688fb0
// Address:  0x00688fb0 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:11:32.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688fb0
/*
 * Notes:
 * Updates a damageable prop's visual damage animation state (BioWare_GameLogic.cpp) based on the current-to-maximum damage percentage quantized into 25% tiers.
 * 
 * Parameters and Struct Layout (CDamageableProp, __thiscall, ECX = this):
 * - +0x10: CAuroraModel* m_pModel (vtable slot +0x18: PlayAnimation(const char* szAnim, float fSpeed, int nLoop, int nFlags, float fBlend, int nUnknown)).
 * - +0x30: int m_nCurrentValue (damage/progress numerator).
 * - +0x34: int m_nMaxValue (denominator).
 * - +0xcc: int m_nDamageState (cached damage animation tier).
 * 
 * Algorithm and Side Effects:
 * - Initializes a 9-byte stack buffer char szAnim[9] = "damage0 " (protected by a /GS stack security cookie) and computes nDamageLevel = (int)(((float)m_nCurrentValue / (float)m_nMaxValue) * 100.0f) / 25.
 * - If nDamageLevel differs from m_nDamageState:
 *   - When nDamageLevel == 0, copies "pause" into szAnim via strcpy.
 *   - Otherwise, patches szAnim[7] = (char)(nDamageLevel + '0') to produce "damage01".."damage04".
 *   - Calls m_pModel->PlayAnimation(0, 1.0f, 0, 0, -1.0f, 0) to clear the current animation, followed by m_pModel->PlayAnimation(szAnim, 1.0f, 0, 0, -1.0f, 0).
 *   - Stores m_nDamageState = nDamageLevel.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2 /G7 /GS /Oi), the float-to-int cast expands inline via fnstcw / or ah, 0xc / fldcw / fistp / fldcw, signed division by 25 lowers to magic multiplier 0x51eb851f with sar edx, 3, and strcpy("pause") plus the 9-byte initializer lower to inline dword/word/byte copies.
 */

#include <string.h>

struct CAuroraModel {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int nLoop, int nFlags, float fBlend, int nUnknown);
};

struct CDamageableProp {
    unsigned char m_pad00[0x10];
    CAuroraModel* m_pModel;       // +0x10
    unsigned char m_pad14[0x1c];
    int m_nCurrentValue;          // +0x30
    int m_nMaxValue;              // +0x34
    unsigned char m_pad38[0x94];
    int m_nDamageState;           // +0xcc

    void UpdateDamageAnimation();
};

void CDamageableProp::UpdateDamageAnimation()
{
    char szAnim[9] = "damage0 ";
    int nDamageLevel = (int)(((float)m_nCurrentValue / (float)m_nMaxValue) * 100.0f) / 25;
    if (nDamageLevel != m_nDamageState) {
        if (nDamageLevel == 0) {
            strcpy(szAnim, "pause");
        } else {
            szAnim[7] = (char)(nDamageLevel + '0');
        }
        m_pModel->PlayAnimation(0, 1.0f, 0, 0, -1.0f, 0);
        m_pModel->PlayAnimation(szAnim, 1.0f, 0, 0, -1.0f, 0);
        m_nDamageState = nDamageLevel;
    }
}
