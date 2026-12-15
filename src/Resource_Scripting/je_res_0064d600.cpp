// Function: je_res_0064d600
// Address:  0x0064d600 (430 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:31:01.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064d600
/*
 * Notes:
 * Aurora engine dynamic array reallocation method CExoArrayList<CTrackedPtr>::Allocate(int32_t s) for arrays of 4-byte intrusive tracked object pointers.
 * 
 * Parameters & Key Offsets:
 * - __thiscall(int32_t s), ret 0x4.
 * - CExoArrayList<T> (12 bytes): +0x00 T* element, +0x04 int32_t num, +0x08 int32_t array_size.
 * - CTrackedPtr (4 bytes): +0x00 CTrackedObject* m_pObj. Has non-trivial default ctor (0x5a1a30) and dtor (0x5b1c40).
 * - CTrackedObject: +0xb8 CExoArrayList<CTrackedPtr*> m_aBackRefs (+0xb8 element, +0xbc num, +0xc0 array_size).
 * 
 * Algorithm & Side Effects:
 * - Computes nCopy = min(s, num). If s != 0, allocates new CTrackedPtr[s] (restoring element = pOld and returning on allocation failure) and sets array_size = s; otherwise clears array_size and element to 0.
 * - Copies nCopy elements via CTrackedPtr::operator=, which unregisters the destination slot address from its old target's m_aBackRefs list (linear search + left-shift removal) and registers it in the new target's m_aBackRefs list (growing capacity to 8 or 2*array_size via Allocate at 0x59a2d0).
 * - Frees pOld via delete[] (__ehvec_dtor + operator delete) when non-null.
 * 
 * Codegen:
 * - Non-trivial element ctor/dtor emit SEH (fs:[0]), __ehvec_ctor, and __ehvec_dtor with array cookie header. Caching rhs.m_pObj in a local before Remove matches the exact register coloring and loop reload sequence.
 */

template <class T>
class CExoArrayList {
public:
    T* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t s);

    int32_t IndexOf(T t) {
        for (int32_t i = 0; i < num; ++i) {
            if (element[i] == t) {
                return i;
            }
        }
        return -1;
    }

    void Remove(T t) {
        int32_t idx = IndexOf(t);
        int32_t nNewNum = num - 1;
        num = nNewNum;
        for (int32_t i = idx; i < num; ++i) {
            element[i] = element[i + 1];
        }
    }

    void Add(T t) {
        if (num == array_size) {
            Allocate(array_size ? (array_size * 2) : 8);
        }
        element[num] = t;
        num++;
    }
};

struct CTrackedPtr;

struct CTrackedObject {
    uint8_t m_pad00[0xb8];
    CExoArrayList<CTrackedPtr*> m_aBackRefs;
};

struct CTrackedPtr {
    CTrackedObject* m_pObj;

    CTrackedPtr();
    ~CTrackedPtr();

    CTrackedPtr& operator=(const CTrackedPtr& rhs) {
        CTrackedObject* pNew = rhs.m_pObj;
        if (m_pObj != 0) {
            m_pObj->m_aBackRefs.Remove(this);
        }
        m_pObj = pNew;
        if (pNew != 0) {
            pNew->m_aBackRefs.Add(this);
        }
        return *this;
    }
};

template<>
void CExoArrayList<CTrackedPtr*>::Allocate(int32_t s);

template <class T>
void CExoArrayList<T>::Allocate(int32_t s) {
    T* pOld = element;
    int32_t nCopy = s;
    if (s >= num) {
        nCopy = num;
    }
    if (s != 0) {
        element = new T[s];
        if (element != 0) {
            array_size = s;
        } else {
            element = pOld;
            return;
        }
    } else {
        array_size = 0;
        element = 0;
    }
    for (int32_t i = 0; i < nCopy; ++i) {
        element[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

template void CExoArrayList<CTrackedPtr>::Allocate(int32_t s);
