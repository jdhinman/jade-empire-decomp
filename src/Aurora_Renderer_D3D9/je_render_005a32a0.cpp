// Function: je_render_005a32a0
// Address:  0x005a32a0 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:19:34.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a32a0
/*
 * Notes:
 * CAurModel::FindNode looks up a named node within an Aurora 3D model hierarchy, with a fast-path case-insensitive check for the special "root" alias (thiscall, 1 stack parameter cleaned via ret 0x4, returns CAurModelNode* in EAX).
 * 
 * Parameters:
 * - this (ECX): Pointer to the CAurModel instance.
 * - pszNodeName ([esp+0x4] at entry, preserved in EDI): Null-terminated node name string to locate.
 * 
 * Key struct layout & callees:
 * - CAurModel+0x6C: m_pRootNode (CAurModelNode*, root of the model's node hierarchy).
 * - _stricmp (CRT __cdecl): Case-insensitive string comparison against the literal "root".
 * - FindModelNodeByName (free __cdecl helper): Recursively searches the node tree starting at m_pRootNode for pszNodeName.
 * 
 * Algorithm & side effects:
 * Pure read-only lookup. Compares "root" against pszNodeName via _stricmp. If they match (return value 0), immediately returns m_pRootNode without traversing the hierarchy. Otherwise delegates to FindModelNodeByName(m_pRootNode, pszNodeName) and returns its result.
 * 
 * Compiler codegen notes:
 * Because both paths require m_pRootNode in EAX (either as the direct return value or as the first argument to FindModelNodeByName), MSVC 7.1 (/O2 /Oy) hoists `mov eax, DWORD PTR [esi+0x6c]` between `test eax, eax` and `je`, preserving flags and sharing the epilogue across all 18 instructions (44 bytes).
 */

#include "je_common.h"

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);

struct CAurModelNode;

extern CAurModelNode* __cdecl FindModelNodeByName(CAurModelNode* pRootNode, const char* pszNodeName);

class CAurModel {
public:
    uint8_t m_pad00[0x6C];
    CAurModelNode* m_pRootNode; // +0x6C

    CAurModelNode* FindNode(const char* pszNodeName);
};

CAurModelNode* CAurModel::FindNode(const char* pszNodeName) {
    if (_stricmp("root", pszNodeName) == 0) {
        return this->m_pRootNode;
    }
    return FindModelNodeByName(this->m_pRootNode, pszNodeName);
}
