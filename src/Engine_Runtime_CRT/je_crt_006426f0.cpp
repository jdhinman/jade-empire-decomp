// Function: je_crt_006426f0
// Address:  0x006426f0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:59:46.876Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006426f0
/*
 * Notes:
 * CResObject::OnResourceLoaded (VA 0x006426f0, 56 bytes) services an Aurora CRes resource handle and stamps a packed 6-byte trailing metadata footer immediately past the resource payload buffer.
 * 
 * Calling convention and layout: __thiscall with this in ECX and zero stack arguments, returning an integer boolean (1 on success, 0 if the underlying resource has not been serviced). The owning object stores its CRes* pointer m_pRes at offset +0x08. Within CRes, virtual slot 1 (vtable offset +0x04) checks/services the resource, GetData() (VA 0x0065e600) returns the data buffer pointer from CRes+0x2c, and GetSize() (VA 0x00664da0) returns the payload byte length from CRes+0x30.
 * 
 * Algorithm and side effects:
 * 1. Calls m_pRes->OnResourceServiced() via vtable+0x04; if it returns 0, immediately returns 0.
 * 2. Computes the packed footer address at m_pRes->GetData() + m_pRes->GetSize() + 4 (skipping a 4-byte sentinel/guard word at the end of the payload).
 * 3. Writes the owning object pointer (this) into footer offset +0x02 and the 16-bit resource type tag 0x0bc8 (3016) into footer offset +0x00.
 * 4. Returns 1.
 * 
 * Edge cases and codegen: Assumes m_pRes is non-null and its backing allocation includes at least 10 extra bytes beyond GetSize(). Under MSVC 7.1 /O2, evaluating m_pRes->GetData() + m_pRes->GetSize() + 4 in a single expression preserves base-plus-index order in lea eax, [edi+eax*1+0x4], and the compiler schedules pop edi between the dword store to [eax+0x2] and the word store of 0x0bc8 to [eax].
 */

#pragma pack(push, 1)
struct CResDataFooter {
    unsigned short m_nResType;
    void* m_pOwner;
};
#pragma pack(pop)

class CRes {
public:
    virtual ~CRes();
    virtual int OnResourceServiced();

    char* GetData();
    int GetSize();
};

class CResObject {
public:
    unsigned char m_pad00[0x08];
    CRes* m_pRes;                    // +0x08

    int OnResourceLoaded();
};

int CResObject::OnResourceLoaded() {
    if (!m_pRes->OnResourceServiced()) {
        return 0;
    }
    CResDataFooter* pFooter = (CResDataFooter*)(m_pRes->GetData() + m_pRes->GetSize() + 4);
    pFooter->m_pOwner = this;
    pFooter->m_nResType = 0x0bc8;
    return 1;
}
