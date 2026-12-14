// Function: je_res_00663480
// Address:  0x00663480 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:24.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663480
/*
 * Notes:
 * Subsystem & Role:
 * Resource archive reader cleanup helper CResArchiveReader::CloseIfOpen in Resource_Scripting.cpp. Checks whether the reader's open flag at offset +0x04 is non-zero; if open, closes the embedded CResStreamHandle at offset +0x08 (0x00664ED0) and clears m_bIsOpen to 0.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResArchiveReader* containing:
 *   - +0x04: int m_bIsOpen (non-zero while archive stream is open).
 *   - +0x08: CResStreamHandle m_stream closed via 0x00664ED0.
 * 
 * Algorithm & Side Effects:
 * 1. Checks m_bIsOpen (+0x04); returns immediately if 0.
 * 2. Calls m_stream.Close() on &this->m_stream (esi + 0x08) and clears m_bIsOpen to 0.
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 guarded cleanup method cleanly with zero stack delta.
 */

class CResStreamHandle {
public:
    void Close();
};

class CResArchiveReader {
public:
    unsigned char m_pad00[0x4];
    int m_bIsOpen;
    CResStreamHandle m_stream;

    void CloseIfOpen();
};

void CResArchiveReader::CloseIfOpen() {
    if (m_bIsOpen != 0) {
        m_stream.Close();
        m_bIsOpen = 0;
    }
}
