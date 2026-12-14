// Function: je_crt_0051c370
// Address:  0x0051c370 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:07:14.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c370
/*
 * Notes:
 * HideSystemPointer (0x0051c370, 17 B) repeatedly invokes the Win32 __stdcall pointer visibility API imported at IAT slot 0x006e1268 with argument 0 (hide) until its internal display reference counter drops below zero.
 * 
 * Parameters & Calling Convention:
 * - Takes no parameters (__cdecl) and returns void.
 * - Calls Win32 __stdcall function pointer g_pfnShowSystemPointer (IAT 0x006e1268) returning the updated integer display count in eax.
 * 
 * Behavior & Invariants:
 * 1. Loops calling g_pfnShowSystemPointer(0) as long as the returned display count is >= 0.
 * 2. Terminates as soon as the return value is negative (< 0), guaranteeing the OS pointer is hidden regardless of prior show-count nesting.
 * 3. Preserves esi across the loop while hoisting the IAT function pointer load outside the loop body.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 hoists mov esi, dword ptr [iat] before the loop and emits a tight 4-instruction do-while body (push 0; call esi; test eax,eax; jge), matching all 8 instructions in 17 bytes.
 */

extern "C" __declspec(dllimport) int __stdcall ShowSystemPointer(int bShow);

void HideSystemPointer() {
    while (ShowSystemPointer(0) >= 0) {
    }
}
