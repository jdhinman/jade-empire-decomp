// Function: je_render_005b5820
// Address:  0x005b5820 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:25:16.350Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5820
/*
 * Notes:
 * Factory wrapper in `Aurora_Renderer_D3D9.cpp` (`CreateAndRegisterAuroraSceneNode`) that allocates/constructs a scene node via a `__cdecl` helper, invokes virtual vtable slot 42 (+0xa8) passing the node to itself, and returns the resulting node pointer.
 * 
 * Calling convention and parameters:
 * - Uses x86 `__cdecl`: single pointer parameter `pDescriptor` passed at `[esp+0x4]` on entry, cleaned up by caller (`ret`).
 * - Returns the newly created `CAuroraSceneNode*` in EAX.
 * 
 * Algorithm and side effects:
 * 1. Loads `pDescriptor` from `[esp+0x4]` into EAX, saves ESI on the stack, pushes `pDescriptor`, and calls `AllocateAuroraSceneNode(pDescriptor)` (`__cdecl`).
 * 2. Caches the returned `CAuroraSceneNode*` from EAX into ESI, loads its vtable pointer `[esi]` into EDX, and cleans up the 4-byte `__cdecl` argument (`add esp, 0x4`).
 * 3. Pushes `pNode` (ESI), sets `this` in ECX to `pNode` (ESI), and dispatches virtual method `RegisterSelf(pNode)` at vtable offset +0xa8 (slot 42).
 * 4. Moves `pNode` from ESI into EAX, restores ESI, and returns.
 * 
 * Edge cases and codegen notes:
 * - Assumes `AllocateAuroraSceneNode` returns a non-null `CAuroraSceneNode*`; no null check is performed before dereferencing its vtable.
 * - Exact 31-byte, 13-instruction MSVC 7.1 `/O2` codegen (`stack_delta=0`).
 */

class CAuroraSceneNode {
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
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void RegisterSelf(CAuroraSceneNode* pNode);
};

extern "C" CAuroraSceneNode* __cdecl AllocateAuroraSceneNode(void* pDescriptor);

extern "C" CAuroraSceneNode* __cdecl CreateAndRegisterAuroraSceneNode(void* pDescriptor) {
    CAuroraSceneNode* pNode = AllocateAuroraSceneNode(pDescriptor);
    pNode->RegisterSelf(pNode);
    return pNode;
}
