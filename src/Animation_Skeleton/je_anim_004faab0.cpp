// Function: je_anim_004faab0
// Address:  0x004faab0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:15:29.000Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004faab0
/*
 * Notes:
 * Role & Subsystem:
 * CTrigger::GetScript(int nScriptIndex) (originally inline/defined in ctrigger.h, line 344) retrieves an event script entry from a trigger instance's shared static resource template (m_pStaticCResObject). In the BioWare Aurora engine, CTrigger instances share a read-only static resource object holding the trigger's configured event script handles (e.g., OnEnter, OnExit, OnHeartbeat, OnClick).
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, 1 stack argument nScriptIndex at [ESP+0x04] on entry / [ESP+0x08] after push esi, callee cleans 4 bytes via ret 0x4).
 * - CTrigger: m_pStaticCResObject pointer at offset +0x1C.
 * - CStaticTriggerResObject: script table m_pScripts (array of 32-bit script handles/pointers) starting at offset +0xF4, indexed by nScriptIndex * 4.
 * - Global singleton g_pExoBase: CExoDebug* m_pExoDebug at offset +0x08, exposing CExoDebug::Assert(int nLine, const char* sFile, const char* sMessage) (__thiscall, callee cleans 12 bytes).
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Checks whether m_pStaticCResObject == NULL. If null, calls g_pExoBase->m_pExoDebug->Assert(344, "c:\\backup\\bioware\\jadepc\\warriors\\ctrigger.h", "CTrigger::GetScript() Static CResObject NULL"). After the assert check, it unconditionally reloads m_pStaticCResObject and returns m_pScripts[nScriptIndex] without an early null-return guard or bounds check on nScriptIndex.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) preserves this in ESI across the conditional CExoDebug::Assert call and tail-duplicates the return sequence (reloading m_pStaticCResObject, loading nScriptIndex from [ESP+0x08], indexing [base + idx*4 + 0xF4], popping ESI, and executing ret 0x4) into both the assert-taken and non-null branches, avoiding a jump after the assert call.
 */

struct CExoDebug {
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CStaticTriggerResObject {
    unsigned char m_pad00[0xF4];
    void* m_pScripts[1];
};

struct CTrigger {
    unsigned char m_pad00[0x1C];
    CStaticTriggerResObject* m_pStaticCResObject;

    void* GetScript(int nScriptIndex);
};

void* CTrigger::GetScript(int nScriptIndex) {
    if (m_pStaticCResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            344,
            "c:\\backup\\bioware\\jadepc\\warriors\\ctrigger.h",
            "CTrigger::GetScript() Static CResObject NULL"
        );
    }
    return m_pStaticCResObject->m_pScripts[nScriptIndex];
}
