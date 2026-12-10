// Function: je_render_006035d0
// Address:  0x006035d0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:02:08.925Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006035d0
/*
 * Notes:
 * CAurBufferList::RemoveAndDeleteBuffer searches a dynamic pointer array (m_aBuffers at offset +0x214: m_pElements at +0x214, m_nCount at +0x218) in the Aurora D3D9 renderer for a specific SRenderBuffer pointer, compacts the remaining entries in place, and frees the removed buffer.
 * 
 * Parameters: SRenderBuffer* pBuffer (element to remove and delete).
 * 
 * Algorithm: iterates i from 0 while i < m_aBuffers.m_nCount comparing pBuffer == m_aBuffers.m_pElements[i]. Upon finding a match, it invokes the inlined RemoveAt(i) helper, which decrements m_nCount and shifts elements m_pElements[nIndex + 1 .. m_nCount] left by one slot, then frees pBuffer via operator delete and returns immediately. If pBuffer is not present, returns without modifying the array.
 * 
 * Under MSVC 7.1 /O2, placing pBuffer on the left-hand side of == reproduces cmp edi, [edx], and mutating nIndex directly inside while (nIndex < m_nCount) within the inline RemoveAt helper emits direct add/cmp against [ecx+0x218] and matches all 34 instructions including loop alignment with zero stack delta.
 */

struct SRenderBuffer;

template <class T>
class CAurPtrArray {
public:
    T* m_pElements;
    int m_nCount;

    void RemoveAt(int nIndex) {
        --m_nCount;
        while (nIndex < m_nCount) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
            ++nIndex;
        }
    }
};

class CAurBufferList {
public:
    int m_nPad0[133];
    CAurPtrArray<SRenderBuffer*> m_aBuffers;

    void RemoveAndDeleteBuffer(SRenderBuffer* pBuffer);
};

void CAurBufferList::RemoveAndDeleteBuffer(SRenderBuffer* pBuffer) {
    for (int i = 0; i < m_aBuffers.m_nCount; ++i) {
        if (pBuffer == m_aBuffers.m_pElements[i]) {
            m_aBuffers.RemoveAt(i);
            delete pBuffer;
            return;
        }
    }
}
