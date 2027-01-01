// Function: je_crt_006e0200
// Address:  0x006e0200 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:23.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0200
/*
 * Notes:
 * je_crt_006e0200 is a 17-byte cdecl CRT teardown helper at VA 0x006e0200 with no incoming stack arguments. It reads a process-global pointer, and only when that pointer is non-null it calls the one-argument CRT routine at 0x006b2306, which neighboring matched stubs treat as a free/release helper. A null global is a silent no-op, so the routine is safe to invoke during shutdown even if the guarded object was never allocated or was already cleared. There is no return value; EAX is scratch after the call. Modders hooking this site can skip the guarded free by clearing the global first, or can redirect the callee to log leaked CRT blocks. The pop ecx cleanup is the /O2 void-wrapper form of add esp,4 and must stay paired with a void prototype or the epilogue grows and the match fails. No GS cookie or EH frame is present.
 */

extern void* g_ptr;
extern "C" void callee(void* p);
extern "C" void sub_006e0200(void)
{
    if (g_ptr)
        callee(g_ptr);
}
