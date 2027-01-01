// Function: je_crt_00679410
// Address:  0x00679410 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:51.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00679410
/*
 * Notes:
 * Destructor for a loaded sound bank. It first calls Unload, which releases active sound handles, deletes the entry array, frees the auxiliary buffer at +0x04, and closes the file at +0x08. After Unload returns, the header pointer at +0x00 is passed to CRT free even if it is null, because Unload does not free the header itself. The 12-byte name string at +0x0C is then destroyed. Unload already nulls the buffer and file pointers, but the header pointer is not cleared here, so a second destructor call would free the header twice. Archive and resource-manager teardown paths call this destructor when a bank is released. Modders who change Unload to free the header must remove the free from this destructor or the bank will double-free. The function is thiscall with plain ret.
 */

extern void __cdecl je_free(void* ptr);

class CExoStringMember {
public:
    ~CExoStringMember();
    unsigned char m_data[12];
};

class CSoundBank {
public:
    void* m_pHeader;
    void* m_pBuffer;
    void* m_pFile;
    CExoStringMember m_sName;
    void Unload();
    ~CSoundBank();
};

CSoundBank::~CSoundBank() {
    Unload();
    je_free(m_pHeader);
}
