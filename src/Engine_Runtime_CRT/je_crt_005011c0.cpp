// Function: je_crt_005011c0
// Address:  0x005011c0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:54.179Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005011c0
/*
 * Notes:
 * Role and Subsystem:
 * This 22-byte constructor belongs to a derived UI/runtime node class (`CAuroraDerivedNode`) in the Aurora Engine hierarchy (`0x005011c0`), specializing a base node (`CAuroraBaseNode`) that occupies `0x50` bytes including its virtual function table pointer.
 * 
 * Parameters and Struct Layout:
 * - `this` (`ecx`, preserved across the base constructor call in `esi`): Pointer to the uninitialized `CAuroraDerivedNode` instance.
 * - `m_pVftable` (`+0x00`): Overwritten with the derived class vtable after base construction completes.
 * - `m_nNodeType` (`+0x50`, `unsigned char`): Discriminator byte initialized to `2` to identify this concrete node subtype during runtime dispatch and serialization.
 * 
 * Algorithm and Side Effects:
 * The constructor invokes the base class constructor (`CAuroraBaseNode::CAuroraBaseNode`), installs the derived vtable pointer at offset `+0x00`, sets the subtype tag at `+0x50` to `2`, and returns `this` in `eax` as required by the MSVC `__thiscall` constructor ABI.
 * 
 * Edge Cases and Compiler Codegen:
 * MSVC 7.1 `/O2` saves `esi`, copies `ecx` into `esi` to preserve `this` across the non-inlined base constructor call, emits the vtable store and single-byte immediate store (`mov BYTE PTR [esi+0x50], 2`), restores `esi`, and returns `esi` in `eax` without allocating a stack frame.
 */

class CAuroraBaseNode {
public:
    CAuroraBaseNode();
    virtual void VFunc00();
    unsigned char m_pad04[0x4c];
};

class CAuroraDerivedNode : public CAuroraBaseNode {
public:
    CAuroraDerivedNode();
    virtual void VFunc00();
    unsigned char m_nNodeType;
};

CAuroraDerivedNode::CAuroraDerivedNode() : CAuroraBaseNode() {
    m_nNodeType = 2;
}
