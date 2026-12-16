// Function: je_res_0069b7f0
// Address:  0x0069b7f0 (758 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:03:42.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b7f0
/*
 * Notes:
 * Subsystem & Purpose: CVirtualMachineDebuggerInstance::SendCodeWindowUpdateCommands(CExoString, int) (VA 0x0069b7f0, 758 bytes, 256 x86 instructions, Resource_Scripting.cpp) updates the remote NWScript debugger's code window whenever execution moves to a new source file or line. If the active file differs from m_sCurrentSourceFile, it transmits clear/new-file control packets (G1Ce, G1Ne), loads the script source via CScriptSourceFile::LoadScript, streams each source line wrapped in a G1Li packet (1-based big-endian line number + 's' + big-endian length clamped to 0xff0 bytes + payload + 'e'), unloads the source, updates m_sCurrentSourceFile, sends G1Ue, and finally sends G1Di with the big-endian active line number. Called by je_res_0069baf0.
 * 
 * ABI & Registers: 32-bit x86 __thiscall (this = CVirtualMachineDebuggerInstance* in ECX -> EBP, 4 stack dwords = by-value 12-byte CExoString sFileName at [esp+0x2c..0x37] + int32_t nLineNumber at [esp+0x38], ret 0x10, void return). Local frame is 0xc bytes with /EHsc SEH state 0 guarding destruction of the by-value CExoString parameter (je_render_005a1a50) on function exit.
 * 
 * Struct Layouts & Callees: CVirtualMachineDebuggerInstance holds CVirtualMachine* m_pVM (+0x00; CDebuggerConnection* m_pConnection at +0x3b8 with virtual SendPacket at vtable +0x44), char* m_pSendBuffer (+0x10), int32_t m_nSendBufferSize (+0x14), CExoString m_sCurrentSourceFile (+0xc0), and CScriptSourceFile m_sourceFile (+0xcc). Callees: CExoString::operator!=(const char*) (je_crt_006538e0), ClearCurrentSourceFile (je_res_0069ac90), CExoString::operator!=(const CExoString&) (je_crt_00653960), CScriptSourceFile::LoadScript (je_res_0069c450), UnloadScript (je_res_0069c4b0), CExoString::operator= (je_crt_00653700), ~CExoString (je_render_005a1a50).
 * 
 * Edge Cases & Invariants: Individual lines longer than 0xff0 (4080) bytes are truncated to 0xff0 to fit inside the 4 KiB debugger send buffer alongside the 14-byte G1Li framing. Line advancement consumes LF, CR, LF+CR, or CR+LF pairs safely while checking nOffset < nSourceSize before every dereference.
 * 
 * MSVC .NET 2003 Codegen Rationale: In c2.dll's commutative ADD canonicalizer (SymCmp), higher symbol-table IDs are emitted as the SIB base register in [base+index*1]. Because target emits [ebx+edx*1] (nOffset base, pSourceData index) at L89/L155 yet [edx+esi*1] (pSourceData base, nEnd index) at L78, the exact required symbol ordering is Sym(nEnd) < Sym(pSourceData) < Sym(nOffset). Declaring and zero-initializing `uint32_t nEnd = 0;` before `char* pSourceData;` (with `uint32_t nOffset = 0;` declared after LoadScript) fixes L78 to `mov al, BYTE PTR [edx+esi*1]` while keeping L89/L155 as `[ebx+edx*1]`, achieving a 100.00% (256/256) exact match.
 */

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);

struct CExoString {
    char* m_sString;          // +0x00
    uint32_t m_nBufferLength; // +0x04
    uint32_t m_nStringLength; // +0x08

    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    int32_t operator!=(const char* szOther);
    int32_t operator!=(const CExoString& sOther);
};

struct CDebuggerConnection {
    virtual void Stub00() {}
    virtual void Stub04() {}
    virtual void Stub08() {}
    virtual void Stub0C() {}
    virtual void Stub10() {}
    virtual void Stub14() {}
    virtual void Stub18() {}
    virtual void Stub1C() {}
    virtual void Stub20() {}
    virtual void Stub24() {}
    virtual void Stub28() {}
    virtual void Stub2C() {}
    virtual void Stub30() {}
    virtual void Stub34() {}
    virtual void Stub38() {}
    virtual void Stub3C() {}
    virtual void Stub40() {}
    virtual int32_t SendPacket(char* pData, int32_t nSize); // +0x44
};

struct CVirtualMachine {
    unsigned char m_pad00[0x3b8];
    CDebuggerConnection* m_pConnection; // +0x3b8
};

struct CScriptSourceFile {
    void LoadScript(CExoString& sFileName, char** ppData, uint32_t* pnSize);
    void UnloadScript();
};

struct CVirtualMachineDebuggerInstance {
    CVirtualMachine* m_pVM;          // +0x00
    unsigned char m_pad04[0x0c];
    char* m_pSendBuffer;             // +0x10
    int32_t m_nSendBufferSize;       // +0x14
    unsigned char m_pad18[0xa8];
    CExoString m_sCurrentSourceFile; // +0xc0
    CScriptSourceFile m_sourceFile;  // +0xcc

    void ClearCurrentSourceFile();

    inline void SendDebuggerPacket() {
        CVirtualMachine* pVM = m_pVM;
        pVM->m_pConnection->SendPacket(m_pSendBuffer, m_nSendBufferSize);
    }

    inline void WriteInt32BigEndian(int32_t nOffset, int32_t nValue) {
        m_pSendBuffer[nOffset]     = (char)((nValue & 0xFF000000) >> 24);
        m_pSendBuffer[nOffset + 1] = (char)((nValue & 0x00FF0000) >> 16);
        m_pSendBuffer[nOffset + 2] = (char)((nValue & 0x0000FF00) >> 8);
        m_pSendBuffer[nOffset + 3] = (char)(nValue & 0x000000FF);
    }

    inline void WriteUInt32BigEndian(int32_t nOffset, uint32_t nValue) {
        m_pSendBuffer[nOffset]     = (char)(nValue >> 24);
        m_pSendBuffer[nOffset + 1] = (char)(nValue >> 16);
        m_pSendBuffer[nOffset + 2] = (char)(nValue >> 8);
        m_pSendBuffer[nOffset + 3] = (char)(nValue);
    }

    void SendCodeWindowUpdateCommands(CExoString sFileName, int32_t nLineNumber);
};

void CVirtualMachineDebuggerInstance::SendCodeWindowUpdateCommands(CExoString sFileName, int32_t nLineNumber) {
    if (m_sCurrentSourceFile != "") {
        ClearCurrentSourceFile();
    }

    if (sFileName != m_sCurrentSourceFile) {
        m_pSendBuffer[0] = 'G';
        m_pSendBuffer[1] = '1';
        m_pSendBuffer[2] = 'C';
        m_pSendBuffer[3] = 'e';
        m_nSendBufferSize = 4;
        SendDebuggerPacket();

        m_pSendBuffer[0] = 'G';
        m_pSendBuffer[1] = '1';
        m_pSendBuffer[2] = 'N';
        m_pSendBuffer[3] = 'e';
        m_nSendBufferSize = 4;
        SendDebuggerPacket();

        uint32_t nEnd = 0;
        char* pSourceData;
        uint32_t nSourceSize;
        m_sourceFile.LoadScript(sFileName, &pSourceData, &nSourceSize);

        uint32_t nOffset = 0;
        int32_t nLineIndex = 0;
        while (nOffset < nSourceSize) {
            nEnd = nOffset;
            while (nEnd < nSourceSize && pSourceData[nEnd] != '\n' && pSourceData[nEnd] != '\r') {
                nEnd++;
            }

            uint32_t nLineLen = nEnd - nOffset;
            const char* pLineStart = pSourceData + nOffset;
            if (nLineLen >= 0xff0) {
                nLineLen = 0xff0;
            }

            m_pSendBuffer[0] = 'G';
            m_pSendBuffer[1] = '1';
            m_pSendBuffer[2] = 'L';
            m_pSendBuffer[3] = 'i';
            nLineIndex++;
            WriteInt32BigEndian(4, nLineIndex);
            m_pSendBuffer[8] = 's';
            WriteUInt32BigEndian(9, nLineLen);
            memcpy(m_pSendBuffer + 13, pLineStart, nLineLen);
            m_pSendBuffer[nLineLen + 13] = 'e';
            m_nSendBufferSize = nLineLen + 14;
            SendDebuggerPacket();

            char* pCur = pSourceData + nOffset;
            while (nOffset < nSourceSize && *pCur != '\n' && *pCur != '\r') {
                pCur++;
                nOffset++;
            }
            if (nOffset < nSourceSize) {
                if (*pCur == '\n') {
                    pCur++;
                    nOffset++;
                    if (nOffset < nSourceSize && *pCur == '\r') {
                        nOffset++;
                    }
                } else if (*pCur == '\r') {
                    pCur++;
                    nOffset++;
                    if (nOffset < nSourceSize && *pCur == '\n') {
                        nOffset++;
                    }
                }
            }
        }

        m_sourceFile.UnloadScript();
        m_sCurrentSourceFile = sFileName;

        m_pSendBuffer[0] = 'G';
        m_pSendBuffer[1] = '1';
        m_pSendBuffer[2] = 'U';
        m_pSendBuffer[3] = 'e';
        m_nSendBufferSize = 4;
        SendDebuggerPacket();
    }

    m_pSendBuffer[0] = 'G';
    m_pSendBuffer[1] = '1';
    m_pSendBuffer[2] = 'D';
    m_pSendBuffer[3] = 'i';
    WriteInt32BigEndian(4, nLineNumber);
    m_pSendBuffer[8] = 'e';
    m_nSendBufferSize = 9;
    SendDebuggerPacket();
}
