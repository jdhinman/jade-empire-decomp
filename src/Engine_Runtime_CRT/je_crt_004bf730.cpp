// Function: je_crt_004bf730
// Address:  0x004bf730 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:21:01.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bf730
/*
 * Notes:
 * sub_004bf730 is a 9-byte __cdecl callback thunk in the runtime/CRT TU. Its signature has three stack arguments. The first two (likely a sender/source pointer and an event code or message, as in a typical C callback signature) are ignored. The third, at [esp+0xc], is a context or user-data pointer that is really a C++ object. The thunk loads that pointer into ECX and tail-jumps directly into a non-virtual __thiscall member function that takes no stack arguments. Because the member pops nothing and cdecl leaves cleanup to the caller, the jump is stack-neutral and needs no frame. This is the standard way BioWare-era code bridged C-style callback registrations (timers, file/stream completion, UI or input event hooks, sound callbacks) to C++ objects: register the thunk with 'this' as the user-data argument. Modders can locate the registration site by searching for pushes of this function's address; whatever is passed as the third argument there is the receiving object. The target method can be hooked directly to intercept the event.
 */

struct CCallbackTarget
{
    int OnCallback();
};

int CallbackThunk(void* pSender, int nEvent, CCallbackTarget* pTarget)
{
    return pTarget->OnCallback();
}
