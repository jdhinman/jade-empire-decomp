// Function: je_render_005e4a40
// Address:  0x005e4a40 (394 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:50:25.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4a40
/*
 * Notes:
 * ClearAllDebugPrimitives (0x005e4a40, 394 bytes) destroys all active debug overlay text and line/primitive objects managed by the Aurora D3D9 debug drawing subsystem and releases both backing arrays.
 * 
 * Subsystem & Data Structures:
 * Operates on two global CAuroraArray<T*> containers (12 bytes each: m_pElements at +0x00, m_nCount at +0x04, m_nAllocated at +0x08):
 * - g_aDebugTexts (0x0079e114..0x0079e11c): active CAurDebugText overlay strings.
 * - g_aDebugLines (0x0079e108..0x0079e110): active CAurDebugLine/primitive entries.
 * 
 * Algorithm & Side Effects:
 * For each array in turn (g_aDebugTexts first, then g_aDebugLines), the routine captures the current m_nCount and iterates backwards from m_nCount - 1 down to 0, invoking C++ delete on each non-null element. Each element destructor removes itself from its owning global array via Remove(this), which linearly scans m_pElements for the matching pointer, decrements m_nCount, shifts trailing entries left by one slot, and then frees the object with scalar operator delete. After the loop completes, SetSize(0) invokes Allocate(0) to free the old backing buffer with operator delete[] if non-null, clears m_pElements and m_nAllocated to 0, and resets m_nCount to 0.
 * 
 * Codegen Details:
 * Inlining both destructors and Allocate(0) yields two identical 197-byte blocks with zero-initialized ebp used across null checks, setg/sub/and branchless min(m_nCount, 0) computation, and the dead copy loop preserved by MSVC 7.1 because m_nCount could theoretically be negative.
 */

template <class T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    T& operator[](int i) { return m_pElements[i]; }

    int IndexOf(const T& item) {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == item) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int nIndex) {
        --m_nCount;
        for (int i = nIndex; i < m_nCount; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }

    void Remove(const T& item) {
        DelIndex(IndexOf(item));
    }

    void Allocate(int nSize) {
        T* pOld = m_pElements;
        m_nAllocated = nSize;
        if (nSize > 0) {
            m_pElements = new T[nSize];
        } else {
            m_pElements = 0;
        }
        int nCopy = (m_nCount > nSize) ? nSize : m_nCount;
        for (int i = 0; i < nCopy; ++i) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
};

class CAurDebugText;
class CAurDebugLine;

extern CAuroraArray<CAurDebugText*> g_aDebugTexts;
extern CAuroraArray<CAurDebugLine*> g_aDebugLines;

class CAurDebugText {
public:
    ~CAurDebugText() {
        CAurDebugText* pSelf = this;
        g_aDebugTexts.Remove(pSelf);
    }
};

class CAurDebugLine {
public:
    ~CAurDebugLine() {
        CAurDebugLine* pSelf = this;
        g_aDebugLines.Remove(pSelf);
    }
};

void ClearAllDebugPrimitives() {
    int i = g_aDebugTexts.m_nCount;
    while (i != 0) {
        --i;
        delete g_aDebugTexts[i];
    }
    g_aDebugTexts.SetSize(0);

    i = g_aDebugLines.m_nCount;
    while (i != 0) {
        --i;
        delete g_aDebugLines[i];
    }
    g_aDebugLines.SetSize(0);
}
