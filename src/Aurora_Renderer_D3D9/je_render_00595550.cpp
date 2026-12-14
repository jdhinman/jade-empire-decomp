// Function: je_render_00595550
// Address:  0x00595550 (479 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:35:35.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595550
/*
 * Notes:
 * Walks and formats the crash call stack using Win32 DbgHelp APIs (StackWalk64, SymGetLineFromAddr64, SymGetModuleInfo64) and writes each frame to the engine crash log (Aurora_Renderer_D3D9.cpp).
 * 
 * Global State & Struct Layouts:
 * - g_ctxCrashContext (0x76d740): Win32 CONTEXT captured at exception time (Ebp at +0xb4, Eip at +0xb8, Esp at +0xc4).
 * - g_hCrashProcess (0x76da0c) and g_hCrashThread (0x76da10): Process and thread handles for DbgHelp symbol resolution.
 * - Local structs: SStackFrame64 (0x108 bytes, 8-byte aligned -> and esp,-8), SImageHlpLine64 (0x18 bytes), SImageHlpModule64 (0x688 bytes, ModuleName at +0x24, triggering /GS stack cookie).
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes SStackFrame64 and seeds AddrPC, AddrFrame, and AddrStack from g_ctxCrashContext.Eip/Ebp/Esp with AddrModeFlat (3).
 * 2. Loops over StackWalk64(IMAGE_FILE_MACHINE_I386, g_hCrashProcess, g_hCrashThread, &frame, &g_ctxCrashContext, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL):
 *    - Resolves source file/line via SymGetLineFromAddr64 and module name via SymGetModuleInfo64.
 *    - Prints "  [%s]: " (or "  [Unknown Module]: "), followed by "%s(%i)\n" if line info succeeded or "0x%016x\n" otherwise, incrementing nFrames.
 * 3. If nFrames == 0, prints "  Unable to obtain call stack info.\n", then prints the closing separator banner.
 */

#include "je_common.h"
#include <windows.h>
#include <string.h>

struct SAddress64 {
    uint64_t Offset;
    WORD Segment;
    DWORD Mode;
};

struct SKDHelp64 {
    uint64_t Thread;
    DWORD ThCallbackStack;
    DWORD ThCallbackBStore;
    DWORD NextCallback;
    DWORD FramePointer;
    uint64_t KiCallUserMode;
    uint64_t KeUserCallbackDispatcher;
    uint64_t SystemRangeStart;
    uint64_t Reserved[8];
};

struct SStackFrame64 {
    SAddress64 AddrPC;
    SAddress64 AddrReturn;
    SAddress64 AddrFrame;
    SAddress64 AddrStack;
    SAddress64 AddrBStore;
    PVOID FuncTableEntry;
    uint64_t Params[4];
    BOOL Far;
    BOOL Virtual;
    uint64_t Reserved[3];
    SKDHelp64 KdHelp;
};

struct SImageHlpLine64 {
    DWORD SizeOfStruct;
    PVOID Key;
    DWORD LineNumber;
    PCHAR FileName;
    uint64_t Address;
};

struct SImageHlpModule64 {
    DWORD SizeOfStruct;
    uint64_t BaseOfImage;
    DWORD ImageSize;
    DWORD TimeDateStamp;
    DWORD CheckSum;
    DWORD NumSyms;
    DWORD SymType;
    CHAR ModuleName[32];
    CHAR ImageName[256];
    CHAR LoadedImageName[256];
    CHAR LoadedPdbName[256];
    DWORD CVSig;
    CHAR CVData[780];
    DWORD PdbSig;
    GUID PdbSig70;
    DWORD PdbAge;
    BOOL PdbUnmatched;
    BOOL DbgUnmatched;
    BOOL LineNumbers;
    BOOL GlobalSymbols;
    BOOL TypeInfo;
    BOOL SourceIndexed;
    BOOL Publics;
};

typedef BOOL (__stdcall *PFN_READ_PROCESS_MEMORY64)(HANDLE, uint64_t, PVOID, DWORD, LPDWORD);
typedef PVOID (__stdcall *PFN_FUNCTION_TABLE_ACCESS64)(HANDLE, uint64_t);
typedef uint64_t (__stdcall *PFN_GET_MODULE_BASE64)(HANDLE, uint64_t);
typedef uint64_t (__stdcall *PFN_TRANSLATE_ADDRESS64)(HANDLE, HANDLE, SAddress64*);

extern "C" {
__declspec(dllimport) BOOL __stdcall StackWalk64(
    DWORD MachineType, HANDLE hProcess, HANDLE hThread,
    SStackFrame64* StackFrame, PVOID ContextRecord,
    PFN_READ_PROCESS_MEMORY64 ReadMemoryRoutine,
    PFN_FUNCTION_TABLE_ACCESS64 FunctionTableAccessRoutine,
    PFN_GET_MODULE_BASE64 GetModuleBaseRoutine,
    PFN_TRANSLATE_ADDRESS64 TranslateAddress);
__declspec(dllimport) PVOID __stdcall SymFunctionTableAccess64(HANDLE hProcess, uint64_t AddrBase);
__declspec(dllimport) uint64_t __stdcall SymGetModuleBase64(HANDLE hProcess, uint64_t qwAddr);
__declspec(dllimport) BOOL __stdcall SymGetLineFromAddr64(HANDLE hProcess, uint64_t qwAddr, PDWORD pdwDisplacement, SImageHlpLine64* Line64);
__declspec(dllimport) BOOL __stdcall SymGetModuleInfo64(HANDLE hProcess, uint64_t qwAddr, SImageHlpModule64* ModuleInfo);
}

extern CONTEXT g_ctxCrashContext;
extern HANDLE g_hCrashProcess;
extern HANDLE g_hCrashThread;
extern void CrashLogPrintf(const char* szFormat, ...);

void DumpCrashCallStack() {
    int nFrames = 0;
    SStackFrame64 frame;
    memset(&frame, 0, sizeof(frame));
    frame.AddrPC.Offset = g_ctxCrashContext.Eip;
    frame.AddrPC.Mode = 3;
    frame.AddrFrame.Offset = g_ctxCrashContext.Ebp;
    frame.AddrFrame.Mode = 3;
    frame.AddrStack.Offset = g_ctxCrashContext.Esp;
    frame.AddrStack.Mode = 3;
    while (StackWalk64(0x14c, g_hCrashProcess, g_hCrashThread, &frame, &g_ctxCrashContext,
                       NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL)) {
        uint64_t qwAddr = frame.AddrPC.Offset;
        DWORD dwDisp;
        SImageHlpLine64 line;
        memset(&line, 0, sizeof(line));
        line.SizeOfStruct = sizeof(line);
        BOOL bHasLine = SymGetLineFromAddr64(g_hCrashProcess, qwAddr, &dwDisp, &line);

        SImageHlpModule64 modInfo;
        memset(&modInfo, 0, sizeof(modInfo));
        modInfo.SizeOfStruct = sizeof(modInfo);
        if (SymGetModuleInfo64(g_hCrashProcess, qwAddr, &modInfo)) {
            CrashLogPrintf("  [%s]: ", modInfo.ModuleName);
        } else {
            CrashLogPrintf("  [Unknown Module]: ");
        }

        if (bHasLine) {
            CrashLogPrintf("%s(%i)\n", line.FileName, line.LineNumber);
        } else {
            CrashLogPrintf("0x%016x\n", qwAddr);
        }
        nFrames++;
    }

    if (nFrames == 0) {
        CrashLogPrintf("  Unable to obtain call stack info.\n");
    }
    CrashLogPrintf("================================================");
}
