// Function: je_game_004b5f70
// Address:  0x004b5f70 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:35:48.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b5f70
/*
 * Notes:
 * Function Role & Subsystem:
 * CGameObject::VisualEffect_DestroyAll() in BioWare_GameLogic.cpp (originally inline in cgameobject.h, line 310). Destroys all active visual effects attached to a game object after asserting that the object owns a visual-effect list.
 * 
 * Parameters & Data Structures:
 * - this (CGameObject*, ecx): Polymorphic game object whose vtable index 33 (offset +0x84) returns CVisualEffectList* GetVisualEffectList().
 * - Global g_pExoBase (CExoBase* at 0x76C588) holds CExoDebug* m_pExoDebug at offset +0x08.
 * 
 * Algorithm & Side Effects:
 * Calls GetVisualEffectList() via virtual dispatch. If it returns NULL, logs an assertion failure through g_pExoBase->m_pExoDebug->Assert(310, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::VisualEffect_DestroyAll() Object does not...") (0x6531F0). Then invokes GetVisualEffectList() a second time and tail-calls CVisualEffectList::DestroyAll() (0x4E3B60) on the returned pointer.
 * 
 * Edge Cases & Codegen Notes:
 * Does not early-return after the assertion failure, so a NULL visual-effect list will still proceed to DestroyAll(). Compiled as __thiscall with /Oy; MSVC 7.1 preserves `this` in esi across both virtual calls, pops esi before the final call, and converts DestroyAll() into a direct tail jump (`jmp 0x4e3b60`).
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad000[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CVisualEffectList {
public:
    void DestroyAll();
};

class CGameObject {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void Method29();
    virtual void Method30();
    virtual void Method31();
    virtual void Method32();
    virtual CVisualEffectList* GetVisualEffectList();

    void VisualEffect_DestroyAll();
};

void CGameObject::VisualEffect_DestroyAll() {
    if (!GetVisualEffectList()) {
        g_pExoBase->m_pExoDebug->Assert(
            310,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::VisualEffect_DestroyAll() Object does not have visual effect list"
        );
    }
    GetVisualEffectList()->DestroyAll();
}
