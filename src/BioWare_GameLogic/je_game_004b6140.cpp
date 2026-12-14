// Function: je_game_004b6140
// Address:  0x004b6140 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:33:29.064Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6140
/*
 * Notes:
 * Model node predicate in `BioWare_GameLogic.cpp` (`IsWeaponHookNode`) that checks whether a model node's name begins with the 8-character prefix `"WeapHook"`.
 * 
 * Calling convention and parameters:
 * - Uses x86 `__cdecl`: single pointer parameter `pNode` passed on the stack at `[esp+0x4]`, cleaned up by caller (`ret`).
 * - Returns `1` (`int` boolean true) if the first 8 characters of `pNode->GetName()` match `"WeapHook"`, or `0` otherwise.
 * 
 * Algorithm and side effects:
 * 1. Loads `pNode` from `[esp+0x4]` into ECX and its vtable pointer `[ecx]` into EAX.
 * 2. Evaluates `CompareStringN("WeapHook", pNode->GetName(), 8)` right-to-left:
 *    - Pushes `8` onto the stack first.
 *    - Calls virtual `GetName()` at vtable offset +0x4 (slot 1, 0 stack arguments), returning the node name `const char*` in EAX, and pushes EAX.
 *    - Pushes the string literal `"WeapHook"` and calls the 3-argument `__cdecl` bounded string comparison function (`_strnicmp` / `strncmp`), then cleans 12 bytes (`add esp, 0xc`).
 * 3. Converts `eax == 0` into `1` and non-zero into `0` branchlessly via `neg eax; sbb eax, eax; add eax, 1`.
 * 
 * Edge cases and codegen notes:
 * - Pure read-only predicate; assumes `pNode` is non-null.
 * - Exact 33-byte, 12-instruction MSVC 7.1 `/O2` match (`stack_delta=0`).
 */

#include <stddef.h>

extern "C" int __cdecl CompareStringN(const char* pLeft, const char* pRight, size_t nCount);

class CAuroraModelNode {
public:
    virtual void VSlot00();
    virtual const char* GetName() const;
};

extern "C" int __cdecl IsWeaponHookNode(const CAuroraModelNode* pNode) {
    return CompareStringN("WeapHook", pNode->GetName(), 8) == 0;
}
