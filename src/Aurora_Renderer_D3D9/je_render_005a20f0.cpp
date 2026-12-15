// Function: je_render_005a20f0
// Address:  0x005a20f0 (476 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:13:41.094Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a20f0
/*
 * Notes:
 * Template instantiation CExoArrayList<CVector>::Allocate(int nSize) in the D3D9 Aurora renderer subsystem, responsible for resizing a dynamically allocated array of 12-byte 3D vectors (CVector).
 * 
 * Struct Layout (CExoArrayList<CVector>):
 * - +0x00 m_pElements (CVector*): pointer to heap-allocated element buffer.
 * - +0x04 m_nNum (int): current logical element count.
 * - +0x08 m_nArraySize (int): allocated element capacity.
 * 
 * Algorithm & Side Effects:
 * 1. Saves the previous buffer pointer pOld and computes the number of elements to preserve as nCount = (nSize < m_nNum) ? nSize : m_nNum.
 * 2. If nSize != 0, allocates a new buffer via new CVector[nSize] (invoking operator new[] and __ehvec_ctor with CVector::CVector under an SEH try-state). On allocation failure, restores m_pElements = pOld and returns immediately without modifying m_nArraySize. On success, updates m_nArraySize = nSize.
 * 3. If nSize == 0, clears both m_nArraySize and m_pElements to 0.
 * 4. Copies nCount elements from pOld into m_pElements using CVector::operator=, then frees pOld via delete[] if non-null.
 * 
 * Codegen Notes:
 * - CVector defines an empty default constructor (causing new[] to emit __ehvec_ctor with no array cookie) and a self-assignment guard (if (&rhs != this)) that matches the cmp operand order.
 * - Under MSVC 7.1 /O2, the simple element copy loop is automatically unrolled 4x with a scalar remainder loop and a 0x10-byte local stack frame.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}

    CVector& operator=(const CVector& rhs) {
        if (&rhs != this) {
            x = rhs.x;
            y = rhs.y;
            z = rhs.z;
        }
        return *this;
    }
};

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize) {
        T* pOld = m_pElements;
        int nCount = (nSize < m_nNum) ? nSize : m_nNum;

        if (nSize != 0) {
            m_pElements = new T[nSize];
            if (m_pElements != 0) {
                m_nArraySize = nSize;
            } else {
                m_pElements = pOld;
                return;
            }
        } else {
            m_nArraySize = 0;
            m_pElements = 0;
        }

        for (int i = 0; i < nCount; i++) {
            m_pElements[i] = pOld[i];
        }

        if (pOld != 0) {
            delete[] pOld;
        }
    }
};

template void CExoArrayList<CVector>::Allocate(int nSize);
