// Function: je_crt_0051a260
// Address:  0x0051a260 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:18:31.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a260
/*
 * Notes:
 * Derived scene-node constructor (`CAurMeshNode::CAurMeshNode`) in `Engine_Runtime_CRT.cpp` (VA 0x0051a260, 39 bytes), invoked by callers at 0x00555a70, 0x0056eb40, and 0x0056ed80 when instantiating derived Aurora node objects.
 * 
 * Calling convention & layout: Standard `__thiscall` constructor (`this` in `ECX`, returning `this` in `EAX`) taking one 32-bit stack parameter (`nNodeId`) and cleaning 4 bytes (`ret 0x4`). The object layout begins with the polymorphic vtable pointer at `+0x0`, a 32-bit node flags bitfield `m_nNodeFlags` at `+0x48` (within `CAurNodeBase`), and a derived pointer field `m_pMeshData` at `+0xd4` (total size at least `0xd8` bytes).
 * 
 * Algorithm & side effects: Saves `this` in `ESI`, forwards `nNodeId` to the out-of-line root base constructor `CAurNodeBase::CAurNodeBase(uint32_t)` (VA 0x0051d150), then runs the inlined intermediate base constructor (`CAurAnimNodeBase`) which sets bit `0x200` in `m_nNodeFlags` (`+0x48`). It then installs the derived class vtable (VA 0x006f65c8) at `[this+0x0]`, initializes `m_pMeshData` (`[this+0xd4]`) to `0`, restores `ESI`, and returns `this` in `EAX`.
 * 
 * Edge cases & invariants: No dynamic allocation or throwing operations occur in the derived body itself, so no local SEH frame is required. All base-class invariants are established by `0x0051d150` prior to setting flag bit `0x200`.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), `m_nNodeFlags |= 0x200` on a 32-bit integer at `+0x48` is narrowed to the shorter 4-byte instruction `or BYTE PTR [esi+0x49], 0x2`. Because the flag update belongs to an inlined intermediate base class constructor, it is emitted strictly before `mov DWORD PTR [esi], <vtable>` installs the final derived vtable.
 */

#include "je_common.h"

class CAurNodeBase {
public:
    uint8_t m_aPad04[0x44];
    uint32_t m_nNodeFlags;
    uint8_t m_aPad4C[0x88];

    CAurNodeBase(uint32_t nNodeId);
    virtual ~CAurNodeBase();
};

class CAurAnimNodeBase : public CAurNodeBase {
public:
    CAurAnimNodeBase(uint32_t nNodeId) : CAurNodeBase(nNodeId) {
        m_nNodeFlags |= 0x200;
    }
};

class CAurMeshNode : public CAurAnimNodeBase {
public:
    void* m_pMeshData;

    CAurMeshNode(uint32_t nNodeId);
    virtual ~CAurMeshNode();
};

CAurMeshNode::CAurMeshNode(uint32_t nNodeId)
    : CAurAnimNodeBase(nNodeId) {
    m_pMeshData = 0;
}
