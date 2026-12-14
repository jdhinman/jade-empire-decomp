// Function: je_game_004b8840
// Address:  0x004b8840 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:57.602Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8840
/*
 * Notes:
 * Role & Subsystem:
 * Creature state classification predicate (CGameCreature::IsSpecialState) in the BioWare Aurora game logic subsystem (BioWare_GameLogic.cpp). Queries the creature's state info struct via virtual slot 31 (vtable offset +0x7c) and returns 1 if the state enum at offset +0x08 equals 5 or falls outside the normal [0, 8] range, else returns 0.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the polymorphic CGameCreature instance.
 *   - Vtable slot 31 (offset +0x7c): Virtual accessor GetActorState() returning SActorStateInfo*.
 * - SActorStateInfo:
 *   - Offset +0x08 (m_nStateType): Signed 32-bit state enum/type code.
 * 
 * Algorithm & Side Effects:
 * Initializes local bResult to 0, invokes this->GetActorState() through vtable offset +0x7c, and reads m_nStateType from [result + 0x08]. If m_nStateType == 5, < 0, or > 8, sets bResult = 1. Returns bResult in EAX (1 for special/out-of-range states, 0 for normal states 0..4 and 6..8).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) allocates bResult to callee-saved ESI and initializes it with xor esi,esi prior to call DWORD PTR [eax+0x7c]. It evaluates the three short-circuit conditions sequentially (cmp eax,5 / je; test eax,eax / jl; cmp eax,8 / jle), duplicating the pop esi / ret epilogue for both the true (mov eax,1) and false (mov eax,esi) return paths.
 */

struct SActorStateInfo {
    unsigned int m_nReserved00;
    unsigned int m_nReserved04;
    int m_nStateType;
};

class CGameCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual SActorStateInfo* GetActorState();

    int IsSpecialState();
};

int CGameCreature::IsSpecialState() {
    int bResult = 0;
    int nState = GetActorState()->m_nStateType;
    if (nState == 5 || nState < 0 || nState > 8) {
        bResult = 1;
    }
    return bResult;
}
