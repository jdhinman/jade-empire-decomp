// Function: je_game_004c2a60
// Address:  0x004c2a60 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:10:54.711Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c2a60
/*
 * Notes:
 * CNWSCreature::TriggerDefaultAction is a __thiscall convenience wrapper (BioWare Aurora game logic subsystem, VA 0x004c2a60, 17 bytes), invoked from UI code (0x0044bf40), that dispatches a fixed action request to QueueAction (0x004be030) with default parameters.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to the target CNWSCreature/entity instance, forwarded untouched to 0x004be030.
 * - No stack arguments; void return (or pass-through EAX).
 * 
 * Algorithm & Side Effects:
 * Pushes four constant arguments in right-to-left order and invokes QueueAction (0x004be030):
 * - arg1 = 22 (0x16): action/animation type identifier.
 * - arg2 = 0: secondary parameter / subtype.
 * - arg3 = -1 (0xffffffff): sentinel target/object ID (no explicit target).
 * - arg4 = 2.0f (IEEE-754 bit pattern 0x40000000): duration or timeout in seconds.
 * All side effects (SEH-protected action queueing and state transitions) occur inside 0x004be030, which cleans up the 16 bytes of stack arguments via callee-popped __thiscall return.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, the float literal 2.0f is pushed directly as a 32-bit immediate (`push 40000000h`), while -1, 0, and 0x16 use compact 2-byte sign-extended `push imm8` encodings, yielding an exact 6-instruction / 17-byte sequence with zero stack frame overhead.
 */

class CNWSCreature {
public:
    void QueueAction(int nActionType, int nSubType, int nTargetId, float fDuration);
    void TriggerDefaultAction();
};

void CNWSCreature::TriggerDefaultAction() {
    QueueAction(22, 0, -1, 2.0f);
}
