// Function: je_game_004f5150
// Address:  0x004f5150 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:25:08.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5150
/*
 * Notes:
 * CGamePlaceableObject::SetPosition (in BioWare_GameLogic.cpp, VA 0x004F5150) updates the world-space position of an embedded CSoundSource spatial component and propagates the resulting position to the object's attached visual representation when present.
 * 
 * Struct layout (CGamePlaceableObject, __thiscall):
 * - +0x40 (m_soundSource): embedded CSoundSource subobject containing m_pOwner (+0x00) and Vector3 m_vPosition (+0x04, i.e., +0x44 relative to the parent object).
 * - +0x300 (m_pVisualObject): pointer to a polymorphic CAuroraVisualObject whose vtable exposes virtual SetPosition(const Vector3&) at offset +0x40 (slot index 16).
 * 
 * Parameters & ABI:
 * - __thiscall (ECX = this, callee cleans 4 bytes via ret 0x4), with a 12-byte local stack frame (sub esp, 0xC) holding a temporary Vector3 copy.
 * - vPos ([esp+0x4] on entry): const reference to the target world-space Vector3 position.
 * 
 * Algorithm & side effects:
 * 1. Calls CSoundSource::SetPosition(vPos) (0x004E2780) on &m_soundSource (this + 0x40), which archives the previous position and updates m_vPosition (+0x44).
 * 2. Checks whether m_pVisualObject (+0x300) is non-null. If present, copies m_soundSource.GetPosition() (12 bytes at +0x44..+0x4F) into a local stack Vector3 and passes its address to m_pVisualObject->SetPosition().
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) preserves esi (this), loads the 3 floats of m_vPosition via lea ecx, [esi+0x44] into edx/eax/ecx, interleaves the stores to [esp+0x4..0xC] with loading m_pVisualObject and its vtable, and dispatches call DWORD PTR [edx+0x40].
 */

#include "je_common.h"

class CAuroraVisualObject {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void SetPosition(const Vector3& vPos);
};

class CSoundSource {
public:
    void* m_pOwner;
    Vector3 m_vPosition;

    void SetPosition(const Vector3& vPos);
    Vector3 GetPosition() const { return m_vPosition; }
};

class CGamePlaceableObject {
public:
    uint8_t m_pad00[0x40];
    CSoundSource m_soundSource;
    uint8_t m_pad50[0x2B0];
    CAuroraVisualObject* m_pVisualObject;

    void SetPosition(const Vector3& vPos);
};

void CGamePlaceableObject::SetPosition(const Vector3& vPos) {
    m_soundSource.SetPosition(vPos);
    if (m_pVisualObject != 0) {
        m_pVisualObject->SetPosition(m_soundSource.GetPosition());
    }
}
