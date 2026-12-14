// Function: je_crt_006df730
// Address:  0x006df730 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:06:45.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df730
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk (Engine_Runtime_CRT.cpp) registered in the .CRT$XCU startup table. Constructs the static global script object/string state instance at 0x0076C994 before main() executes and registers its corresponding destructor thunk (0x006E0340) with CRT atexit (0x006B2D68) for orderly teardown on process exit.
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (standard CRT _PVFV initializer callback).
 * - Target global instance: 0x0076C994 (constructed via __thiscall constructor 0x00497F50, which initializes an embedded CExoString at +0x00, sets an object/index field at +0x0C to 0xFFFFFFFF, and sets a state/flag dword at +0x10 to 1).
 * - Teardown callback: 0x006E0340 passed to CRT atexit (0x006B2D68).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the address of the global CScriptGlobalState object into ECX and invokes its default constructor.
 * 2. Pushes the static destructor thunk address onto the stack, calls atexit to schedule destruction during CRT shutdown, cleans the 4-byte cdecl argument via pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the compact 22-byte sequence (mov ecx, imm32; call rel32; push imm32; call atexit; pop ecx; ret), using pop ecx instead of add esp, 4 to save 2 bytes on a single-argument cdecl tail cleanup.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CScriptGlobalState {
public:
    void Construct();
};

extern CScriptGlobalState g_scriptGlobalState;
extern void __cdecl DestroyScriptGlobalState();

void __cdecl DynamicInitScriptGlobalState() {
    g_scriptGlobalState.Construct();
    atexit(DestroyScriptGlobalState);
}
