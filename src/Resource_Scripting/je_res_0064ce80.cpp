// Function: je_res_0064ce80
// Address:  0x0064ce80 (301 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:54:19.500Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064ce80
/*
 * Notes:
 * CAurLightManager::FilterActiveLights in Resource_Scripting.cpp is a __thiscall method that prunes inactive or zero-contribution lights from the manager's light list (m_aLights at +0x0c).
 * 
 * Data Structures:
 * - CAurLightManager::m_aLights (+0x0c): CExoArrayList<CAurLight*> (element at +0x0c, num at +0x10, array_size at +0x14).
 * - CAurLight: m_vColor (Vector, 12 bytes at +0x44), m_fRadius (float at +0x50), m_bEnabled (int at +0x74).
 * - g_bEnableLights: global boolean flag (initialized to 1); when 0, the light list is cleared.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local CExoArrayList<CAurLight*> aActiveLights (tracked by SEH state 0).
 * 2. If g_bEnableLights is non-zero, iterates over m_aLights[0..num-1]. A light is retained and appended to aActiveLights iff:
 *    - !(pLight->m_fRadius <= 0.0f)
 *    - !(pLight->m_vColor == Vector(0.0f, 0.0f, 0.0f))
 *    - pLight->m_bEnabled != 0
 * 3. Assigns m_aLights = aActiveLights (resetting m_aLights.num to 0, reallocating to aActiveLights.num, and copying elements), then frees aActiveLights on exit.
 * 
 * Codegen:
 * Defining CExoArrayList<T>::Allocate in-class lets MSVC 7.1 prove that aActiveLights does not escape to external calls, promoting aActiveLights.num (esi) and aActiveLights.element (ebx) across operator== and m_aLights.Allocate under /O2 /G7.
 */

#include <stddef.h>

struct Vector
{
    float x;
    float y;
    float z;

    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern int operator==(const Vector& a, const Vector& b);

template <class T>
class CExoArrayList
{
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList()
    {
        num = 0;
        array_size = 0;
        element = 0;
    }

    ~CExoArrayList()
    {
        if (element)
        {
            delete[] element;
        }
    }

    void Allocate(int nSize)
    {
        T* pOld = element;
        int nCopy = num;
        if (nSize < nCopy) nCopy = nSize;
        if (nSize)
        {
            element = new T[nSize];
            if (element)
            {
                array_size = nSize;
                for (int i = 0; i < nCopy; ++i) element[i] = pOld[i];
                if (pOld) delete[] pOld;
                return;
            }
            element = pOld;
            return;
        }
        element = 0;
        array_size = 0;
        if (pOld) delete[] pOld;
    }

    void Add(T t)
    {
        if (num == array_size)
        {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num] = t;
        num++;
    }

    CExoArrayList<T>& operator=(const CExoArrayList<T>& other)
    {
        num = 0;
        Allocate(other.num);
        num = other.num;
        for (int i = 0; i < other.num; ++i)
        {
            element[i] = other.element[i];
        }
        return *this;
    }

    T& operator[](int nIndex)
    {
        return element[nIndex];
    }
};

struct CAurLight
{
    unsigned char m_pad00[0x44];
    Vector m_vColor;
    float m_fRadius;
    unsigned char m_pad54[0x20];
    int m_bEnabled;
};

extern int g_bEnableLights;

class CAurLightManager
{
public:
    unsigned char m_pad00[0xc];
    CExoArrayList<CAurLight*> m_aLights;

    void FilterActiveLights();
};

void CAurLightManager::FilterActiveLights()
{
    CExoArrayList<CAurLight*> aActiveLights;

    if (g_bEnableLights)
    {
        for (int i = 0; i < m_aLights.num; ++i)
        {
            CAurLight* pLight = m_aLights[i];
            if (!(pLight->m_fRadius <= 0.0f))
            {
                const Vector& vColor = pLight->m_vColor;
                if (!(vColor == Vector(0.0f, 0.0f, 0.0f)) && pLight->m_bEnabled)
                {
                    aActiveLights.Add(pLight);
                }
            }
        }
    }

    m_aLights = aActiveLights;
}
