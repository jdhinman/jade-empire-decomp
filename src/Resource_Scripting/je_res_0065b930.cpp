// Function: je_res_0065b930
// Address:  0x0065b930 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:23:38.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b930
/*
 * Notes:
 * Purpose: Polls (or blocks on, when bWait is non-zero) an in-flight asynchronous Win32 overlapped file read on a CExoFileInternal instance in Resource_Scripting.cpp, updating completion state and transferred byte count. Struct layout: CExoFileInternal stores the Win32 file HANDLE m_hFile at +0x04, a pointer to CAsyncReadState m_pAsyncState at +0x0C, and an embedded helper/error-state member at +0x10 (invoking je_crt_00653f10 on fatal I/O errors). CAsyncReadState stores int32_t m_bComplete at +0x00, uint32_t m_nBytesTransferred at +0x08, and the Win32 OVERLAPPED structure at +0x0C. On null m_pAsyncState, the global CExoBase singleton pointer is dereferenced at +0x08 (CExoDebug*) to call assertion handler je_res_006531f0 with line 0x371 (881) and two string literals. ABI and codegen: Non-static __thiscall member function (ecx = this, 1 stack arg bWait, ret 0x4) returning int32_t (0/1). Declaring GetOverlappedResult and GetLastError as extern "C" __declspec(dllimport) __stdcall emits exact indirect IAT calls (call DWORD PTR ds:<addr>) without SEH frames under /EHsc, and MSVC 2003 /O2 tail-merges the return 1 epilogue for the fast-path m_bComplete check and the successful GetOverlappedResult path. Edge cases: Null m_pAsyncState asserts and returns 0; already-complete reads short-circuit and return 1; ERROR_IO_PENDING (0x3e5) and ERROR_IO_INCOMPLETE (0x3e4) return 0 without marking completion so polling continues; all other Win32 errors run the +0x10 member cleanup, set m_bComplete = 1, and return 0.
 */

#include "je_common.h"

extern "C" {
    __declspec(dllimport) int32_t __stdcall GetOverlappedResult(void* hFile, void* lpOverlapped, uint32_t* lpNumberOfBytesTransferred, int32_t bWait);
    __declspec(dllimport) uint32_t __stdcall GetLastError();
}

struct CExoDebug {
    void Assert(int32_t line, const char* file, const char* expr);
};

struct CExoBase {
    uint8_t pad0[0x8];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

struct CAsyncReadState {
    int32_t m_bComplete;
    uint32_t m_unk4;
    uint32_t m_nBytesTransferred;
    uint8_t m_overlapped[0x14];
};

struct CAsyncMember10 {
    void Reset();
};

struct CExoFileInternal {
    uint32_t m_unk0;
    void* m_hFile;
    uint32_t m_unk8;
    CAsyncReadState* m_pAsyncState;
    CAsyncMember10 m_member10;

    int32_t sub_0065b930(int32_t bWait);
};

int32_t CExoFileInternal::sub_0065b930(int32_t bWait) {
    if (m_pAsyncState == 0) {
        g_pExoBase->m_pcExoDebug->Assert(0x371, "Resource_Scripting.cpp", "m_pAsyncState != NULL");
        return 0;
    }
    if (m_pAsyncState->m_bComplete != 0) {
        return 1;
    }
    if (GetOverlappedResult(m_hFile, &m_pAsyncState->m_overlapped, &m_pAsyncState->m_nBytesTransferred, bWait)) {
        m_pAsyncState->m_bComplete = 1;
        return 1;
    }
    uint32_t err = GetLastError();
    if (err != 0x3e5 && err != 0x3e4) {
        m_member10.Reset();
        m_pAsyncState->m_bComplete = 1;
    }
    return 0;
}
