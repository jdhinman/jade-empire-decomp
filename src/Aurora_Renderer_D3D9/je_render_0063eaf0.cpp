// Function: je_render_0063eaf0
// Address:  0x0063eaf0 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:25:01.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063eaf0
/*
 * Notes:
 * CRenderTextureBank::Shutdown tears down a render texture bank when its m_bInitialized byte flag at this+0xf8 is set. It iterates over all m_nNum (+0x100) pointers in the embedded CAuroraArray<CTextureEntry*> (m_pElements at +0xfc, m_nNum at +0x100, m_nAllocated at +0x104) and deletes each non-null CTextureEntry*.
 * 
 * Each delete inlines ~CTextureEntry(), which checks the m_bLoaded byte at entry+0x1a. When loaded, it copies the texture handle at entry+0x10 into a local unsigned int, checks validity via IsValidTextureHandle(nHandle), releases the GPU handle via ReleaseTextureHandles(1, &m_nTexHandle) if valid, clears m_nTexHandle to 0, and clears m_bLoaded to 0 before calling operator delete on the entry.
 * 
 * After deleting all entries, Shutdown calls m_aEntries.SetSize(0), which computes nCopy = (0 < m_nNum) ? 0 : m_nNum, sets m_nAllocated and m_pElements to 0, runs the dead-folded copy loop for nCopy < 0 (emitted by MSVC 7.1 via cmp/setg/sub/and), frees the old pointer array if non-null, resets m_nNum to 0, and clears m_bInitialized (+0xf8) to 0. Under MSVC 7.1 (/O2), caching nHandle in a local before IsValidTextureHandle shifts the scratch register allocation from ecx to eax, yielding a 100% match across all 68 instructions.
 */

extern "C" bool IsValidTextureHandle(unsigned int nHandle);
extern "C" void ReleaseTextureHandles(int nCount, unsigned int* pHandles);

struct CTextureEntry {
    unsigned char m_pad00[0x10];
    unsigned int m_nTexHandle;
    unsigned char m_pad14[0x6];
    unsigned char m_bLoaded;

    ~CTextureEntry() {
        if (m_bLoaded) {
            unsigned int nHandle = m_nTexHandle;
            if (IsValidTextureHandle(nHandle)) {
                ReleaseTextureHandles(1, &m_nTexHandle);
            }
            m_nTexHandle = 0;
            m_bLoaded = 0;
        }
    }
};

template <typename T>
struct CAuroraArray {
    T* m_pElements;
    int m_nNum;
    int m_nAllocated;

    void SetSize(int nNewSize) {
        T* pOld = m_pElements;
        int nCopy = (nNewSize < m_nNum) ? nNewSize : m_nNum;
        m_nAllocated = nNewSize;
        if (nNewSize > 0) {
            m_pElements = new T[nNewSize];
        } else {
            m_pElements = 0;
        }
        for (int i = 0; i < nCopy; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
        m_nNum = nNewSize;
    }
};

class CRenderTextureBank {
public:
    unsigned char m_pad00[0xf8];
    unsigned char m_bInitialized;
    unsigned char m_padF9[0x3];
    CAuroraArray<CTextureEntry*> m_aEntries;

    void Shutdown();
};

void CRenderTextureBank::Shutdown() {
    if (m_bInitialized) {
        for (int i = 0; i < m_aEntries.m_nNum; i++) {
            delete m_aEntries.m_pElements[i];
        }
        m_aEntries.SetSize(0);
        m_bInitialized = 0;
    }
}
