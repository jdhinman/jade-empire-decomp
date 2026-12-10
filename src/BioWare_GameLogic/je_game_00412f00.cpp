// Function: je_game_00412f00
// Address:  0x00412f00 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:55:04.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412f00
/*
 * Notes:
 * Role & Subsystem:
 * CCameraController::GetTargetCameraHookPosition (VA 0x00412f00, 255 bytes, BioWare_GameLogic.cpp) computes the 3D world-space camera target position for a game object, preferring the `"camerahook"` attachment node on a creature's rendered model (with optional Z override from the object's base world position) and falling back to `CGameObject::GetPosition()` for non-creatures or creatures without a loaded model.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CCameraController*`): unused in the body; returns a 12-byte `CVector3` via hidden sret pointer (`[esp+0x14]`, `ret 0xc`).
 * - `pObj` (`CGameObject*`, `[esp+0x18]`): polymorphic world object providing virtual `AsCreature()` (vtable `+0x18`), virtual `GetPositionalData()` (vtable `+0x74`), and `GetWorldPosition()` (`0x004123d0`, returning `const CVector3*`).
 * - `bUseObjectZ` (`int32_t`, `[esp+0x1c]`): when nonzero, replaces `vPos.z` from `"camerahook"` with `pObj->GetWorldPosition()->z`.
 * - `CCreature`: holds `CCreatureAppearance* m_pAppearance` at `+0x524`; `CCreatureAppearance::GetModel()` (`0x00450370`) returns `CModel*`, whose virtual `GetHookPosition(const char*, CVector3*, int32_t)` is at vtable `+0xe4`.
 * - `CPositionalData`: stores `CVector3 m_vPosition` at `+0x04`.
 * - Global `g_pExoBase` (`0x0076c588`): dereferences `m_pExoDebug` at `+0x08` for assertion logging (`0x006531f0`).
 * 
 * Algorithm & Side Effects:
 * Zero-initializes local `CVector3 vPos` and returns `(0, 0, 0)` if `pObj` is null. Otherwise tests `pObj->AsCreature() != 0 && pObj->AsCreature()->m_pAppearance != 0 && pObj->AsCreature()->m_pAppearance->GetModel() != 0`. When all succeed, calls `GetHookPosition("camerahook", &vPos, 0)` and, if `bUseObjectZ != 0`, overrides `vPos.z` with `pObj->GetWorldPosition()->z`. Otherwise calls inlined `pObj->GetPosition()`, which asserts `"CGameObject::GetPosition() Object does not have positional data"` (`cgameobject.h` line `0xe3`) if `GetPositionalData()` is null before copying `m_vPosition`. Copies `vPos` into the hidden sret destination and returns it.
 * 
 * Edge Cases & Codegen Details:
 * Because `AsCreature()`, `GetModel()`, and `GetPositionalData()` are invoked repeatedly without local pointer caching, MSVC 7.1 emits each virtual/member call verbatim in the short-circuit chain and inlines `CGameObject::GetPosition()` directly into the `else` branch with a `0xc`-byte local frame (`sub esp, 0xc`) for `vPos`.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t    m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CModel {
    virtual ~CModel();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual void UnusedVfn18();
    virtual void UnusedVfn1C();
    virtual void UnusedVfn20();
    virtual void UnusedVfn24();
    virtual void UnusedVfn28();
    virtual void UnusedVfn2C();
    virtual void UnusedVfn30();
    virtual void UnusedVfn34();
    virtual void UnusedVfn38();
    virtual void UnusedVfn3C();
    virtual void UnusedVfn40();
    virtual void UnusedVfn44();
    virtual void UnusedVfn48();
    virtual void UnusedVfn4C();
    virtual void UnusedVfn50();
    virtual void UnusedVfn54();
    virtual void UnusedVfn58();
    virtual void UnusedVfn5C();
    virtual void UnusedVfn60();
    virtual void UnusedVfn64();
    virtual void UnusedVfn68();
    virtual void UnusedVfn6C();
    virtual void UnusedVfn70();
    virtual void UnusedVfn74();
    virtual void UnusedVfn78();
    virtual void UnusedVfn7C();
    virtual void UnusedVfn80();
    virtual void UnusedVfn84();
    virtual void UnusedVfn88();
    virtual void UnusedVfn8C();
    virtual void UnusedVfn90();
    virtual void UnusedVfn94();
    virtual void UnusedVfn98();
    virtual void UnusedVfn9C();
    virtual void UnusedVfnA0();
    virtual void UnusedVfnA4();
    virtual void UnusedVfnA8();
    virtual void UnusedVfnAC();
    virtual void UnusedVfnB0();
    virtual void UnusedVfnB4();
    virtual void UnusedVfnB8();
    virtual void UnusedVfnBC();
    virtual void UnusedVfnC0();
    virtual void UnusedVfnC4();
    virtual void UnusedVfnC8();
    virtual void UnusedVfnCC();
    virtual void UnusedVfnD0();
    virtual void UnusedVfnD4();
    virtual void UnusedVfnD8();
    virtual void UnusedVfnDC();
    virtual void UnusedVfnE0();
    virtual void GetHookPosition(const char* szHookName, CVector3* pOutPos, int32_t bLocal);
};

struct CCreatureAppearance {
    CModel* GetModel();
};

struct CCreature {
    uint8_t              m_pad00[0x524];
    CCreatureAppearance* m_pAppearance;
};

struct CPositionalData {
    uint8_t  m_pad00[0x04];
    CVector3 m_vPosition;
};

struct CGameObject {
    virtual ~CGameObject();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual CCreature* AsCreature();
    virtual void UnusedVfn1C();
    virtual void UnusedVfn20();
    virtual void UnusedVfn24();
    virtual void UnusedVfn28();
    virtual void UnusedVfn2C();
    virtual void UnusedVfn30();
    virtual void UnusedVfn34();
    virtual void UnusedVfn38();
    virtual void UnusedVfn3C();
    virtual void UnusedVfn40();
    virtual void UnusedVfn44();
    virtual void UnusedVfn48();
    virtual void UnusedVfn4C();
    virtual void UnusedVfn50();
    virtual void UnusedVfn54();
    virtual void UnusedVfn58();
    virtual void UnusedVfn5C();
    virtual void UnusedVfn60();
    virtual void UnusedVfn64();
    virtual void UnusedVfn68();
    virtual void UnusedVfn6C();
    virtual void UnusedVfn70();
    virtual CPositionalData* GetPositionalData();

    const CVector3* GetWorldPosition();

    const CVector3& GetPosition() {
        if (GetPositionalData() == 0) {
            g_pExoBase->m_pExoDebug->Assert(0xe3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionalData()->m_vPosition;
    }
};

struct CCameraController {
    CVector3 GetTargetCameraHookPosition(CGameObject* pObj, int32_t bUseObjectZ);
};

CVector3 CCameraController::GetTargetCameraHookPosition(CGameObject* pObj, int32_t bUseObjectZ) {
    CVector3 vPos;
    if (pObj != 0) {
        if (pObj->AsCreature() != 0 &&
            pObj->AsCreature()->m_pAppearance != 0 &&
            pObj->AsCreature()->m_pAppearance->GetModel() != 0) {
            pObj->AsCreature()->m_pAppearance->GetModel()->GetHookPosition("camerahook", &vPos, 0);
            if (bUseObjectZ != 0) {
                vPos.z = pObj->GetWorldPosition()->z;
            }
        } else {
            vPos = pObj->GetPosition();
        }
    }
    return vPos;
}
