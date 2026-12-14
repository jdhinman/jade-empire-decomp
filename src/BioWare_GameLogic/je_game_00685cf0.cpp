// Function: je_game_00685cf0
// Address:  0x00685cf0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:45:14.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685cf0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraSceneObject::IsNodeVisible (BioWare_GameLogic.cpp) checks whether a scene/game-logic object's world position currently falls inside the active visibility frustum by querying its node provider and forwarding the resulting 3D position to the global visibility manager.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the object pointer in ECX and zero stack parameters (plain ret). Key object fields:
 * - +0x0C (int32_t m_nNodeId): identifier passed to the scene node provider.
 * - +0x10 (ISceneNodeProvider* m_pProvider): polymorphic interface whose vtable slot 43 (+0xAC) implements GetNodePosition(int32_t) returning a 12-byte Vector3 by value.
 * 
 * Algorithm & Side Effects:
 * Pure query with no direct mutations to the receiver object. Allocates a 12-byte stack temporary for Vector3, invokes m_pProvider->GetNodePosition(m_nNodeId) via hidden return-value pointer (sret), then loads the global CVisibilityManager* singleton (0x008885D4) into ECX and calls IsPointInFrustum(const Vector3&) (0x00681E10) with the temporary's address returned in EAX.
 * 
 * Edge Cases & Invariants:
 * Assumes both m_pProvider (+0x10) and the global visibility manager singleton are non-null; no null guards are emitted.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /Oy emits a 41-byte frameless function allocating 0xC bytes on ESP, pushing m_nNodeId and the sret pointer [esp+0x4] before the indirect call [edx+0xAC], forwarding the returned EAX directly as the const Vector3& argument to the callee, and restoring ESP via add esp, 0xC before ret.
 */

#include "je_common.h"

class ISceneNodeProvider {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual Vector3 GetNodePosition(int32_t nNodeId) = 0;
};

class CVisibilityManager {
public:
    bool IsPointInFrustum(const Vector3& vPosition);
};

extern CVisibilityManager* g_pVisibilityManager;

class CAuroraSceneObject {
public:
    unsigned char m_pad00[0x0C];
    int32_t m_nNodeId;
    ISceneNodeProvider* m_pProvider;

    bool IsNodeVisible();
};

bool CAuroraSceneObject::IsNodeVisible() {
    return g_pVisibilityManager->IsPointInFrustum(m_pProvider->GetNodePosition(m_nNodeId));
}
