// Function: je_game_0047a080
// Address:  0x0047a080 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:17.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a080
/*
 * Notes:
 * BioWare Aurora Engine return-by-value accessor `CScriptTargetHolder::GetTargetRef()` (21 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Returns a copy of a non-trivial 4-byte handle/reference wrapper (`CTargetRef`, stored at offset `+0x18C`) by value, invoking its inlined copy constructor directly into the caller's hidden return slot (`sret`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CScriptTargetHolder*` instance.
 *   - `+0x18C`: `CTargetRef m_targetRef` — 4-byte handle wrapper with a user-defined self-guarded copy constructor (`if (this != &rhs) m_nId = rhs.m_nId;`).
 * - Hidden `sret` pointer (`[esp+0x4]`): Caller-allocated return buffer for the non-POD `CTargetRef` return value.
 * 
 * Algorithm & Side Effects:
 * 1. Loads the hidden `sret` destination pointer from `[esp+0x4]` into `eax` (which also serves as the ABI return register).
 * 2. Computes `&m_targetRef` in `ecx` via `add ecx, 0x18c`.
 * 3. Executes the inlined copy constructor: if `eax != ecx`, copies the 32-bit handle from `[ecx]` to `[eax]`.
 * 4. Returns `eax` (`sret` pointer) and cleans the 4-byte hidden parameter (`ret 0x4`).
 * 
 * Compiler Codegen:
 * Because `CTargetRef` has a user-defined copy constructor, MSVC 7.1 `/O2 /Oy` passes a hidden `sret` pointer even for a 4-byte struct, keeping `sret` in `eax` and advancing `ecx` in place (`add ecx, 0x18c`) for an exact 7/7 instruction match.
 */

struct CTargetRef
{
    unsigned int m_nId;

    CTargetRef(const CTargetRef& rhs)
    {
        if (this != &rhs)
        {
            m_nId = rhs.m_nId;
        }
    }
};

class CScriptTargetHolder
{
public:
    unsigned char m_pad00[0x18C];
    CTargetRef m_targetRef;

    CTargetRef GetTargetRef();
};

CTargetRef CScriptTargetHolder::GetTargetRef()
{
    return m_targetRef;
}
