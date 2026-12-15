// Function: je_anim_004ab000
// Address:  0x004ab000 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:14:44.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ab000
/*
 * Notes:
 * Role & Subsystem:
 * CArtPlaceable::GetScript(int nScriptIndex) (originating from artplaceable.cpp, line 695) retrieves an event script entry from the placeable object's shared static resource template (m_pStaticCResObject). Placeables in the BioWare Aurora engine store per-event script handles/pointers in a fixed table on their static resource definition so instances share the script table.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, 1 stack argument nScriptIndex at [ESP+0x04] before push esi / [ESP+0x08] after push esi, callee cleans 4 bytes via ret 0x4).
 * - CArtPlaceable: m_pStaticCResObject pointer at offset +0x1C.
 * - CStaticPlaceableResObject: script table m_pScripts (array of 32-bit pointers/handles) starting at offset +0xA4, indexed by nScriptIndex * 4.
 * - Global singleton g_pExoBase: CExoDebug* m_pExoDebug at offset +0x08, exposing CExoDebug::Assert(int nLine, const char* sFile, const char* sMessage) (__thiscall, callee cleans 12 bytes).
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Checks whether m_pStaticCResObject == NULL. If null, invokes g_pExoBase->m_pExoDebug->Assert(695, ".\\artplaceable.cpp", "CArtPlaceable::GetScript(): m_pStaticCResObject == NULL"). Notably, the function does not early-return a safe default after asserting: it unconditionally reloads m_pStaticCResObject and indexes m_pScripts[nScriptIndex], so if Assert returns without aborting while m_pStaticCResObject remains NULL, a null dereference occurs. No bounds check is performed on nScriptIndex.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) preserves this in ESI across the conditional CExoDebug::Assert call and tail-duplicates the final return block (reloading m_pStaticCResObject, loading nScriptIndex from [ESP+0x08], indexing [base + idx*4 + 0xA4], popping ESI, and executing ret 0x4) into both the assert-taken and non-null paths, eliminating an unconditional branch at the end of the if block.
 */

struct CExoDebug {
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CStaticPlaceableResObject {
    unsigned char m_pad00[0xA4];
    void* m_pScripts[1];
};

struct CArtPlaceable {
    unsigned char m_pad00[0x1C];
    CStaticPlaceableResObject* m_pStaticCResObject;

    void* GetScript(int nScriptIndex);
};

void* CArtPlaceable::GetScript(int nScriptIndex) {
    if (m_pStaticCResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            695,
            ".\\artplaceable.cpp",
            "CArtPlaceable::GetScript(): m_pStaticCResObject == NULL"
        );
    }
    return m_pStaticCResObject->m_pScripts[nScriptIndex];
}
