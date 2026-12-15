// Function: je_game_004b8200
// Address:  0x004b8200 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:05:46.538Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8200
/*
 * Notes:
 * CNWSCreature::HasEffect is a thin __thiscall forwarding method on the creature/game-object class (BioWare Aurora game logic subsystem, VA 0x004b8200, 11 bytes) that delegates effect-presence queries to an embedded CEffectList member subobject located at byte offset +0x678.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CNWSCreature (or owning game entity) containing an embedded CEffectList subobject at offset +0x678.
 * - nEffectType (stack +0x4): primary effect category/type identifier (e.g. 1 at animation/state query call sites).
 * - nSubType (stack +0x8): secondary effect subtype or mask identifier (e.g. 5 at animation/state query call sites).
 * - Return (EAX): non-zero (1) if a matching entry exists in the effect list, 0 otherwise.
 * 
 * Algorithm & Side Effects:
 * Adjusts the implicit this pointer by +0x678 to address m_EffectList and immediately tail-jumps to CEffectList::HasEffect (0x0058b930), which performs an index lookup (0x0058b630) and returns (index != -1). No state is mutated; stack cleanup (ret 8) is performed directly by the callee.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, because caller and callee share the exact same __thiscall two-dword stack parameter layout, the compiler eliminates the stack frame entirely and emits a pure two-instruction tail call (`add ecx, 0x678; jmp rel32`).
 */

class CEffectList {
public:
    int HasEffect(int nEffectType, int nSubType);
};

class CNWSCreature {
public:
    unsigned char m_pad000[0x678];
    CEffectList m_EffectList;

    int HasEffect(int nEffectType, int nSubType);
};

int CNWSCreature::HasEffect(int nEffectType, int nSubType) {
    return m_EffectList.HasEffect(nEffectType, nSubType);
}
