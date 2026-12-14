// Function: je_game_00685aa0
// Address:  0x00685aa0 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:38:07.307Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685aa0
/*
 * Notes:
 * Role & Subsystem:
 * Model-node predicate function (IsPrimaryWeaponHookNode) in the BioWare Aurora character/model attachment subsystem (BioWare_GameLogic.cpp). Identifies whether a given model hierarchy node represents the primary weapon attachment hook by comparing the first 13 characters of its name against the literal "WeapHook_prim" (at 0x713e50) case-insensitively.
 * 
 * Parameters & Struct Context:
 * - pNode ([esp+0x4], __cdecl): Pointer to a polymorphic CModelNode instance.
 *   - Vtable slot 1 (offset +0x04): Virtual method GetNodeName() returning a null-terminated const char* name string in EAX.
 * 
 * Algorithm & Side Effects:
 * Pure read-only predicate with no side effects. Invokes pNode->GetNodeName() via virtual slot +0x04 and passes the resulting string to _strnicmp("WeapHook_prim", name, 13) (CRT helper at 0x6c165e). Returns 1 if the 13-character prefix matches case-insensitively (_strnicmp returns 0), or 0 otherwise.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /G7) evaluates the __cdecl arguments right-to-left: pushes 0xd (13) first, dispatches virtual call DWORD PTR [eax+0x4], pushes the returned name pointer and the string literal address "WeapHook_prim", calls _strnicmp, cleans 12 bytes with add esp,0xc, and converts (eax == 0) to 0/1 branchlessly via neg eax / sbb eax,eax / add eax,1.
 */

extern "C" int _strnicmp(const char* s1, const char* s2, unsigned int count);

class CModelNode {
public:
    virtual void VSlot00();
    virtual const char* GetNodeName();
};

int IsPrimaryWeaponHookNode(CModelNode* pNode) {
    return _strnicmp("WeapHook_prim", pNode->GetNodeName(), 13) == 0;
}
