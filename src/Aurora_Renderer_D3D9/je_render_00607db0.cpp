// Function: je_render_00607db0
// Address:  0x00607db0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:14:47.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607db0
/*
 * Notes:
 * CRenderResourceList::Contains is a __thiscall membership predicate (BioWare Aurora D3D9 renderer subsystem, VA 0x00607db0, 23 bytes) that tests whether a given resource/item exists in the container by delegating to its index-lookup helper at 0x00607d70.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to CRenderResourceList, forwarded unchanged to FindIndex (0x00607d70).
 * - pItem (stack +0x04): 32-bit resource pointer or handle to search for.
 * - Return (AL, bool): true (1) if FindIndex returns any index other than -1 (0xffffffff), false (0) if not found.
 * 
 * Algorithm & Side Effects:
 * Pure read-only query with no state mutations. Forwards pItem to FindIndex (0x00607d70), which cleans up its 4-byte stack argument, then compares the returned signed index against -1 and converts the result to a 1-byte C++ `bool`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, returning a C++ `bool` from `FindIndex(pItem) != -1` produces the exact 8-instruction / 23-byte sequence (`mov eax, [esp+4]; push eax; call rel32; xor ecx, ecx; cmp eax, -1; setne cl; mov al, cl; ret 4`) with zero stack frame overhead.
 */

class CRenderResourceList {
public:
    int FindIndex(void* pItem);
    bool Contains(void* pItem);
};

bool CRenderResourceList::Contains(void* pItem) {
    return FindIndex(pItem) != -1;
}
