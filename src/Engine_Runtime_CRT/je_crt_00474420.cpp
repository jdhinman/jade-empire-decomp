// Function: je_crt_00474420
// Address:  0x00474420 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:52.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00474420
/*
 * Notes:
 * DispatchTargetVirtualAction is a thin __cdecl C-linkage adapter trampoline that forwards a payload pointer to a virtual method on a CActionTarget instance. It accepts two 32-bit stack parameters: pPayload at [esp+0x4] and pTarget at [esp+0x8], leaving stack cleanup to the caller (ret).
 * 
 * The function loads pTarget into ecx as the __thiscall object pointer, loads pPayload into edx, dereferences pTarget's vtable pointer into eax, pushes pPayload onto the stack, and invokes CActionTarget::OnAction at vtable offset +0x114 (slot 69). No null check is performed on pTarget.
 * 
 * Under MSVC 7.1 /O2, loading pTarget into ecx and pPayload into edx directly from the stack parameters emits the exact 6-instruction trampoline sequence (mov ecx, [esp+0x8]; mov edx, [esp+0x4]; mov eax, [ecx]; push edx; call [eax+0x114]; ret) matching all 18 bytes.
 */

#define VPAD4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#define VPAD16(p) VPAD4(p##a) VPAD4(p##b) VPAD4(p##c) VPAD4(p##d)

class CActionTarget {
public:
    VPAD16(v0) VPAD16(v1) VPAD16(v2) VPAD16(v3)
    VPAD4(v4)
    virtual void VFunc110();
    virtual void OnAction(void* pPayload);
};

void __cdecl DispatchTargetVirtualAction(void* pPayload, CActionTarget* pTarget) {
    pTarget->OnAction(pPayload);
}
