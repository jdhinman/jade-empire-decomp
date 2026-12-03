// Function: je_game_004e8c80
// Address:  0x004e8c80 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:38:24.652Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8c80
/*
 * Notes:
 * Purpose: dispatch on a BioWare GameLogic integer code (range 0x106D..0x1074, i.e. 4205..4212) and zero exactly one field of a game-logic object. The argument is an opcode/state id; out-of-range values (including unsigned underflow) are no-ops. this is a BioWare Odyssey/Aurora-style object with fields at +0x10..+0x28 (seven dwords). Cases 0x106D and 0x1070 both clear +0x1C, so two opcodes alias the same slot.
 * 
 * Inputs/outputs: __thiscall member, this in ECX, one int on stack (arg0), returns void (no eax assignment; caller ignores). Stack cleaned by callee (ret 0x4). Frameless leaf: no EBP, no locals, no CRT.
 * 
 * Invariants/edge cases: only the seven listed codes touch state; everything else (including negative as unsigned) leaves the object unchanged. No side effects beyond a single dword store of 0. Re-entrant/idempotent: calling twice with same code is harmless.
 * 
 * Compiler quirks: MSVC 7.1 lowers the switch to a jump table of 8 entries indexed by (arg0-0x106D); each case body returns directly so each ends in ret 0x4 (no shared epilogue, no jmp to epilogue). Case blocks are emitted in source order; the source order here (0x1074,0x1073,0x106D,0x1070,0x106F,0x1071,0x106E,0x1072) reproduces the target's block layout (0x24,0x20,0x1c,0x10,0x18,0x14,0x28). /G7 fallback is byte-identical. Do NOT write __thiscall keyword (C4234); a non-static member function uses __thiscall automatically. Fields modeled as a struct with 4-int pad so offsets 0x10..0x28 land correctly.
 * 
 * Modding relevance: this is a reset/clear dispatcher used by six callers in BioWare_GameLogic (je_game_00412ab0, 0041c000, 0041eed0, 0041f9e0, 00422ae0, 00422f20) to wipe individual state slots of a game-logic object. A mod that hooks these callers or this function can intercept state clears; because the mapping is a dense jump table, adding a new code requires recompiling (cannot be data-driven). Safe to call with arbitrary ints (no crash).
 */

#include "je_common.h"

class C {
public:
    int pad0[4];
    int f10, f14, f18, f1c, f20, f24, f28;
    void je_game_004e8c80(int arg0);
};

void C::je_game_004e8c80(int arg0) {
    switch (arg0) {
        case 0x1074: f24 = 0; return;
        case 0x1073: f20 = 0; return;
        case 0x106D: f1c = 0; return;
        case 0x1070: f1c = 0; return;
        case 0x106F: f10 = 0; return;
        case 0x1071: f18 = 0; return;
        case 0x106E: f14 = 0; return;
        case 0x1072: f28 = 0; return;
    }
}
