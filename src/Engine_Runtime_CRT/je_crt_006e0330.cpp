// Function: je_crt_006e0330
// Address:  0x006e0330 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:21:02.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0330
/*
 * Notes:
 * sub_006e0330 is a 10-byte __cdecl free function with no arguments. It sets ECX to the address of a statically allocated global C++ object (an immediate offset, so the object lives in .data/.bss rather than behind a pointer) and tail-jumps into one of that object's non-virtual __thiscall methods. Free-function wrappers around a method of a global singleton are typical of MSVC-era engine code in two places. One is compiler-generated dynamic initializer/destructor thunks registered with atexit (the '`dynamic atexit destructor for g_X'' pattern, which calls the destructor on the global). The other is hand-written C-callable entry points stored in function-pointer tables (shutdown hooks, frame callbacks). Its high address (0x006e0330, near the end of .text where MSVC places static-init and atexit stubs) favours the atexit destructor thunk, so the target is most likely the global's destructor. For modders: the immediate address in this stub identifies the global object's storage; cross-referencing that address finds every user of the singleton.
 */

struct CSubsystemManager
{
    int Shutdown();
};

extern CSubsystemManager g_SubsystemManager;

int ShutdownSubsystemManager()
{
    return g_SubsystemManager.Shutdown();
}
