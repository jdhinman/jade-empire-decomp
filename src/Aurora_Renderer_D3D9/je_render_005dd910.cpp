// Function: je_render_005dd910
// Address:  0x005dd910 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:25:07.946Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd910
/*
 * Notes:
 * Function role and subsystem:
 * Free helper function `NotifyIfNodeHasFlag` in the Aurora D3D9 renderer subsystem (adjacent to scene-node transform and lifecycle strings `diewithoutparent`, `m_vTranslation`, and `m_vRotation`). It queries a bitmask flag on a scene node and, when set, dispatches a virtual notification on the associated render context.
 * 
 * Parameters and vtable slots:
 * Uses `__cdecl` with two pointer arguments on the stack (`ret` with caller cleanup):
 * - `pNode` (`[esp+0x4]`): `CAuroraSceneNode*` whose vtable slot 24 (`+0x60`) is `virtual bool HasNodeFlag(unsigned int nFlag)`.
 * - `pContext` (`[esp+0x8]`): `CAuroraRenderContext*` whose vtable slot 145 (`+0x244`) is `virtual void OnFlaggedNode()`.
 * 
 * Algorithm and side effects:
 * 1. Loads `pNode` into `ecx`, fetches its vtable pointer, pushes constant flag `0x80000`, and invokes `pNode->HasNodeFlag(0x80000)` via `[eax+0x60]`.
 * 2. Tests the boolean return value in `al` (`test al, al; je`).
 * 3. If true, loads `pContext` into `ecx`, fetches its vtable pointer into `edx`, and tail-calls `pContext->OnFlaggedNode()` via `jmp DWORD PTR [edx+0x244]`.
 * 4. If false, returns immediately.
 * 
 * Edge cases and compiler codegen:
 * Both pointers are assumed non-null by the caller. Under MSVC 7.1 `/O2 /Oy`, the final 0-argument virtual call is tail-call optimized into an indirect `jmp DWORD PTR [edx+0x244]`, producing a compact 10-instruction function with zero stack frame.
 */

class CAuroraSceneNode {
public:
    virtual void ReservedNodeSlot0();
    virtual void ReservedNodeSlot1();
    virtual void ReservedNodeSlot2();
    virtual void ReservedNodeSlot3();
    virtual void ReservedNodeSlot4();
    virtual void ReservedNodeSlot5();
    virtual void ReservedNodeSlot6();
    virtual void ReservedNodeSlot7();
    virtual void ReservedNodeSlot8();
    virtual void ReservedNodeSlot9();
    virtual void ReservedNodeSlot10();
    virtual void ReservedNodeSlot11();
    virtual void ReservedNodeSlot12();
    virtual void ReservedNodeSlot13();
    virtual void ReservedNodeSlot14();
    virtual void ReservedNodeSlot15();
    virtual void ReservedNodeSlot16();
    virtual void ReservedNodeSlot17();
    virtual void ReservedNodeSlot18();
    virtual void ReservedNodeSlot19();
    virtual void ReservedNodeSlot20();
    virtual void ReservedNodeSlot21();
    virtual void ReservedNodeSlot22();
    virtual void ReservedNodeSlot23();
    virtual bool HasNodeFlag(unsigned int nFlag);
};

class CAuroraRenderContext {
public:
    virtual void ReservedContextSlot0();
    virtual void ReservedContextSlot1();
    virtual void ReservedContextSlot2();
    virtual void ReservedContextSlot3();
    virtual void ReservedContextSlot4();
    virtual void ReservedContextSlot5();
    virtual void ReservedContextSlot6();
    virtual void ReservedContextSlot7();
    virtual void ReservedContextSlot8();
    virtual void ReservedContextSlot9();
    virtual void ReservedContextSlot10();
    virtual void ReservedContextSlot11();
    virtual void ReservedContextSlot12();
    virtual void ReservedContextSlot13();
    virtual void ReservedContextSlot14();
    virtual void ReservedContextSlot15();
    virtual void ReservedContextSlot16();
    virtual void ReservedContextSlot17();
    virtual void ReservedContextSlot18();
    virtual void ReservedContextSlot19();
    virtual void ReservedContextSlot20();
    virtual void ReservedContextSlot21();
    virtual void ReservedContextSlot22();
    virtual void ReservedContextSlot23();
    virtual void ReservedContextSlot24();
    virtual void ReservedContextSlot25();
    virtual void ReservedContextSlot26();
    virtual void ReservedContextSlot27();
    virtual void ReservedContextSlot28();
    virtual void ReservedContextSlot29();
    virtual void ReservedContextSlot30();
    virtual void ReservedContextSlot31();
    virtual void ReservedContextSlot32();
    virtual void ReservedContextSlot33();
    virtual void ReservedContextSlot34();
    virtual void ReservedContextSlot35();
    virtual void ReservedContextSlot36();
    virtual void ReservedContextSlot37();
    virtual void ReservedContextSlot38();
    virtual void ReservedContextSlot39();
    virtual void ReservedContextSlot40();
    virtual void ReservedContextSlot41();
    virtual void ReservedContextSlot42();
    virtual void ReservedContextSlot43();
    virtual void ReservedContextSlot44();
    virtual void ReservedContextSlot45();
    virtual void ReservedContextSlot46();
    virtual void ReservedContextSlot47();
    virtual void ReservedContextSlot48();
    virtual void ReservedContextSlot49();
    virtual void ReservedContextSlot50();
    virtual void ReservedContextSlot51();
    virtual void ReservedContextSlot52();
    virtual void ReservedContextSlot53();
    virtual void ReservedContextSlot54();
    virtual void ReservedContextSlot55();
    virtual void ReservedContextSlot56();
    virtual void ReservedContextSlot57();
    virtual void ReservedContextSlot58();
    virtual void ReservedContextSlot59();
    virtual void ReservedContextSlot60();
    virtual void ReservedContextSlot61();
    virtual void ReservedContextSlot62();
    virtual void ReservedContextSlot63();
    virtual void ReservedContextSlot64();
    virtual void ReservedContextSlot65();
    virtual void ReservedContextSlot66();
    virtual void ReservedContextSlot67();
    virtual void ReservedContextSlot68();
    virtual void ReservedContextSlot69();
    virtual void ReservedContextSlot70();
    virtual void ReservedContextSlot71();
    virtual void ReservedContextSlot72();
    virtual void ReservedContextSlot73();
    virtual void ReservedContextSlot74();
    virtual void ReservedContextSlot75();
    virtual void ReservedContextSlot76();
    virtual void ReservedContextSlot77();
    virtual void ReservedContextSlot78();
    virtual void ReservedContextSlot79();
    virtual void ReservedContextSlot80();
    virtual void ReservedContextSlot81();
    virtual void ReservedContextSlot82();
    virtual void ReservedContextSlot83();
    virtual void ReservedContextSlot84();
    virtual void ReservedContextSlot85();
    virtual void ReservedContextSlot86();
    virtual void ReservedContextSlot87();
    virtual void ReservedContextSlot88();
    virtual void ReservedContextSlot89();
    virtual void ReservedContextSlot90();
    virtual void ReservedContextSlot91();
    virtual void ReservedContextSlot92();
    virtual void ReservedContextSlot93();
    virtual void ReservedContextSlot94();
    virtual void ReservedContextSlot95();
    virtual void ReservedContextSlot96();
    virtual void ReservedContextSlot97();
    virtual void ReservedContextSlot98();
    virtual void ReservedContextSlot99();
    virtual void ReservedContextSlot100();
    virtual void ReservedContextSlot101();
    virtual void ReservedContextSlot102();
    virtual void ReservedContextSlot103();
    virtual void ReservedContextSlot104();
    virtual void ReservedContextSlot105();
    virtual void ReservedContextSlot106();
    virtual void ReservedContextSlot107();
    virtual void ReservedContextSlot108();
    virtual void ReservedContextSlot109();
    virtual void ReservedContextSlot110();
    virtual void ReservedContextSlot111();
    virtual void ReservedContextSlot112();
    virtual void ReservedContextSlot113();
    virtual void ReservedContextSlot114();
    virtual void ReservedContextSlot115();
    virtual void ReservedContextSlot116();
    virtual void ReservedContextSlot117();
    virtual void ReservedContextSlot118();
    virtual void ReservedContextSlot119();
    virtual void ReservedContextSlot120();
    virtual void ReservedContextSlot121();
    virtual void ReservedContextSlot122();
    virtual void ReservedContextSlot123();
    virtual void ReservedContextSlot124();
    virtual void ReservedContextSlot125();
    virtual void ReservedContextSlot126();
    virtual void ReservedContextSlot127();
    virtual void ReservedContextSlot128();
    virtual void ReservedContextSlot129();
    virtual void ReservedContextSlot130();
    virtual void ReservedContextSlot131();
    virtual void ReservedContextSlot132();
    virtual void ReservedContextSlot133();
    virtual void ReservedContextSlot134();
    virtual void ReservedContextSlot135();
    virtual void ReservedContextSlot136();
    virtual void ReservedContextSlot137();
    virtual void ReservedContextSlot138();
    virtual void ReservedContextSlot139();
    virtual void ReservedContextSlot140();
    virtual void ReservedContextSlot141();
    virtual void ReservedContextSlot142();
    virtual void ReservedContextSlot143();
    virtual void ReservedContextSlot144();
    virtual void OnFlaggedNode();
};

void NotifyIfNodeHasFlag(CAuroraSceneNode* pNode, CAuroraRenderContext* pContext) {
    if (pNode->HasNodeFlag(0x80000)) {
        pContext->OnFlaggedNode();
    }
}
