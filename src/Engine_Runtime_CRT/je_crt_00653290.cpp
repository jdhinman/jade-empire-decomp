// Function: je_crt_00653290
// Address:  0x00653290 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:16:55.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653290
/*
 * Notes:
 * This utility formats the current wall-clock timestamp as a CExoString for logging, debug output, or save/screenshot labeling. It fills a 12-byte _timeb structure via _ftime(&tb), converts tb.time to a human-readable ASCII date/time string via ctime(&tb.time), constructs a CExoString, and truncates it to 19 characters with SubString(0, 19) (producing the Www Mmm dd hh:mm:ss prefix without the trailing year and newline). If the caller-supplied sSuffix has GetLength() > 0, it concatenates sSuffix via CExoString::operator+ before returning the formatted string by value.
 */

typedef int int32_t;

struct TimeB {
    int32_t time;
    unsigned short millitm;
    short timezone;
    short dstflag;
};

extern "C" {
    void __cdecl GetFTime(TimeB* pTime);
    char* __cdecl FormatCTime(const int32_t* pTime);
}

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szStr);
    CExoString(const CExoString& rhs);
    ~CExoString();

    CExoString& operator=(const CExoString& rhs);
    CExoString SubString(int32_t nStart, int32_t nCount) const;
    int32_t GetLength() const;
    CExoString operator+(const CExoString& rhs) const;
};

struct CLogUtil {
    CExoString MakeTimestamp(const CExoString& sSuffix);
};

CExoString CLogUtil::MakeTimestamp(const CExoString& sSuffix) {
    TimeB tb;
    GetFTime(&tb);
    CExoString sOut(FormatCTime(&tb.time));
    sOut = sOut.SubString(0, 19);
    if (sSuffix.GetLength() > 0) {
        sOut = sOut + sSuffix;
    }
    return sOut;
}
