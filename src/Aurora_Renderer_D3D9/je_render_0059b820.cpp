// Function: je_render_0059b820
// Address:  0x0059b820 (258 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:09:55.201Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b820
/*
 * Notes:
 * Virtual destructor for `CAurTexture` (vtable `0x00705DC0`, deriving from `CAurTextureBase` vtable `0x00705BD8`) in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Teardown & resource release sequence:
 * 1. Deletes the non-virtual `CAurTextureHandle` at `+0x30` (invoking its destructor + `operator delete`) and the polymorphic `CAurTextureFormat` at `+0x2C` (via scalar deleting destructor vtable slot 0).
 * 2. If system-memory pixel data `m_pPixelData` (`+0x34`) is non-null, calls `FreeTexturePixelData(m_nHeight * m_nWidth, m_pPixelData)` using signed 16-bit dimensions at `+0x98` and `+0x96`, frees the buffer with `delete[]`, and zeroes both `m_pPixelData` and `m_nPixelDataSize` (`+0x4C`).
 * 3. If `m_pMipData` (`+0x3C`) is non-null, frees it with `delete[]` and clears the pointer.
 * 4. Calls `ReleaseDeviceResources()` to drop D3D9 GPU resources.
 * 5. If `this != g_pDefaultTexture` (`0x0076EC38`), decrements `g_nActiveTextureCount` (`0x0076EC68`), calls `UnregisterFromManager()`, and if `g_arrRegisteredTextures` (`0x0076ECAC`) contains `this` (inlined linear scan), removes `this` via `CExoArrayList<CAurTexture*>::Remove(const T&)`.
 * 
 * Codegen note: Because `CExoArrayList<T>::Remove` is a header-defined template whose body cannot throw, MSVC 7.1 `/O2 /EHsc` determines the EH `this` home at `[ebp-0x10]` is dead after `UnregisterFromManager()` and coalesces the `const T&` temporary into that same 4-byte stack slot (`push ecx` frame).
 */

void __cdecl FreeTexturePixelData(int32_t nPixelCount, void* pPixelData);

struct CAurTextureHandle {
    ~CAurTextureHandle();
};

struct CAurTextureFormat {
    virtual ~CAurTextureFormat();
};

class CAurTexture;

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int32_t m_nNumElements;
    int32_t m_nAllocatedSize;

    int32_t Contains(const T& elem) {
        int32_t nFound = 0;
        for (int32_t i = 0; i < m_nNumElements; ++i) {
            if (m_pElements[i] == elem) {
                nFound++;
            }
        }
        return nFound;
    }

    __declspec(noinline) void Remove(const T& elem) {
        int32_t i;
        for (i = 0; i < m_nNumElements; ++i) {
            if (m_pElements[i] == elem) {
                break;
            }
        }
        if (i == m_nNumElements) {
            i = -1;
        }
        m_nNumElements--;
        for (; i < m_nNumElements; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }
};

extern CAurTexture* g_pDefaultTexture;
extern int32_t g_nActiveTextureCount;
extern CExoArrayList<CAurTexture*> g_arrRegisteredTextures;

class CAurTextureBase {
public:
    virtual ~CAurTextureBase() {}
};

class CAurTexture : public CAurTextureBase {
public:
    uint8_t m_pad04[0x2c - 4];
    CAurTextureFormat* m_pFormat;
    CAurTextureHandle* m_pHandle;
    void* m_pPixelData;
    int32_t m_nReserved38;
    void* m_pMipData;
    uint8_t m_pad40[0x4c - 0x40];
    int32_t m_nPixelDataSize;
    uint8_t m_pad50[0x96 - 0x50];
    int16_t m_nWidth;
    int16_t m_nHeight;

    void ReleaseDeviceResources();
    void UnregisterFromManager();
    virtual ~CAurTexture();
};

CAurTexture::~CAurTexture() {
    delete m_pHandle;
    delete m_pFormat;
    if (m_pPixelData != 0) {
        FreeTexturePixelData(m_nHeight * m_nWidth, m_pPixelData);
        delete[] (char*)m_pPixelData;
        m_pPixelData = 0;
        m_nPixelDataSize = 0;
    }
    if (m_pMipData != 0) {
        delete[] (char*)m_pMipData;
        m_pMipData = 0;
    }
    ReleaseDeviceResources();
    if (this != g_pDefaultTexture) {
        g_nActiveTextureCount--;
        UnregisterFromManager();
        if (g_arrRegisteredTextures.Contains(this)) {
            g_arrRegisteredTextures.Remove(this);
        }
    }
}
