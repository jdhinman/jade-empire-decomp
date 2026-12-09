// Function: je_render_0063e1b0
// Address:  0x0063e1b0 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:57:26.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e1b0
/*
 * Notes:
 * Member function CBufferPool::LockRange(int nHandle, int nOffset, int nSize, int nFlags) in the graphics/render buffer subsystem (0x0063e1b0, 199 bytes, __thiscall, 0x10-byte local frame).
 * 
 * Role and Algorithm:
 * Locks a byte range inside either a dynamic (high bit set: nHandle & 0x80000000) or static (high bit clear) GPU/CPU shadow buffer and returns a pointer to base + nOffset. Returns NULL immediately if nHandle == -1.
 * - Dynamic path (nHandle & 0x80000000): strips the sign bit (nIndex = nHandle & 0x7fffffff). If m_pDynamicDirtyFlags[nIndex] (array pointer at offset 0x10) is non-zero, constructs a 16-byte SBufferLockRecord { nHandle, nFlags, nOffset, (nSize != 0 ? nSize : m_pDynamicSizes[nIndex]) } (sizes at offset 0x18) on the stack and queues it into g_BufferLockQueue (0x007ee1dc) via PushRecord (0x0063d730). Returns m_pDynamicBases[nIndex] + nOffset (bases at offset 0x1C).
 * - Static path (high bit clear): mirrors the dynamic path using m_pStaticDirtyFlags (offset 0x30), m_pStaticSizes (offset 0x38), and m_pStaticBases (offset 0x44) indexed directly by nHandle.
 * 
 * Compiler Codegen Notes:
 * Testing (nHandle & 0x80000000) causes MSVC 7.1 to emit test esi, esi / jns rather than jge. Both branches share the same 16-byte SBufferLockRecord stack slot, and ebp is shrink-wrapped strictly inside the dynamic path.
 */

struct SBufferLockRecord {
    int m_nHandle;
    int m_nFlags;
    int m_nOffset;
    int m_nSize;
};

class CBufferLockQueue {
public:
    void PushRecord(SBufferLockRecord* pRecord);
};

extern CBufferLockQueue g_BufferLockQueue;

class CBufferPool {
public:
    unsigned char m_pad00[0x10];
    int* m_pDynamicDirtyFlags;
    unsigned char m_pad14[0x4];
    int* m_pDynamicSizes;
    char** m_pDynamicBases;
    unsigned char m_pad20[0x10];
    int* m_pStaticDirtyFlags;
    unsigned char m_pad34[0x4];
    int* m_pStaticSizes;
    unsigned char m_pad3C[0x8];
    char** m_pStaticBases;

    char* LockRange(int nHandle, int nOffset, int nSize, int nFlags);
};

char* CBufferPool::LockRange(int nHandle, int nOffset, int nSize, int nFlags) {
    if (nHandle == -1) {
        return 0;
    }

    if (nHandle & 0x80000000) {
        int nIndex = nHandle & 0x7fffffff;
        if (m_pDynamicDirtyFlags[nIndex] != 0) {
            SBufferLockRecord rec;
            rec.m_nHandle = nHandle;
            rec.m_nFlags = nFlags;
            rec.m_nOffset = nOffset;
            if (nSize != 0) {
                rec.m_nSize = nSize;
            } else {
                rec.m_nSize = m_pDynamicSizes[nIndex];
            }
            g_BufferLockQueue.PushRecord(&rec);
        }
        return m_pDynamicBases[nIndex] + nOffset;
    } else {
        if (m_pStaticDirtyFlags[nHandle] != 0) {
            SBufferLockRecord rec;
            rec.m_nHandle = nHandle;
            rec.m_nFlags = nFlags;
            rec.m_nOffset = nOffset;
            if (nSize != 0) {
                rec.m_nSize = nSize;
            } else {
                rec.m_nSize = m_pStaticSizes[nHandle];
            }
            g_BufferLockQueue.PushRecord(&rec);
        }
        return m_pStaticBases[nHandle] + nOffset;
    }
}
