// Function: je_render_00620310
// Address:  0x00620310 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:02:25.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00620310
/*
 * Notes:
 * Dispatches a two-argument operation on a render/model node (`CNodeBase::DispatchSerialize`, 0x00620310) by comparing the node's runtime type identifier at offset `+0x00` against five global node-type IDs (`0x21`, `0x61`, `0x221`, `0x821`, `0x4021`), downcasting `this` through the matching type accessor, and forwarding `(pA, pB)` to the typed handler.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CNodeBase`, whose `unsigned int m_nTypeId` is at offset `+0x00`.
 * - `pA`, `pB`: two 32-bit pointer/context arguments forwarded directly to the typed `Serialize` method.
 * - Globals: `g_nNodeTypeIdA` (`0x70626c`, `0x21`), `g_nNodeTypeIdB` (`0x706270`, `0x61`), `g_nNodeTypeIdC` (`0x706274`, `0x221`), `g_nNodeTypeIdD` (`0x70627c`, `0x821`), and `g_nNodeTypeIdE` (`0x706294`, `0x4021`).
 * 
 * Algorithm and return value:
 * - Checks `m_nTypeId` sequentially against each of the five type IDs.
 * - On the first match, calls the corresponding typed cast helper (`0x59d160`, `0x59d150`, `0x59d010`, `0x59d100`, or `0x59d0e0`), moves the returned typed pointer into `ecx`, invokes its `Serialize(pA, pB)` handler (`0x61de30` or `0x61df00`), and returns the boolean result in `al`.
 * - If none of the five type IDs match, returns `false` (`xor al, al; ret 0x8`).
 * 
 * Compiler codegen notes:
 * - Because the cast helper takes no stack arguments while `Serialize` takes `(pA, pB)`, MSVC 7.1 pushes `pB` and `pA` onto the stack before calling the cast helper (`__thiscall` with 0 stack args, leaving them in place) and immediately follows with `mov ecx, eax; call Serialize; ret 0x8` using zero callee-saved registers and zero local frame.
 */

struct CNodeBase;
struct CNodeTypeA { bool Serialize(void* pA, void* pB); };
struct CNodeTypeB { bool Serialize(void* pA, void* pB); };
struct CNodeTypeC { bool Serialize(void* pA, void* pB); };
struct CNodeTypeD { bool Serialize(void* pA, void* pB); };
struct CNodeTypeE { bool Serialize(void* pA, void* pB); };

extern unsigned int g_nNodeTypeIdA;
extern unsigned int g_nNodeTypeIdB;
extern unsigned int g_nNodeTypeIdC;
extern unsigned int g_nNodeTypeIdD;
extern unsigned int g_nNodeTypeIdE;

struct CNodeBase {
    unsigned int m_nTypeId;

    CNodeTypeA* CastTypeA();
    CNodeTypeB* CastTypeB();
    CNodeTypeC* CastTypeC();
    CNodeTypeD* CastTypeD();
    CNodeTypeE* CastTypeE();

    bool DispatchSerialize(void* pA, void* pB);
};

bool CNodeBase::DispatchSerialize(void* pA, void* pB) {
    if (m_nTypeId == g_nNodeTypeIdA) {
        return CastTypeA()->Serialize(pA, pB);
    }
    if (m_nTypeId == g_nNodeTypeIdB) {
        return CastTypeB()->Serialize(pA, pB);
    }
    if (m_nTypeId == g_nNodeTypeIdC) {
        return CastTypeC()->Serialize(pA, pB);
    }
    if (m_nTypeId == g_nNodeTypeIdD) {
        return CastTypeD()->Serialize(pA, pB);
    }
    if (m_nTypeId == g_nNodeTypeIdE) {
        return CastTypeE()->Serialize(pA, pB);
    }
    return false;
}
