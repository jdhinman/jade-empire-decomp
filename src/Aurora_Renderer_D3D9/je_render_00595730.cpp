// Function: je_render_00595730
// Address:  0x00595730 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:24:28.810Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595730
/*
 * Notes:
 * Logs a human-readable crash header and exception description for Jade Empire's Windows SEH crash handler (located alongside the D3D9 renderer/LTI runtime module in Aurora_Renderer_D3D9.cpp). Invoked directly by the top-level SEH filter (HandleStructuredException at 0x005958C0) before copying the faulting CONTEXT record and dumping the call stack.
 * 
 * Parameters & Layout:
 * - pExceptionRecord (const EXCEPTION_RECORD*, passed in ESI via internal linkage):
 *   - +0x00 ExceptionCode (DWORD): Win32/custom exception code.
 *   - +0x14 ExceptionInformation[0]: read/write flag (0 = read, nonzero = write) for EXCEPTION_ACCESS_VIOLATION, or const char* message pointer for custom LTI software exceptions (0x00000A00).
 *   - +0x18 ExceptionInformation[1]: faulting virtual memory address for access violations.
 * 
 * Algorithm & Side Effects:
 * Prints a banner via the variadic crash-log writer (ExceptionLogPrintf at 0x00596CE0), then dispatches on ExceptionCode to log details for EXCEPTION_ACCESS_VIOLATION (0xC0000005), LTI software exceptions (0x00000A00), EXCEPTION_FLT_DIVIDE_BY_ZERO (0xC000008E), EXCEPTION_INT_DIVIDE_BY_ZERO (0xC0000094), or an unknown hexadecimal code, followed by a closing separator line.
 * 
 * Compiler Notes:
 * Because LogExceptionDescription has internal linkage (static __declspec(noinline)) and is only called within this translation unit, MSVC 7.1 (/O2) synthesizes a custom register ABI passing pExceptionRecord in ESI with zero stack parameters, coalesces the initial five cdecl pushes into a single add esp, 0x14, lowers the switch to a balanced binary compare tree, and tail-duplicates the closing banner call with pop ecx; ret in each branch.
 */

#include <windows.h>

extern "C" void ExceptionLogPrintf(const char* fmt, ...);
extern "C" void DumpExceptionStack();

static CONTEXT g_ExceptionContext;

enum {
    LTI_SOFTWARE_EXCEPTION_CODE = 0x00000A00
};

static __declspec(noinline) void LogExceptionDescription(const EXCEPTION_RECORD* pExceptionRecord)
{
    ExceptionLogPrintf("\n\n");
    ExceptionLogPrintf("============================================================================\n");
    ExceptionLogPrintf("Exception Handler Invoked!\n");
    ExceptionLogPrintf("============================================================================\n");
    ExceptionLogPrintf("Description:\n");

    switch (pExceptionRecord->ExceptionCode)
    {
    case EXCEPTION_ACCESS_VIOLATION:
        ExceptionLogPrintf("  Access Violation: ");
        if (pExceptionRecord->ExceptionInformation[0] == 0)
        {
            ExceptionLogPrintf("Attempt to read address: 0x%08X\n", pExceptionRecord->ExceptionInformation[1]);
        }
        else
        {
            ExceptionLogPrintf("Attempt to write address: 0x%08X\n", pExceptionRecord->ExceptionInformation[1]);
        }
        break;

    case LTI_SOFTWARE_EXCEPTION_CODE:
        ExceptionLogPrintf("  LTI Software Exception: %s\n", (const char*)pExceptionRecord->ExceptionInformation[0]);
        break;

    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        ExceptionLogPrintf("  Floating Point Divide-By-Zero\n");
        break;

    case EXCEPTION_INT_DIVIDE_BY_ZERO:
        ExceptionLogPrintf("  Integer Divide-By-Zero\n");
        break;

    default:
        ExceptionLogPrintf("  Unknown Exception: code=0x%08X\n", pExceptionRecord->ExceptionCode);
        break;
    }

    ExceptionLogPrintf("============================================================================\n");
}

long __cdecl HandleStructuredException(EXCEPTION_POINTERS* pExceptionPointers)
{
    LogExceptionDescription(pExceptionPointers->ExceptionRecord);
    g_ExceptionContext = *pExceptionPointers->ContextRecord;
    ExceptionLogPrintf("Stack Dump:\n");
    DumpExceptionStack();
    return (pExceptionPointers->ExceptionRecord->ExceptionCode == LTI_SOFTWARE_EXCEPTION_CODE)
        ? EXCEPTION_CONTINUE_EXECUTION
        : EXCEPTION_CONTINUE_SEARCH;
}
