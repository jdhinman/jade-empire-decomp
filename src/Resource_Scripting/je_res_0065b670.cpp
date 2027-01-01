// Function: je_res_0065b670
// Address:  0x0065b670 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:40:44.570Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b670
/*
 * Notes:
 * CExoFile destructor (also used as Close by some callers) releases the Win32 file handle at offset +0x04 when it is not INVALID_HANDLE_VALUE, then frees the optional I/O buffer at +0x0c, then destroys the path string at +0x10. The handle is written back to -1 after CloseHandle so a second destroy is safe. Modders wrapping Aurora file I/O must keep this 0x1c-byte layout: handle at +4, buffer at +0xc, 12-byte string at +0x10. Skipping CloseHandle leaks kernel handles; skipping the buffer free leaks the heap block. The string destructor is required even when the file never opened, because the path member is always constructed with the CExoFile.
 */

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);
class BioStr65 {
public:
    char* m_s;
    unsigned m_n;
    unsigned m_tag;
    ~BioStr65();
};
class CExoFile {
public:
    int m_nField0;
    void* m_hFile;
    int m_nField8;
    void* m_pBuffer;
    BioStr65 m_sName;
    ~CExoFile();
};
CExoFile::~CExoFile() {
    if (m_hFile != (void*)-1) {
        CloseHandle(m_hFile);
        m_hFile = (void*)-1;
    }
    if (m_pBuffer != 0) {
        delete m_pBuffer;
    }
}
