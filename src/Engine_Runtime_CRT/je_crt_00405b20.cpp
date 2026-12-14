// Function: je_crt_00405b20
// Address:  0x00405b20 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:54.687Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00405b20
/*
 * Notes:
 * CObjectHandle::SetOwner binds a new owner pointer to an 8-byte object reference handle while invalidating its cached handle ID to -1 (0xffffffff).
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CObjectHandle instance.
 * - pOwner ([esp+0x04]): new owner pointer stored at +0x00.
 * - this+0x00 (m_pOwner): pointer to the referenced object.
 * - this+0x04 (m_nHandleId): cached 32-bit handle index invalidated to -1.
 * 
 * Algorithm and side effects:
 * Loads pOwner into eax, writes -1 (0xffffffff) to [ecx+0x04], writes pOwner to [ecx+0x00], and returns cleaning up 4 bytes of stack arguments.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to four instructions (mov eax,[esp+4]; mov DWORD PTR [ecx+4],0xffffffff; mov [ecx],eax; ret 4), totaling 16 bytes.
 */

struct CObjectHandle {
    void* m_pOwner;
    int m_nHandleId;

    void SetOwner(void* pOwner);
};

void CObjectHandle::SetOwner(void* pOwner) {
    m_nHandleId = -1;
    m_pOwner = pOwner;
}
