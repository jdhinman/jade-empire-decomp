// Function: je_game_0068be10
// Address:  0x0068be10 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:50.142Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068be10
/*
 * Notes:
 * BioWare Aurora Engine minigame derived node constructor `CMinigameSubNode::CMinigameSubNode()` (22 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Constructs a derived minigame entity/behavior node by invoking the base constructor `CMinigameBaseNode::CMinigameBaseNode()` (`0x0068A1D0`), installing the derived vtable pointer (`0x00713880`), and zero-initializing its byte flag at offset `+0x24`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): Newly allocated `CMinigameSubNode*` instance, preserved in `esi` and returned in `eax`.
 *   - `+0x00`: Virtual table pointer set to `CMinigameSubNode::vftable` (`0x00713880`).
 *   - `+0x24`: `unsigned char m_bInitialized` — derived state flag initialized to `0`.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls base constructor `0x0068A1D0`.
 * 3. Overwrites `[esi]` with the derived vtable address, clears `BYTE PTR [esi+0x24]` to `0`, returns `esi` in `eax`, and restores `esi`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a standard 8-instruction derived constructor matching every opcode and register.
 */

class CMinigameBaseNode
{
public:
    unsigned char m_pad04[0x20];
    CMinigameBaseNode();
    virtual void VFunc00();
};
class CMinigameSubNode : public CMinigameBaseNode
{
public:
    unsigned char m_bInitialized;
    CMinigameSubNode();
};
CMinigameSubNode::CMinigameSubNode()
    : CMinigameBaseNode()
{
    m_bInitialized = 0;
}
