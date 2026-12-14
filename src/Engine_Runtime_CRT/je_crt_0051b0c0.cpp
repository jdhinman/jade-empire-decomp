// Function: je_crt_0051b0c0
// Address:  0x0051b0c0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:52.660Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b0c0
/*
 * Notes:
 * SafeDestroyWidget (0x0051b0c0, 16 B) is a null-safe __cdecl helper that invokes virtual slot 3 (vtable offset +0x0c, typically a scalar deleting destructor or Destroy(1)) on the supplied widget pointer.
 * 
 * Parameters & Calling Convention:
 * - pWidget (IGuiDisposable*, [esp+0x04]): nullable pointer to a polymorphic widget/object.
 * - Returns void; caller cleans the 4-byte __cdecl stack argument.
 * 
 * Behavior & Invariants:
 * 1. Loads pWidget into ecx and tests for null.
 * 2. If non-null, reads the vftable pointer [ecx], pushes 1, and calls [eax+0x0c] using __thiscall.
 * 3. If null, returns immediately without dereferencing.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 7-instruction __cdecl null-checked virtual call (mov ecx,[esp+4]; test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax+0xc]; ret) in 16 bytes.
 */

struct IGuiDisposable {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void Destroy(int bRelease);
};

void SafeDestroyWidget(IGuiDisposable* pWidget) {
    if (pWidget != 0) {
        pWidget->Destroy(1);
    }
}
