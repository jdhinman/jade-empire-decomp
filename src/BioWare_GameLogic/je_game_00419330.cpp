// Function: je_game_00419330
// Address:  0x00419330 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:39.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419330
/*
 * Notes:
 * BioWare Aurora Engine object proxy forwarding method `CObjectProxyWrapper::GetPosition()` (20 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Thin delegation wrapper on a game object container/proxy that forwards a struct-by-value virtual query (such as a 3D `CObjectVector` position or non-POD value object) to an inner sub-object interface pointer stored at offset `+0x38`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CObjectProxyWrapper*` instance.
 *   - `+0x38`: `CSubObjectInterface* m_pSubObject` (virtual table slot 13 at `+0x34` implements the delegated getter).
 * - Hidden sret pointer (`[esp+0x4]` on entry, `[esp+0x8]` after `push esi`): Caller-allocated return buffer for the value-returned struct (`> 8` bytes or non-POD).
 * 
 * Algorithm & Side Effects:
 * 1. Dereferences `m_pSubObject` from `[ecx+0x38]` into `ecx` and loads its vtable pointer into `eax`.
 * 2. Saves `esi`, loads the hidden sret destination pointer into `esi`, and pushes it as the sret argument for the virtual call.
 * 3. Calls `m_pSubObject->GetPosition()` via `call DWORD PTR [eax+0x34]`.
 * 4. Returns the hidden sret pointer in `eax`, restores `esi`, and cleans up the 4-byte hidden parameter (`ret 0x4`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` forwards the caller's hidden sret pointer directly to the inner virtual call (copy elision / return-slot forwarding) so no temporary copy is constructed on the stack.
 */

struct CObjectVector
{
    float m_fX;
    float m_fY;
    float m_fZ;
};

class CSubObjectInterface
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual CObjectVector GetPosition();
};

class CObjectProxyWrapper
{
public:
    unsigned char m_pad00[0x38];
    CSubObjectInterface* m_pSubObject;

    CObjectVector GetPosition();
};

CObjectVector CObjectProxyWrapper::GetPosition()
{
    return m_pSubObject->GetPosition();
}
