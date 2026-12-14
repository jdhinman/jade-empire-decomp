// Function: je_crt_006dfc20
// Address:  0x006dfc20 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:04.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfc20
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitAudioSubsystemManager in Engine_Runtime_CRT.cpp, registered in the .CRT$XCU startup table. Constructs the global audio subsystem manager in the SoundAPI/Vorbis audio layer (constructor 0x006763C0 sets up SEH frame and initializes embedded audio containers starting at +0x30) before main() executes, and registers its static destructor thunk (0x006E0470) with CRT atexit (0x006B2D68) for orderly teardown during process shutdown.
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (standard CRT _PVFV startup initializer callback).
 * - Target global object: 0x0076CBF0 (CAudioSubsystemManager g_audioSubsystemManager), initialized via __thiscall constructor 0x006763C0.
 * - Teardown callback: 0x006E0470 (DestroyAudioSubsystemManager) registered via CRT atexit (0x006B2D68).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the static object address 0x0076CBF0 into ECX and invokes its __thiscall constructor (0x006763C0).
 * 2. Pushes the teardown thunk 0x006E0470, calls atexit to schedule destruction on exit, cleans the 4-byte cdecl stack slot with pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 22-byte sequence (mov ecx, imm32; call rel32; push imm32; call atexit; pop ecx; ret), using pop ecx instead of add esp, 4 for compact single-argument cdecl stack cleanup.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CAudioSubsystemManager {
public:
    void Construct();
};

extern CAudioSubsystemManager g_audioSubsystemManager;
extern void __cdecl DestroyAudioSubsystemManager();

void __cdecl DynamicInitAudioSubsystemManager() {
    g_audioSubsystemManager.Construct();
    atexit(DestroyAudioSubsystemManager);
}
