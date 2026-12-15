// Function: je_game_00479f00
// Address:  0x00479f00 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:19:33.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479f00
/*
 * Notes:
 * Subsystem & Role:
 * Entity world-space position getter in BioWare_GameLogic.cpp (CGameObject::GetWorldPosition, __thiscall, returns 12-byte CVector3 by value via hidden return-value pointer at [esp+0x4], ret 0x4). Queries an object's virtual transform/spatial node and returns its world position vector, falling back to the origin (0, 0, 0) when no node is attached.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): Polymorphic CGameObject instance; vtable slot 31 (offset +0x7C) dispatches GetTransformNode(), returning a CTransformNode* (or NULL).
 * - Hidden return pointer (stack +0x4): Caller-allocated CVector3* (__$ReturnUdt) populated in place and returned in EAX.
 * - CTransformNode::m_vPosition (+0x40): 12-byte (x, y, z) float vector representing the node's position.
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual GetTransformNode() via vtable+0x7C and checks for non-NULL.
 * 2. If non-NULL, calls GetTransformNode() a second time and copies the three 32-bit floats at offset +0x40 into the hidden return buffer, returning its pointer in EAX.
 * 3. If NULL, zeroes all three floats (0.0f, 0.0f, 0.0f) directly in the hidden return buffer via xor ecx, ecx and returns it in EAX. No object state is modified.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) applies RVO to return CVector3(0.0f, 0.0f, 0.0f), constructing straight into __$ReturnUdt with zero local stack allocation (no sub esp), and preserves this in ESI across both virtual calls.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CTransformNode {
    unsigned char m_pad00[0x40];
    CVector3 m_vPosition;
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual CTransformNode* GetTransformNode();

    CVector3 GetWorldPosition();
};

CVector3 CGameObject::GetWorldPosition() {
    if (GetTransformNode() != 0) {
        return GetTransformNode()->m_vPosition;
    }
    return CVector3(0.0f, 0.0f, 0.0f);
}
