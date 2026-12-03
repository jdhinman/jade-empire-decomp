// Function: je_anim_004a8980
// Address:  0x004a8980 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:17:39.983Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8980
/*
 * Notes:
 * Loads and starts a new animation or media stream on an animated model object. If an existing CAnimStream instance is stored at this+0x290, it invokes its non-virtual destructor and frees the memory via operator delete. It then allocates a fresh 0x1c-byte CAnimStream via operator new (guarded by SEH state 0), stores the pointer at this+0x290, and copies the supplied 16-byte CResRef resource identifier into stream+0x0c using BioWare CResRef::operator=, which returns a CResRef temporary by value via hidden sret stack space. Next, it fetches the context handle from the owner object at this+0x3cc (field +0xa4) through an inline getter and passes it to CAnimStream::Init. If initialization succeeds, it calls and returns CAnimStream::Start(); otherwise it returns 0. Modders can hook this method to substitute or intercept streamed animation resources.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CResRef {
public:
    CResRef operator=(const CResRef& other);
    char m_szResRef[16];
};

class CAnimStream {
public:
    CAnimStream();
    ~CAnimStream();
    int32_t Init(void* pContext);
    int32_t Start();

    uint8_t m_pad00[0x0c];
    CResRef m_resRef0C;
};

struct COwnerContext {
    uint8_t m_pad00[0xa4];
    void* m_pDataA4;
    void* GetDataA4() { return m_pDataA4; }
};

class CAnimModel {
public:
    uint8_t m_pad00[0x290];
    CAnimStream* m_pStream290;
    uint8_t m_pad294[0x138];
    COwnerContext* m_pOwner3CC;

    int32_t LoadStream(const CResRef& resRef);
};

int32_t CAnimModel::LoadStream(const CResRef& resRef) {
    if (m_pStream290) {
        delete m_pStream290;
    }
    m_pStream290 = new CAnimStream();
    m_pStream290->m_resRef0C = resRef;
    if (m_pStream290->Init(m_pOwner3CC->GetDataA4())) {
        return m_pStream290->Start();
    }
    return 0;
}
