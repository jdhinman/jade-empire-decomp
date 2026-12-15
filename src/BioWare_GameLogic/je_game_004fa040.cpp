// Function: je_game_004fa040
// Address:  0x004fa040 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:15:58.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004fa040
/*
 * Notes:
 * CStore::GetScript retrieves a script entry by index from a merchant store's static resource object in BioWare_GameLogic.cpp (originally defined inline in warriors/cstore.h around line 146 / 0x92).
 * 
 * Calling convention and layout: __thiscall member function taking `this` (CStore*) in ECX and `int nIndex` on the stack at [esp+0x4] (cleaned with `ret 0x4`), returning a 32-bit script handle/pointer in EAX. CStore holds a pointer to its static resource object `m_pStaticResObject` (CResObject*) at offset +0x1C. Inside CResObject, the script table begins at offset +0xA0 as an array of 4-byte entries indexed by `nIndex`.
 * 
 * Algorithm and invariants: First checks whether `m_pStaticResObject` at `[this+0x1C]` is NULL. If NULL, it invokes the engine assertion helper `g_pExoBase->m_pDebug->Assert(0x92, "c:\\backup\\bioware\\jadepc\\warriors\\cstore.h", "CStore::GetScript() Static CResObject NULL")` via global `g_pExoBase` (0x76C588, `m_pDebug` at +0x08, Assert at 0x6531F0). Notably, there is no early return after the assertion, so dereferencing a NULL `m_pStaticResObject` in release builds would crash if Assert returns. Otherwise it returns `m_pStaticResObject->m_pScripts[nIndex]`.
 * 
 * Codegen details: Under MSVC 7.1 /O2, `this` is saved in ESI across the conditional Assert call, and the short return epilogue (`mov / mov / mov [base+idx*4+0xA0] / pop esi / ret 4`) is tail-duplicated into both the post-assert fallthrough path (using ECX/EDX) and the non-NULL fast path (using EAX/ECX) to eliminate an unconditional jump.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResObject {
    unsigned char m_pad00[0xa0];
    void* m_pScripts[1];
};

class CStore {
public:
    unsigned char m_pad00[0x1c];
    CResObject* m_pStaticResObject;

    void* GetScript(int nIndex);
};

void* CStore::GetScript(int nIndex) {
    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pDebug->Assert(
            0x92,
            "c:\\backup\\bioware\\jadepc\\warriors\\cstore.h",
            "CStore::GetScript() Static CResObject NULL"
        );
    }
    return m_pStaticResObject->m_pScripts[nIndex];
}
