// Function: je_render_005b9aa0
// Address:  0x005b9aa0 (616 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:27:11.360Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b9aa0
/*
 * Notes:
 * Compiles an ASCII Bezier animation controller track (e.g., `positionbezierkey`) into binary Aurora model controller arrays (`Aurora_Renderer_D3D9.cpp`).
 * 
 * Signature & Key Structures:
 * - `__cdecl void CompileBezierController(const char* sControllerName, void* pTextSource, CExoArrayList<SControllerHeader>* pHeaders, CAurCompactArray<unsigned short>* pTimeKeys, CAurCompactArray<float>* pFloatData, unsigned int nControllerType, unsigned short nUnknown04)`.
 * - `SControllerHeader` (16 B): `m_nType` (`+0x00`), `m_nUnknown04` (`+0x04`), `m_nNumRows` (`+0x06`), `m_nTimeKeyStart` (`+0x08`), `m_nDataStart` (`+0x0A`), `m_nNumColumns` (`+0x0C`, low nibble = column count, bit `0x10` = Bezier flag).
 * - `SControllerKey` (0x38 B): `m_fTime` (`+0x00`), `m_afValues[12]` (`+0x04`), `m_nNumFloats` (`+0x34`).
 * 
 * Algorithm & Side Effects:
 * 1. Parses keyframes via `ParseControllerKeys(pTextSource, &keys)` (`0x005b8cc0`) into an SEH-guarded local `CExoArrayList<SControllerKey>`. Returns early if `keys.num == 0`.
 * 2. Computes `nValuesPerKey = keys[0].m_nNumFloats - 1`, maps `nValuesPerKey / 3` (`1->1`, `3->2`, `4->3`) into `m_nNumColumns`, and sets the Bezier bit (`|= 0x10`).
 * 3. Grows `pTimeKeys` (`0x005b7450`) by `nNumKeys` and `pFloatData` (`0x005b74b0`) by `nValuesPerKey * nNumKeys`.
 * 4. Quantizes each keyframe timestamp to 8.8 fixed-point `(unsigned short)(m_fTime * 256.0f)`; if any key has `m_fTime >= 256.0f`, formats a 256-byte `/GS`-protected warning string via `sprintf`.
 * 5. Copies each key's `nValuesPerKey` floats into `pFloatData` via `memcpy`, increments `g_nTotalCompiledKeyframes` (`0x0076eda8`), and appends `header` to `pHeaders` (`0x0063d590`).
 * 
 * Codegen Notes:
 * Defining `ParseControllerKeys`, `SetSize`, and `Allocate` in the same TU lets MSVC 7.1 `/O2 /G7` prove `keys.element` is non-null on the normal exit path while keeping the null check on early return, and avoiding `char[]` padding inside `SControllerHeader` keeps `/GS` from reordering `header` next to `szBuf`.
 */

#include <stdio.h>
#include <string.h>

template <class T>
class CExoArrayList {
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        T* pOld = element;
        int nCopy = (nSize < num) ? nSize : num;
        if (nSize) {
            element = new T[nSize];
            if (element) {
                array_size = nSize;
            } else {
                element = pOld;
                return;
            }
        } else {
            element = 0;
            array_size = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            element[i] = pOld[i];
        }
        if (pOld) delete[] pOld;
        num = nCopy;
    }

    void Add(const T& t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }
};

template <class T>
class CAurCompactArray {
public:
    T* element;
    int num;

    __declspec(noinline) void SetSize(int nSize) {
        T* pOld = element;
        int nCopy = (nSize < num) ? nSize : num;
        num = nSize;
        if (nSize) {
            element = new T[nSize];
        } else {
            element = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            element[i] = pOld[i];
        }
        if (pOld) delete[] pOld;
    }
};

struct SControllerKey {
    float m_fTime;
    float m_afValues[12];
    int m_nNumFloats;
};

struct SControllerHeader {
    unsigned int m_nType;
    unsigned short m_nUnknown04;
    unsigned short m_nNumRows;
    unsigned short m_nTimeKeyStart;
    unsigned short m_nDataStart;
    unsigned char m_nNumColumns;
    unsigned char m_pad0D;
    unsigned short m_nPad0E;
};

struct SCompileNamedObject {
    unsigned char m_pad00[0x8];
    char m_szName[64];
};

extern SCompileNamedObject* g_pCurrentModel;
extern SCompileNamedObject* g_pCurrentAnimation;
extern char g_szCurrentNodeName[];
extern int g_nTotalCompiledKeyframes;

__declspec(noinline) void ParseControllerKeys(void* pTextSource, CExoArrayList<SControllerKey>* pOutKeys) {
    int n = 0;
    char c = 0;
    if (sscanf((const char*)pTextSource, "%d %c", &n, &c) > 0) {
        SControllerKey k;
        k.m_fTime = 0.0f;
        k.m_nNumFloats = n;
        pOutKeys->Add(k);
    }
}

void CompileBezierController(
    const char* sControllerName,
    void* pTextSource,
    CExoArrayList<SControllerHeader>* pHeaders,
    CAurCompactArray<unsigned short>* pTimeKeys,
    CAurCompactArray<float>* pFloatData,
    unsigned int nControllerType,
    unsigned short nColumnWord
) {
    CExoArrayList<SControllerKey> keys;
    SControllerHeader header;
    header.m_nType = nControllerType;
    header.m_nUnknown04 = nColumnWord;

    ParseControllerKeys(pTextSource, &keys);

    int nNumKeys = keys.num;
    header.m_nNumRows = (unsigned short)nNumKeys;
    if (nNumKeys == 0) {
        return;
    }

    int nFloats = keys.element[0].m_nNumFloats;
    int nValuesPerKey = nFloats - 1;
    switch (nValuesPerKey / 3) {
        case 1:
            header.m_nNumColumns = 1;
            break;
        case 3:
            header.m_nNumColumns = 2;
            break;
        case 4:
            header.m_nNumColumns = 3;
            break;
    }
    header.m_nNumColumns |= 0x10;

    int nOldFloatCount = pFloatData->num;
    int nOldTimeCount = pTimeKeys->num;
    pTimeKeys->SetSize(nOldTimeCount + nNumKeys);
    pFloatData->SetSize(pFloatData->num + nValuesPerKey * nNumKeys);

    unsigned short* pTimeBase = pTimeKeys->element;
    float* pFloatBase = pFloatData->element;

    bool bTimeOverflow = false;
    header.m_nTimeKeyStart = (unsigned short)nOldTimeCount;
    if (nNumKeys > 0) {
        unsigned short* pTimeOut = &pTimeBase[nOldTimeCount];
        SControllerKey* pKey = keys.element;
        for (int i = 0; i < nNumKeys; ++i) {
            if (pKey->m_fTime >= 256.0f) {
                bTimeOverflow = true;
            }
            *pTimeOut = (unsigned short)(pKey->m_fTime * 256.0f);
            ++pTimeOut;
            ++pKey;
        }
        if (bTimeOverflow) {
            char szBuf[256];
            sprintf(
                szBuf,
                "Controller %s on node %s on animation %s on model %s has key time greater than 256 seconds.\n",
                sControllerName,
                g_szCurrentNodeName,
                g_pCurrentAnimation->m_szName,
                g_pCurrentModel->m_szName
            );
        }
    }

    header.m_nDataStart = (unsigned short)nOldFloatCount;
    for (int i = 0; i < nNumKeys; ++i) {
        memcpy(&pFloatBase[nOldFloatCount], keys.element[i].m_afValues, nValuesPerKey * sizeof(float));
        nOldFloatCount += nValuesPerKey;
    }

    g_nTotalCompiledKeyframes += nNumKeys;
    pHeaders->Add(header);
}
