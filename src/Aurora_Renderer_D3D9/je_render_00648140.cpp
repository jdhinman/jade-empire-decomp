// Function: je_render_00648140
// Address:  0x00648140 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:26:30.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648140
/*
 * Notes:
 * Purpose: Inserts a slice of insertLen bytes from insertText into the heap-allocated, null-terminated C-string owned by the object at byte index insertPos (commonly used in Aurora_Renderer_D3D9.cpp during shader/text preprocessing). Struct layout: offset +0x0 (4 bytes, untouched) is likely a vtable pointer or header metadata field; offset +0x4 (char* m_pBuffer) stores the heap-allocated string buffer, which is replaced in-place with a newly allocated buffer of size (oldLen + insertLen + 1) and explicitly null-terminated at index (oldLen + insertLen). ABI and codegen rationale: __thiscall member function taking (const char* insertText, int insertLen, int insertPos) on the stack and returning with ret 0xc. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), strlen expands inline to the standard pointer-subtraction loop, whereas strncpy is not an intrinsic and emits three __cdecl calls (je_crt_006b2db0) whose stack cleanup is coalesced with operator new[] into a single add esp, 0x28. Writing directly through this->m_pBuffer causes MSVC to reload [ebx+0x4] after the byte-sized null-terminator write (char* aliasing) and after each CRT call, while spilling oldBuffer into the 4-byte local stack slot allocated by push ecx because ebx/ebp/esi/edi are all live across the calls. Edge cases: strlen dereferences m_pBuffer unconditionally before allocation, so callers must ensure m_pBuffer is non-null even though oldBuffer is defensively null-checked prior to delete[] (je_crt_006b423a); insertPos is assumed within [0, oldLen] and insertLen >= 0 with no bounds clamping or out-of-memory guard.
 */

#include "je_common.h"
#include <string.h>

struct ShaderStringBuffer {
    uint32_t m_unk0;
    char* m_pBuffer;

    void sub_00648140(const char* insertText, int insertLen, int insertPos);
};

void ShaderStringBuffer::sub_00648140(const char* insertText, int insertLen, int insertPos) {
    char* oldBuffer = m_pBuffer;
    int oldLen = (int)strlen(oldBuffer);
    m_pBuffer = new char[oldLen + insertLen + 1];
    m_pBuffer[oldLen + insertLen] = '\0';
    strncpy(m_pBuffer, oldBuffer, insertPos);
    strncpy(m_pBuffer + insertPos, insertText, insertLen);
    strncpy(m_pBuffer + insertPos + insertLen, oldBuffer + insertPos, oldLen - insertPos);
    if (oldBuffer != 0) {
        delete[] oldBuffer;
    }
}
