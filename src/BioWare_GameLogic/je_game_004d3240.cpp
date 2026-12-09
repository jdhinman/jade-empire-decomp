// Function: je_game_004d3240
// Address:  0x004d3240 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:50:20.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d3240
/*
 * Notes:
 * Role / Subsystem:
 * `CSWSCreature::AIActionSplitCompound` is a creature AI action handler (invoked from the action dispatcher at `0x004DF450`) that decomposes a compound action node into two sequential sub-actions (`0x1F` followed by `0x1E`, pushed to the front of the queue so `0x1E` executes first and `0x1F` second) and marks the parent action complete.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CSWSCreature` (`GetActionController()` at vtable `+0x7C`).
 * - `pNode` (`[esp+0x4]`, `ret 0x4`): pointer to `CNWSObjectActionNode` containing four typed action parameters at `+0x34` (`m_nParam0`, type 3), `+0x38` (`m_nParam1`, type 1), `+0x3C` (`m_nParam2`, type 2), and `+0x40` (`m_nParam3`, type 1).
 * - `CAIActionController::AddActionToFront` (`0x004DA670`): 26-argument `__thiscall` accepting `(nActionId, nGroupId, 12 x (nParamType, void* pParam))`.
 * - Global `g_nActionCompleteStatus` (`0x006F15CC`, value `2`): completion return code.
 * 
 * Algorithm & Edge Cases:
 * Copies the four scalar parameters from `pNode` onto the stack, checks `GetActionController() != NULL` before enqueueing action `0x1F` with group `0xFFFF` and the four `(type, &param)` pairs (followed by 8 zero pairs), then re-checks `GetActionController() != NULL` before enqueueing action `0x1E` identically. Returns `g_nActionCompleteStatus`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` allocates only a `0xC`-byte frame for `nParam0..nParam2` and reuses the dead `pNode` parameter slot (`[esp+0x14]`) for address-taken `nParam3`, passing all 26 arguments cleanly for an exact 96/96 instruction match with zero stack delta.
 */

#include "je_common.h"

struct CNWSObjectActionNode {
    uint8_t m_pad00[0x34];
    uint32_t m_nParam0;
    uint32_t m_nParam1;
    uint32_t m_nParam2;
    uint32_t m_nParam3;
};

struct CAIActionController {
    void AddActionToFront(
        uint32_t nActionId,
        uint16_t nGroupId,
        uint32_t nType0, void* pVal0,
        uint32_t nType1, void* pVal1,
        uint32_t nType2, void* pVal2,
        uint32_t nType3, void* pVal3,
        uint32_t nType4, void* pVal4,
        uint32_t nType5, void* pVal5,
        uint32_t nType6, void* pVal6,
        uint32_t nType7, void* pVal7,
        uint32_t nType8, void* pVal8,
        uint32_t nType9, void* pVal9,
        uint32_t nType10, void* pVal10,
        uint32_t nType11, void* pVal11);
};

extern uint32_t g_nActionCompleteStatus;

struct CSWSCreature {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual CAIActionController* GetActionController();

    uint32_t AIActionSplitCompound(CNWSObjectActionNode* pNode);
};

uint32_t CSWSCreature::AIActionSplitCompound(CNWSObjectActionNode* pNode) {
    uint32_t nParam0 = pNode->m_nParam0;
    uint32_t nParam1 = pNode->m_nParam1;
    uint32_t nParam2 = pNode->m_nParam2;
    uint32_t nParam3 = pNode->m_nParam3;

    if (GetActionController()) {
        GetActionController()->AddActionToFront(
            0x1F, 0xFFFF,
            3, &nParam0,
            1, &nParam1,
            2, &nParam2,
            1, &nParam3,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }

    if (GetActionController()) {
        GetActionController()->AddActionToFront(
            0x1E, 0xFFFF,
            3, &nParam0,
            1, &nParam1,
            2, &nParam2,
            1, &nParam3,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }

    return g_nActionCompleteStatus;
}
