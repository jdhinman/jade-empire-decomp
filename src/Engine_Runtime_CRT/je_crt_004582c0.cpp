// Function: je_crt_004582c0
// Address:  0x004582c0 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:12.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004582c0
/*
 * Notes:
 * Purpose: Replaces the owned polymorphic animation/resource node stored at offset +0x48 of the host object with a newly allocated 0x58-byte derived node (type tag 9 at +0x50) and optionally initializes it from a resource reference.
 * 
 * Struct layout & vtable offsets:
 * - Host object (`this` in ECX): `+0x48` (`CAnimNodeBase* m_pNode`) holds the owned node pointer.
 * - `CAnimNodeBase` (0x50 bytes): vtable pointer at `+0x00`, vtable slot 1 (`+0x04`) is the virtual scalar deleting destructor (invoked with flag `1`), and vtable slot 6 (`+0x18`) is the resource loader taking `(CResRef, int)` by value.
 * - `CAnimNodeDerived` (0x58 bytes): inherits from `CAnimNodeBase` (`je_anim_004fede0`), installs its own vtable at `+0x00`, and sets the 1-byte node type tag at `+0x50` to `0x9`.
 * 
 * ABI & codegen rationale:
 * - Standard `__thiscall` member function (`ret 0x8`) receiving `const CExoResRef&` (`[esp+0x1c]`) and an `int` parameter (`[esp+0x20]`).
 * - Under `/EHsc`, `new CAnimNodeDerived()` installs an `fs:0x0` SEH frame with EH state `0` around the external `CAnimNodeBase::CAnimNodeBase()` call so memory allocated by `operator new(0x58)` (`je_crt_006b27aa`) is freed if construction throws.
 * - `CExoResRef::IsValid()` (`je_res_00654ed0`) returns a 32-bit integer tested via `test eax, eax`; when non-zero, the 16-byte `CResRef` is copied onto the stack as four 32-bit moves before calling `[vftable+0x18]`.
 * 
 * Edge cases & modding caveats:
 * - If `m_pNode` is null, deletion is skipped cleanly.
 * - If `operator new(0x58)` returns null, `m_pNode` becomes null; however, if `resRef.IsValid()` is still true, dereferencing `m_pNode` to dispatch `[vftable+0x18]` would null-dereference (matches original engine behavior).
 * - Modders changing the node type ID (`0x9`) or derived size (`0x58`) must keep the base constructor (`je_anim_004fede0`) and virtual table slots (`+0x04`, `+0x18`) aligned with the rest of the animation subsystem.
 */

#include "je_common.h"

struct CExoResRef : public CResRef {
    int IsValid() const;
};

class CAnimNodeBase {
public:
    uint8_t m_pad04[0x4c];

    CAnimNodeBase();
    virtual void VFunc0();
    virtual ~CAnimNodeBase();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void LoadResource(CResRef resRef, int nParam);
};

class CAnimNodeDerived : public CAnimNodeBase {
public:
    uint8_t m_nType;
    uint8_t m_pad51[7];

    CAnimNodeDerived() : CAnimNodeBase() {
        m_nType = 9;
    }
    virtual ~CAnimNodeDerived();
};

class CAnimController {
public:
    uint8_t m_pad00[0x48];
    CAnimNodeBase* m_pNode;

    void sub_004582c0(const CExoResRef& resRef, int nParam);
};

void CAnimController::sub_004582c0(const CExoResRef& resRef, int nParam) {
    if (m_pNode != 0) {
        delete m_pNode;
    }
    m_pNode = new CAnimNodeDerived();
    if (resRef.IsValid()) {
        m_pNode->LoadResource(resRef, nParam);
    }
}
