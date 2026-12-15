// Function: je_game_004e2780
// Address:  0x004e2780 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:33:19.135Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e2780
/*
 * Notes:
 * CObjectTransform::SetPosition(const Vector3& vNewPosition) updates an object's world-space position vector, archives the previous position, and synchronizes the owning CGameObject's 3D sound source when present (BioWare_GameLogic.cpp, VA 0x004e2780, 75 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CObjectTransform` spatial state subobject:
 *   - `+0x00` (`CGameObject* m_pOwner`): back-pointer to the owning game object (may be NULL for detached transforms).
 *   - `+0x04` (`Vector3 m_vPosition`): current 3D world position (`x, y, z` floats, 12 bytes).
 *   - `+0x1c` (`Vector3 m_vPreviousPosition`): previous 3D world position archived before overwriting `m_vPosition`.
 * - `vNewPosition` (`[esp+0x4]`, `const Vector3&`): reference to the new 3D position.
 * 
 * Algorithm & Side Effects:
 * 1. Copies `m_vPosition` (`+0x04..+0x0f`) into `m_vPreviousPosition` (`+0x1c..+0x27`).
 * 2. Copies `vNewPosition` into `m_vPosition` (`+0x04..+0x0f`).
 * 3. If `m_pOwner != NULL`, invokes virtual method `CGameObject::HasSoundObject()` at vtable offset `+0x70` (slot 28).
 * 4. If the owner has an attached sound object, calls `CGameObject::SoundObject_UpdateSoundSourcePosition()` (VA 0x004e2680, verified via assertion in `cgameobject.h`) to propagate the updated position to the audio engine.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` expands both 12-byte `Vector3` POD assignments into inline 3-DWORD load/store sequences using `esi` for `this`, `eax` for `&m_vPosition`, `ecx` for `&m_vPreviousPosition` and `vNewPosition`, and `edi`/`edx` as transfer registers, matching all 31 instructions verbatim.
 */

#include "je_common.h"

class CGameObject {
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
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual int32_t HasSoundObject();

    void SoundObject_UpdateSoundSourcePosition();
};

class CObjectTransform {
public:
    CGameObject* m_pOwner;
    Vector3 m_vPosition;
    unsigned char m_pad10[0xc];
    Vector3 m_vPreviousPosition;

    void SetPosition(const Vector3& vNewPosition);
};

void CObjectTransform::SetPosition(const Vector3& vNewPosition) {
    m_vPreviousPosition = m_vPosition;
    m_vPosition = vNewPosition;
    if (m_pOwner != 0 && m_pOwner->HasSoundObject()) {
        m_pOwner->SoundObject_UpdateSoundSourcePosition();
    }
}
