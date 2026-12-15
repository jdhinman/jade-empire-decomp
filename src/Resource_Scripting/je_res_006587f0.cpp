// Function: je_res_006587f0
// Address:  0x006587f0 (346 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:57:41.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006587f0
/*
 * Notes:
 * CResGFF::WriteGFFFileToOverride serializes a CResGFF document to disk under the "Override4:\" alias directory using a temporary CExoGFFWriter object.
 * 
 * Parameters & Key Offsets:
 * - this (ECX / EDI): CResGFF* resource object whose m_bWritten flag resides at +0x34.
 * - sFileName ([esp+4]): const CExoString& relative filename appended to "Override4:\".
 * - sFileType ([esp+8]): const CExoString& four-character GFF header file-type tag passed to WriteGFF.
 * - g_pExoBase->m_pExoAliasList (+0x0c): CExoAliasList* used to resolve the alias path with resource type 0x0bd2 (3026) and bSearchPath = 0.
 * 
 * Behavior & Side Effects:
 * 1. Concatenates CExoString("Override4:\") + sFileName and resolves the full filesystem path via pAliasList->ResolveFileName(sPath, 0x0bd2, 0).
 * 2. Heap-allocates a 0x499c-byte CExoGFFWriter constructed with sFullPath.CStr().
 * 3. Checks pWriter->IsOpen(); if opening the output file failed, deletes pWriter via its virtual destructor, destroys the temporary strings, and returns 0.
 * 4. Calls pWriter->WriteGFF(sFileType.CStr(), this) followed by pWriter->Close(), sets m_bWritten = 1, deletes pWriter, destroys the local CExoString objects, and returns 1.
 * 
 * Compiler Codegen Notes:
 * - Three 12-byte CExoString stack slots (temporary "Override4:\", sPath, sFullPath) produce the exact 0x24-byte local frame with /EHsc unwind states 0..4 (state 4 protecting the operator new / CExoGFFWriter constructor).
 * - Caching g_pExoBase->m_pExoAliasList into a local pointer before calling ResolveFileName matches both the early ECX load and the scratch register phase for the two virtual delete calls.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString(const char* sSource);
    ~CExoString();
    CExoString operator+(const CExoString& sRight) const;
    const char* CStr() const;
};

class CExoAliasList {
public:
    CExoString ResolveFileName(const CExoString& sFileName, unsigned short nType, int bSearchPath);
};

class CExoBase {
public:
    unsigned char m_pad00[0x0c];
    CExoAliasList* m_pExoAliasList;
};

extern CExoBase* g_pExoBase;

class CResGFF;

class CExoGFFWriter {
public:
    CExoGFFWriter(const char* sFileName);
    virtual ~CExoGFFWriter();

    int IsOpen();
    void Close();
    void WriteGFF(const char* sFileType, CResGFF* pResGFF);

    unsigned char m_pad04[0x4998];
};

class CResGFF {
public:
    unsigned char m_pad00[0x34];
    int m_bWritten;

    int WriteGFFFileToOverride(const CExoString& sFileName, const CExoString& sFileType);
};

int CResGFF::WriteGFFFileToOverride(const CExoString& sFileName, const CExoString& sFileType) {
    CExoString sPath = CExoString("Override4:\\") + sFileName;
    CExoAliasList* pAliasList = g_pExoBase->m_pExoAliasList;
    CExoString sFullPath = pAliasList->ResolveFileName(sPath, 0x0bd2, 0);

    CExoGFFWriter* pWriter = new CExoGFFWriter(sFullPath.CStr());
    if (!pWriter->IsOpen()) {
        delete pWriter;
        return 0;
    }

    pWriter->WriteGFF(sFileType.CStr(), this);
    pWriter->Close();
    m_bWritten = 1;
    delete pWriter;

    return 1;
}
