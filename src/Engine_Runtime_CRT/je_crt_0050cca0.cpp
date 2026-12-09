// Function: je_crt_0050cca0
// Address:  0x0050cca0 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:28:40.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cca0
/*
 * Notes:
 * CStatActionHandler::ApplyStatModifier evaluates a modifier expression on a valid creature object, truncates both the creature's base float value and the modifier result to integers, adds their sum to the creature's stat component, and returns the default action status code.
 * 
 * Parameters and Structure Layout:
 * - `pObj` (`[esp+0x4]`, 3 stack args `ret 0xC`, unused `this` and `nUnused`): `CGameObject*` exposing virtual `AsCreature()` at vtable slot 6 (`+0x18`).
 * - `pMod` (`[esp+0x8]`): `CModifierExpr*` exposing `float Evaluate(int nMode)` (`0x50f8f0`).
 * - `CGameCreature`: contains embedded `CStatComponent m_statComp` at `+0x484` (`AddPoints(int)` at `0x4566e0`) and `float m_fBaseValue` at `+0x490`.
 * - `g_nActionFailed` (`0x6f4e74`, value 1): external status return value.
 * 
 * Algorithm and Side Effects:
 * 1. Guards that `pObj`, `pObj->AsCreature()`, and `pMod` are all non-null.
 * 2. Re-fetches `pCreature = pObj->AsCreature()` and evaluates `fMod = pMod->Evaluate(0)`.
 * 3. Truncates `pCreature->m_fBaseValue` and `fMod` to 32-bit signed integers and passes `(int)pCreature->m_fBaseValue + (int)fMod` to `pCreature->m_statComp.AddPoints(...)`.
 * 4. Unconditionally returns `g_nActionFailed`.
 * 
 * Edge Cases and Compiler Details:
 * - MSVC 7.1 `/G7` inlines both x87 `fnstcw`/`fldcw`/`fistp` truncations directly into the dead stack parameter slots (`[esp+0xc]` and `[esp+0x10]`), leaving `fMod` on `ST(1)` while converting `m_fBaseValue` from `ST(0)` first, and shrink-wraps `push edi` past the `pObj` and `AsCreature()` checks.
 */

struct CStatComponent {
    void AddPoints(int nPoints);
};

struct CGameCreature {
    unsigned char m_pad00[0x484];
    CStatComponent m_statComp;
    unsigned char m_pad485[0xb];
    float m_fBaseValue;
};

struct CGameObject {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual CGameCreature* AsCreature(); // +0x18
};

struct CModifierExpr {
    float Evaluate(int nMode);
};

extern int g_nActionFailed;

class CStatActionHandler {
public:
    int ApplyStatModifier(CGameObject* pObj, CModifierExpr* pMod, int nUnused);
};

int CStatActionHandler::ApplyStatModifier(CGameObject* pObj, CModifierExpr* pMod, int nUnused) {
    if (pObj && pObj->AsCreature() && pMod) {
        CGameCreature* pCreature = pObj->AsCreature();
        float fMod = pMod->Evaluate(0);
        pCreature->m_statComp.AddPoints((int)pCreature->m_fBaseValue + (int)fMod);
    }
    return g_nActionFailed;
}
