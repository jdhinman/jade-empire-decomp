// Function: je_res_0069c230
// Address:  0x0069c230 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:06:45.731Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069c230
/*
 * Notes:
 * CScriptPacketReader::ReadPacketChunk acquires a buffered data chunk up to 4096 bytes from an underlying stream, parses every serialized record within it, and releases the chunk.
 * 
 * Parameters: None (implicit this in ECX). Returns 1 on success (including when BeginReadChunk returns a status other than 1), or 0 if ParseNextRecord fails mid-chunk.
 * 
 * Key fields: CScriptPacketReader::m_pContext (+0x00, pointing to CStreamContext with CDataStream* m_pStream at +0x3B8), m_pBuffer (+0x08), and m_nBufferSize (+0x0C). CDataStream exposes BeginReadChunk at vtable +0x48 and EndReadChunk at vtable +0x4C.
 * 
 * Algorithm: Sets m_nBufferSize = 4096 (0x1000) and calls m_pContext->m_pStream->BeginReadChunk(&m_pBuffer, &m_nBufferSize). If it returns 1, initializes local nOffset = 0 and loops calling ParseNextRecord(&nOffset) until nOffset >= m_nBufferSize, returning 0 immediately on any parse failure, then resets m_nBufferSize = 4096. Finally calls m_pContext->m_pStream->EndReadChunk() and returns 1.
 * 
 * Compiler codegen details: MSVC 7.1 holds &m_nBufferSize in edi across the entire function and allocates a single 4-byte stack slot (push ecx / pop ecx) for nOffset.
 */

class CDataStream {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44();
    virtual int BeginReadChunk(void** ppOutBuf, int* pInOutSize);
    virtual void EndReadChunk();
};

struct CStreamContext {
    int m_nPad0[238];
    CDataStream* m_pStream;
};

class CScriptPacketReader {
public:
    CStreamContext* m_pContext;
    int m_nPad4;
    void* m_pBuffer;
    int m_nBufferSize;

    int ParseNextRecord(int* pOffset);
    int ReadPacketChunk();
};

int CScriptPacketReader::ReadPacketChunk() {
    m_nBufferSize = 4096;
    if (m_pContext->m_pStream->BeginReadChunk(&m_pBuffer, &m_nBufferSize) == 1) {
        int nOffset = 0;
        do {
            if (ParseNextRecord(&nOffset) == 0) {
                return 0;
            }
        } while (nOffset < m_nBufferSize);
        m_nBufferSize = 4096;
    }
    m_pContext->m_pStream->EndReadChunk();
    return 1;
}
