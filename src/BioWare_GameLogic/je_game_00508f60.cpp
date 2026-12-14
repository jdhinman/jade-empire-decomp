// Function: je_game_00508f60
// Address:  0x00508f60 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:01.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508f60
/*
 * Notes:
 * Subsystem: Game Effect List Handler (`CGameEffectListHandler::OnRemoveInvisibility`).
 * 
 * Role:
 * Effect-removal callback invoked when a visibility/render-flag effect expires or is removed from a `CGameObject`. If the object is a creature with an active model container, clears the visibility/effect flag (`0`) on the primary body model (`slot 0xff`) and, if present, on the secondary/head model (`slot 0xfe`), then returns the global effect-handler success status.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, unused).
 * - `CGameObject* pObject` (`[esp+0x8]` saved in `ESI`):
 *   - vtable `+0x18` (slot 6): `CCreature* AsCreature()`.
 * - `void* pEffect` (`[esp+0xc]`, unused; `__thiscall` `ret 0x8`).
 * - `CCreature` vtable `+0xcc` (slot 51): `CModelContainer* GetModelContainer()`.
 * - `CModelContainer` vtable `+0x0c` (slot 3): `CModel* GetModel(int nSlot)`.
 * - `CModel` vtable `+0x40` (slot 16): `void SetVisibleFlag(int nFlag)`.
 * - Global `g_nEffectHandlerOk` (`0x6f4e74`, constant `1`).
 * 
 * Algorithm & Side Effects:
 * 1. Checks `pObject->AsCreature() != 0` and `pObject->AsCreature()->GetModelContainer() != 0`.
 * 2. Calls `GetModel(0xff)->SetVisibleFlag(0)` on the primary model.
 * 3. Checks `GetModel(0xfe) != 0`; if non-null, calls `GetModel(0xfe)->SetVisibleFlag(0)`.
 * 4. Loads and returns `g_nEffectHandlerOk`.
 * 
 * Edge Cases & Codegen:
 * - Safely skips non-creature objects, creatures without model containers, and creatures lacking a secondary `0xfe` model.
 * - Re-evaluating the `AsCreature()->GetModelContainer()` virtual chain directly without caching reproduces all 14 virtual dispatches in exact 58-instruction (159-byte) order.
 */

class CModel {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad0a(); virtual void Pad0b();
    virtual void Pad0c(); virtual void Pad0d(); virtual void Pad0e(); virtual void Pad0f();
    virtual void SetVisibleFlag(int nFlag);
};

class CModelContainer {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual CModel* GetModel(int nSlot);
};

class CCreature {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad0a(); virtual void Pad0b();
    virtual void Pad0c(); virtual void Pad0d(); virtual void Pad0e(); virtual void Pad0f();
    virtual void Pad10(); virtual void Pad11(); virtual void Pad12(); virtual void Pad13();
    virtual void Pad14(); virtual void Pad15(); virtual void Pad16(); virtual void Pad17();
    virtual void Pad18(); virtual void Pad19(); virtual void Pad1a(); virtual void Pad1b();
    virtual void Pad1c(); virtual void Pad1d(); virtual void Pad1e(); virtual void Pad1f();
    virtual void Pad20(); virtual void Pad21(); virtual void Pad22(); virtual void Pad23();
    virtual void Pad24(); virtual void Pad25(); virtual void Pad26(); virtual void Pad27();
    virtual void Pad28(); virtual void Pad29(); virtual void Pad2a(); virtual void Pad2b();
    virtual void Pad2c(); virtual void Pad2d(); virtual void Pad2e(); virtual void Pad2f();
    virtual void Pad30(); virtual void Pad31(); virtual void Pad32();
    virtual CModelContainer* GetModelContainer();
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Pad03();
    virtual void Pad04();
    virtual void Pad05();
    virtual CCreature* AsCreature();
};

extern int g_nEffectHandlerOk;

class CGameEffectListHandler {
public:
    int OnRemoveInvisibility(CGameObject* pObject, void* pEffect);
};

int CGameEffectListHandler::OnRemoveInvisibility(CGameObject* pObject, void* pEffect) {
    if (pObject->AsCreature() != 0 && pObject->AsCreature()->GetModelContainer() != 0) {
        pObject->AsCreature()->GetModelContainer()->GetModel(0xff)->SetVisibleFlag(0);
        if (pObject->AsCreature()->GetModelContainer()->GetModel(0xfe) != 0) {
            pObject->AsCreature()->GetModelContainer()->GetModel(0xfe)->SetVisibleFlag(0);
        }
    }
    return g_nEffectHandlerOk;
}
