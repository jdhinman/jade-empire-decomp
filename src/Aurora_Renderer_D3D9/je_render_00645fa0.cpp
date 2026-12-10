// Function: je_render_00645fa0
// Address:  0x00645fa0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:39:56.364Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645fa0
/*
 * Notes:
 * CPtrVector::Resize implements standard MSVC 7.1 std::vector<void*>::resize semantics, either appending fill elements or erasing trailing elements to reach nNewSize.
 * 
 * Parameters: unsigned int nNewSize (target element count), void* pVal (fill value passed by reference to InsertFill when growing).
 * 
 * Key fields on CPtrVector: m_pFirst (+0x04, beginning of storage), m_pLast (+0x08, one-past-end of active elements), m_pEnd (+0x0C, end of allocated capacity).
 * 
 * Algorithm: Computes Size() = (m_pFirst == 0) ? 0 : (m_pLast - m_pFirst). If Size() < nNewSize, calls InsertFill(m_pLast, nNewSize - Size(), pVal) to grow the vector by the delta. Otherwise, if nNewSize < Size() (guarded by m_pFirst != 0), invokes EraseRange(m_pFirst + nNewSize, m_pLast) to destroy/truncate the tail elements. If nNewSize == Size(), performs no operation.
 * 
 * Compiler codegen details: MSVC 7.1 inlines Size() at all three call sites with signed pointer-difference sar eax, 2 and reuses the dead stack slot of nNewSize as the hidden return-value buffer for EraseRange's returned iterator.
 */

struct CPtrIterator {
    void** m_pPtr;
    CPtrIterator(void** p) : m_pPtr(p) {}
};

class CPtrVector {
public:
    int m_nPad0;
    void** m_pFirst;
    void** m_pLast;
    void** m_pEnd;

    unsigned int Size() const {
        return (m_pFirst == 0) ? 0 : (unsigned int)(m_pLast - m_pFirst);
    }

    void InsertFill(CPtrIterator itWhere, unsigned int nCount, void* const& pVal);
    CPtrIterator EraseRange(CPtrIterator itFirst, CPtrIterator itLast);
    void Resize(unsigned int nNewSize, void* pVal);
};

void CPtrVector::Resize(unsigned int nNewSize, void* pVal) {
    if (Size() < nNewSize) {
        InsertFill(CPtrIterator(m_pLast), nNewSize - Size(), pVal);
    } else if (nNewSize < Size()) {
        EraseRange(CPtrIterator(m_pFirst + nNewSize), CPtrIterator(m_pLast));
    }
}
