// Function: je_game_0048e9f0
// Address:  0x0048e9f0 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:59:05.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e9f0
/*
 * Notes:
 * Function: CNWVirtualMachineCommands::ExecuteCommandGetIsEffectValid(int nCommandId, int nParameters)
 * Subsystem: NWScript Virtual Machine / Effect Engine Commands
 * 
 * Role: Implements the NWScript VM command that pops a CGameEffect engine structure from the script stack, evaluates whether the effect is valid based on its type, duration field, and 3-bit duration classification, pushes the boolean result (0 or 1), and frees the popped CGameEffect instance.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CNWVirtualMachineCommands.
 * - nCommandId, nParameters (int): Standard VM command dispatch arguments.
 * - Global g_pGameApp (0x0076c924) -> +0x9c (CVirtualMachine*).
 * - CGameEffect:
 *   - +0x08: unsigned short m_nType (compared against g_nEffectTypeInvalid at 0x006f4e78).
 *   - +0x0a: unsigned short m_nSubType (low 3 bits encode duration classification via GetDurationType() == m_nSubType & 7).
 *   - +0x24: int m_nDuration (non-zero required for validity).
 *   - Non-virtual destructor ~CGameEffect() (0x0050f7d0) and HasValidDurationState() (0x00479b10).
 * 
 * Algorithm & Side Effects:
 * 1. Pops engine structure type 0 (effect) into pEffect; returns -100 (0xffffff9c) on stack underflow.
 * 2. Initializes bValid = 1; clears to 0 if !pEffect, m_nType == g_nEffectTypeInvalid, or m_nDuration == 0.
 * 3. Checks pEffect->GetDurationType() against four valid global duration constants (0x006f5600, 0x006f560c, 0x006f5604, 0x006f5610); if none match and !pEffect->HasValidDurationState(), clears bValid to 0.
 * 4. Pushes bValid via StackPushInteger; returns -99 (0xffffff9d) on push failure.
 * 5. Deletes pEffect (invoking ~CGameEffect and operator delete if non-NULL) and returns 0.
 * 
 * Compiler Notes:
 * Declaring pEffect before pVM keeps the zero-initialization at [esp+4] before argument pushes, and calling pEffect->GetDurationType() inline across all four comparisons causes MSVC 7.1 to CSE it as mov ax, WORD PTR [ecx+0xa]; and ax, 0x7 rather than byte-narrowing to mov al; and eax, 7.
 */

extern const int g_nEffectTypeInvalid;
extern const unsigned short g_nDurationInstant;
extern const unsigned short g_nDurationPermanent;
extern const unsigned short g_nDurationEquipped;
extern const unsigned short g_nDurationInnate;

struct CGameEffect {
    unsigned char m_pad00[0x8];
    unsigned short m_nType;
    unsigned short m_nSubType;
    unsigned char m_pad0c[0x18];
    int m_nDuration;

    ~CGameEffect();
    unsigned short GetDurationType() const { return m_nSubType & 7; }
    int HasValidDurationState();
};

struct CVirtualMachine {
    int StackPopEngineStructure(int nStructType, void** ppStructure);
    int StackPushInteger(int nValue);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetIsEffectValid(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetIsEffectValid(int nCommandId, int nParameters) {
    CGameEffect* pEffect = 0;
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;

    if (!pVM->StackPopEngineStructure(0, (void**)&pEffect)) {
        return -100;
    }

    int bValid = 1;
    if (!pEffect || pEffect->m_nType == g_nEffectTypeInvalid || !pEffect->m_nDuration) {
        bValid = 0;
    }

    if (pEffect->GetDurationType() != g_nDurationInstant &&
        pEffect->GetDurationType() != g_nDurationPermanent &&
        pEffect->GetDurationType() != g_nDurationEquipped &&
        pEffect->GetDurationType() != g_nDurationInnate &&
        !pEffect->HasValidDurationState()) {
        bValid = 0;
    }

    if (!pVM->StackPushInteger(bValid)) {
        return -99;
    }

    delete pEffect;
    return 0;
}
