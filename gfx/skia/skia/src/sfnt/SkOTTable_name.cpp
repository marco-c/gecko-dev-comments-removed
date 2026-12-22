






#include "src/sfnt/SkOTTable_name.h"

#include "src/core/SkEndian.h"
#include "src/core/SkStringUtils.h"
#include "src/core/SkTSearch.h"
#include "src/core/SkUTF.h"

#include <array>

static SkUnichar next_unichar_UTF16BE(const uint8_t** srcPtr, size_t* length) {
    SkASSERT(srcPtr && *srcPtr && length);
    SkASSERT(*length > 0);

    uint16_t leading;
    if (*length < sizeof(leading)) {
        *length = 0;
        return 0xFFFD;
    }
    memcpy(&leading, *srcPtr, sizeof(leading));
    *srcPtr += sizeof(leading);
    *length -= sizeof(leading);
    SkUnichar c = SkEndian_SwapBE16(leading);

    if (SkUTF::IsTrailingSurrogateUTF16(c)) {
        return 0xFFFD;
    }
    if (SkUTF::IsLeadingSurrogateUTF16(c)) {
        uint16_t trailing;
        if (*length < sizeof(trailing)) {
            *length = 0;
            return 0xFFFD;
        }
        memcpy(&trailing, *srcPtr, sizeof(trailing));
        SkUnichar c2 = SkEndian_SwapBE16(trailing);
        if (!SkUTF::IsTrailingSurrogateUTF16(c2)) {
            return 0xFFFD;
        }
        *srcPtr += sizeof(trailing);
        *length -= sizeof(trailing);

        c = (c << 10) + c2 + (0x10000 - (0xD800 << 10) - 0xDC00);
    }
    return c;
}

static void SkString_from_UTF16BE(const uint8_t* utf16be, size_t length, SkString& utf8) {
    
    SkASSERT(utf16be != nullptr);

    utf8.reset();
    while (length) {
        utf8.appendUnichar(next_unichar_UTF16BE(&utf16be, &length));
    }
}






static constexpr std::array<uint16_t, 0x80> UnicodeFromMacRoman = {
        0x00C4, 0x00C5, 0x00C7, 0x00C9, 0x00D1, 0x00D6, 0x00DC, 0x00E1,
        0x00E0, 0x00E2, 0x00E4, 0x00E3, 0x00E5, 0x00E7, 0x00E9, 0x00E8,
        0x00EA, 0x00EB, 0x00ED, 0x00EC, 0x00EE, 0x00EF, 0x00F1, 0x00F3,
        0x00F2, 0x00F4, 0x00F6, 0x00F5, 0x00FA, 0x00F9, 0x00FB, 0x00FC,
        0x2020, 0x00B0, 0x00A2, 0x00A3, 0x00A7, 0x2022, 0x00B6, 0x00DF,
        0x00AE, 0x00A9, 0x2122, 0x00B4, 0x00A8, 0x2260, 0x00C6, 0x00D8,
        0x221E, 0x00B1, 0x2264, 0x2265, 0x00A5, 0x00B5, 0x2202, 0x2211,
        0x220F, 0x03C0, 0x222B, 0x00AA, 0x00BA, 0x03A9, 0x00E6, 0x00F8,
        0x00BF, 0x00A1, 0x00AC, 0x221A, 0x0192, 0x2248, 0x2206, 0x00AB,
        0x00BB, 0x2026, 0x00A0, 0x00C0, 0x00C3, 0x00D5, 0x0152, 0x0153,
        0x2013, 0x2014, 0x201C, 0x201D, 0x2018, 0x2019, 0x00F7, 0x25CA,
        0x00FF, 0x0178, 0x2044, 0x20AC, 0x2039, 0x203A, 0xFB01, 0xFB02,
        0x2021, 0x00B7, 0x201A, 0x201E, 0x2030, 0x00C2, 0x00CA, 0x00C1,
        0x00CB, 0x00C8, 0x00CD, 0x00CE, 0x00CF, 0x00CC, 0x00D3, 0x00D4,
        0xF8FF, 0x00D2, 0x00DA, 0x00DB, 0x00D9, 0x0131, 0x02C6, 0x02DC,
        0x00AF, 0x02D8, 0x02D9, 0x02DA, 0x00B8, 0x02DD, 0x02DB, 0x02C7,
};

static void SkStringFromMacRoman(const uint8_t* macRoman, size_t length, SkString& utf8) {
    utf8.reset();
    for (size_t i = 0; i < length; ++i) {
        utf8.appendUnichar(macRoman[i] < 0x80 ? macRoman[i]
                                              : UnicodeFromMacRoman[macRoman[i] - 0x80]);
    }
}

struct BCP47FromLanguageId {
    uint16_t languageID;
    const char* bcp47;
};
static constexpr auto BCP47FromLanguageID = std::to_array<BCP47FromLanguageId>({
        



        BCP47FromLanguageId{     0,           "en"}, 
        BCP47FromLanguageId{     1,           "fr"}, 
        BCP47FromLanguageId{     2,           "de"}, 
        BCP47FromLanguageId{     3,           "it"}, 
        BCP47FromLanguageId{     4,           "nl"}, 
        BCP47FromLanguageId{     5,           "sv"}, 
        BCP47FromLanguageId{     6,           "es"}, 
        BCP47FromLanguageId{     7,           "da"}, 
        BCP47FromLanguageId{     8,           "pt"}, 
        BCP47FromLanguageId{     9,           "nb"}, 
        BCP47FromLanguageId{    10,           "he"}, 
        BCP47FromLanguageId{    11,           "ja"}, 
        BCP47FromLanguageId{    12,           "ar"}, 
        BCP47FromLanguageId{    13,           "fi"}, 
        BCP47FromLanguageId{    14,           "el"}, 
        BCP47FromLanguageId{    15,           "is"}, 
        BCP47FromLanguageId{    16,           "mt"}, 
        BCP47FromLanguageId{    17,           "tr"}, 
        BCP47FromLanguageId{    18,           "hr"}, 
        BCP47FromLanguageId{    19,      "zh-Hant"}, 
        BCP47FromLanguageId{    20,           "ur"}, 
        BCP47FromLanguageId{    21,           "hi"}, 
        BCP47FromLanguageId{    22,           "th"}, 
        BCP47FromLanguageId{    23,           "ko"}, 
        BCP47FromLanguageId{    24,           "lt"}, 
        BCP47FromLanguageId{    25,           "pl"}, 
        BCP47FromLanguageId{    26,           "hu"}, 
        BCP47FromLanguageId{    27,           "et"}, 
        BCP47FromLanguageId{    28,           "lv"}, 
        BCP47FromLanguageId{    29,           "se"}, 
        BCP47FromLanguageId{    30,           "fo"}, 
        BCP47FromLanguageId{    31,           "fa"}, 
        BCP47FromLanguageId{    32,           "ru"}, 
        BCP47FromLanguageId{    33,      "zh-Hans"}, 
        BCP47FromLanguageId{    34,           "nl"}, 
        BCP47FromLanguageId{    35,           "ga"}, 
        BCP47FromLanguageId{    36,           "sq"}, 
        BCP47FromLanguageId{    37,           "ro"}, 
        BCP47FromLanguageId{    38,           "cs"}, 
        BCP47FromLanguageId{    39,           "sk"}, 
        BCP47FromLanguageId{    40,           "sl"}, 
        BCP47FromLanguageId{    41,           "yi"}, 
        BCP47FromLanguageId{    42,           "sr"}, 
        BCP47FromLanguageId{    43,           "mk"}, 
        BCP47FromLanguageId{    44,           "bg"}, 
        BCP47FromLanguageId{    45,           "uk"}, 
        BCP47FromLanguageId{    46,           "be"}, 
        BCP47FromLanguageId{    47,           "uz"}, 
        BCP47FromLanguageId{    48,           "kk"}, 
        BCP47FromLanguageId{    49,      "az-Cyrl"}, 
        BCP47FromLanguageId{    50,      "az-Arab"}, 
        BCP47FromLanguageId{    51,           "hy"}, 
        BCP47FromLanguageId{    52,           "ka"}, 
        BCP47FromLanguageId{    53,           "mo"}, 
        BCP47FromLanguageId{    54,           "ky"}, 
        BCP47FromLanguageId{    55,           "tg"}, 
        BCP47FromLanguageId{    56,           "tk"}, 
        BCP47FromLanguageId{    57,      "mn-Mong"}, 
        BCP47FromLanguageId{    58,      "mn-Cyrl"}, 
        BCP47FromLanguageId{    59,           "ps"}, 
        BCP47FromLanguageId{    60,           "ku"}, 
        BCP47FromLanguageId{    61,           "ks"}, 
        BCP47FromLanguageId{    62,           "sd"}, 
        BCP47FromLanguageId{    63,           "bo"}, 
        BCP47FromLanguageId{    64,           "ne"}, 
        BCP47FromLanguageId{    65,           "sa"}, 
        BCP47FromLanguageId{    66,           "mr"}, 
        BCP47FromLanguageId{    67,           "bn"}, 
        BCP47FromLanguageId{    68,           "as"}, 
        BCP47FromLanguageId{    69,           "gu"}, 
        BCP47FromLanguageId{    70,           "pa"}, 
        BCP47FromLanguageId{    71,           "or"}, 
        BCP47FromLanguageId{    72,           "ml"}, 
        BCP47FromLanguageId{    73,           "kn"}, 
        BCP47FromLanguageId{    74,           "ta"}, 
        BCP47FromLanguageId{    75,           "te"}, 
        BCP47FromLanguageId{    76,           "si"}, 
        BCP47FromLanguageId{    77,           "my"}, 
        BCP47FromLanguageId{    78,           "km"}, 
        BCP47FromLanguageId{    79,           "lo"}, 
        BCP47FromLanguageId{    80,           "vi"}, 
        BCP47FromLanguageId{    81,           "id"}, 
        BCP47FromLanguageId{    82,           "tl"}, 
        BCP47FromLanguageId{    83,      "ms-Latn"}, 
        BCP47FromLanguageId{    84,      "ms-Arab"}, 
        BCP47FromLanguageId{    85,           "am"}, 
        BCP47FromLanguageId{    86,           "ti"}, 
        BCP47FromLanguageId{    87,           "om"}, 
        BCP47FromLanguageId{    88,           "so"}, 
        BCP47FromLanguageId{    89,           "sw"}, 
        BCP47FromLanguageId{    90,           "rw"}, 
        BCP47FromLanguageId{    91,           "rn"}, 
        BCP47FromLanguageId{    92,           "ny"}, 
        BCP47FromLanguageId{    93,           "mg"}, 
        BCP47FromLanguageId{    94,           "eo"}, 
        BCP47FromLanguageId{   128,           "cy"}, 
        BCP47FromLanguageId{   129,           "eu"}, 
        BCP47FromLanguageId{   130,           "ca"}, 
        BCP47FromLanguageId{   131,           "la"}, 
        BCP47FromLanguageId{   132,           "qu"}, 
        BCP47FromLanguageId{   133,           "gn"}, 
        BCP47FromLanguageId{   134,           "ay"}, 
        BCP47FromLanguageId{   135,           "tt"}, 
        BCP47FromLanguageId{   136,           "ug"}, 
        BCP47FromLanguageId{   137,           "dz"}, 
        BCP47FromLanguageId{   138,      "jv-Latn"}, 
        BCP47FromLanguageId{   139,      "su-Latn"}, 
        BCP47FromLanguageId{   140,           "gl"}, 
        BCP47FromLanguageId{   141,           "af"}, 
        BCP47FromLanguageId{   142,           "br"}, 
        BCP47FromLanguageId{   143,           "iu"}, 
        BCP47FromLanguageId{   144,           "gd"}, 
        BCP47FromLanguageId{   145,           "gv"}, 
        BCP47FromLanguageId{   146,           "ga"}, 
        BCP47FromLanguageId{   147,           "to"}, 
        BCP47FromLanguageId{   148,           "el"}, 
                                                     
        BCP47FromLanguageId{   149,           "kl"}, 
        BCP47FromLanguageId{   150,      "az-Latn"}, 
        BCP47FromLanguageId{   151,           "nn"}, 

        





        BCP47FromLanguageId{0x0401,        "ar-SA"}, 
        BCP47FromLanguageId{0x0402,        "bg-BG"}, 
        BCP47FromLanguageId{0x0403,        "ca-ES"}, 
        BCP47FromLanguageId{0x0404,        "zh-TW"}, 
        BCP47FromLanguageId{0x0405,        "cs-CZ"}, 
        BCP47FromLanguageId{0x0406,        "da-DK"}, 
        BCP47FromLanguageId{0x0407,        "de-DE"}, 
        BCP47FromLanguageId{0x0408,        "el-GR"}, 
        BCP47FromLanguageId{0x0409,        "en-US"}, 
        BCP47FromLanguageId{0x040a, "es-ES_tradnl"}, 
        BCP47FromLanguageId{0x040b,        "fi-FI"}, 
        BCP47FromLanguageId{0x040c,        "fr-FR"}, 
        BCP47FromLanguageId{0x040d,        "he-IL"}, 
        BCP47FromLanguageId{0x040d,           "he"}, 
        BCP47FromLanguageId{0x040e,        "hu-HU"}, 
        BCP47FromLanguageId{0x040e,           "hu"}, 
        BCP47FromLanguageId{0x040f,        "is-IS"}, 
        BCP47FromLanguageId{0x0410,        "it-IT"}, 
        BCP47FromLanguageId{0x0411,        "ja-JP"}, 
        BCP47FromLanguageId{0x0412,        "ko-KR"}, 
        BCP47FromLanguageId{0x0413,        "nl-NL"}, 
        BCP47FromLanguageId{0x0414,        "nb-NO"}, 
        BCP47FromLanguageId{0x0415,        "pl-PL"}, 
        BCP47FromLanguageId{0x0416,        "pt-BR"}, 
        BCP47FromLanguageId{0x0417,        "rm-CH"}, 
        BCP47FromLanguageId{0x0418,        "ro-RO"}, 
        BCP47FromLanguageId{0x0419,        "ru-RU"}, 
        BCP47FromLanguageId{0x041a,        "hr-HR"}, 
        BCP47FromLanguageId{0x041b,        "sk-SK"}, 
        BCP47FromLanguageId{0x041c,        "sq-AL"}, 
        BCP47FromLanguageId{0x041d,        "sv-SE"}, 
        BCP47FromLanguageId{0x041e,        "th-TH"}, 
        BCP47FromLanguageId{0x041f,        "tr-TR"}, 
        BCP47FromLanguageId{0x0420,        "ur-PK"}, 
        BCP47FromLanguageId{0x0421,        "id-ID"}, 
        BCP47FromLanguageId{0x0422,        "uk-UA"}, 
        BCP47FromLanguageId{0x0423,        "be-BY"}, 
        BCP47FromLanguageId{0x0424,        "sl-SI"}, 
        BCP47FromLanguageId{0x0425,        "et-EE"}, 
        BCP47FromLanguageId{0x0426,        "lv-LV"}, 
        BCP47FromLanguageId{0x0427,        "lt-LT"}, 
        BCP47FromLanguageId{0x0428,   "tg-Cyrl-TJ"}, 
        BCP47FromLanguageId{0x0429,        "fa-IR"}, 
        BCP47FromLanguageId{0x042a,        "vi-VN"}, 
        BCP47FromLanguageId{0x042b,        "hy-AM"}, 
        BCP47FromLanguageId{0x042c,   "az-Latn-AZ"}, 
        BCP47FromLanguageId{0x042d,        "eu-ES"}, 
        BCP47FromLanguageId{0x042e,       "hsb-DE"}, 
        BCP47FromLanguageId{0x042f,        "mk-MK"}, 
        BCP47FromLanguageId{0x0432,        "tn-ZA"}, 
        BCP47FromLanguageId{0x0434,        "xh-ZA"}, 
        BCP47FromLanguageId{0x0435,        "zu-ZA"}, 
        BCP47FromLanguageId{0x0436,        "af-ZA"}, 
        BCP47FromLanguageId{0x0437,        "ka-GE"}, 
        BCP47FromLanguageId{0x0438,        "fo-FO"}, 
        BCP47FromLanguageId{0x0439,        "hi-IN"}, 
        BCP47FromLanguageId{0x043a,        "mt-MT"}, 
        BCP47FromLanguageId{0x043b,        "se-NO"}, 
        BCP47FromLanguageId{0x043e,        "ms-MY"}, 
        BCP47FromLanguageId{0x043f,        "kk-KZ"}, 
        BCP47FromLanguageId{0x0440,        "ky-KG"}, 
        BCP47FromLanguageId{0x0441,        "sw-KE"}, 
        BCP47FromLanguageId{0x0442,        "tk-TM"}, 
        BCP47FromLanguageId{0x0443,   "uz-Latn-UZ"}, 
        BCP47FromLanguageId{0x0443,           "uz"}, 
        BCP47FromLanguageId{0x0444,        "tt-RU"}, 
        BCP47FromLanguageId{0x0445,        "bn-IN"}, 
        BCP47FromLanguageId{0x0446,        "pa-IN"}, 
        BCP47FromLanguageId{0x0447,        "gu-IN"}, 
        BCP47FromLanguageId{0x0448,        "or-IN"}, 
        BCP47FromLanguageId{0x0449,        "ta-IN"}, 
        BCP47FromLanguageId{0x044a,        "te-IN"}, 
        BCP47FromLanguageId{0x044b,        "kn-IN"}, 
        BCP47FromLanguageId{0x044c,        "ml-IN"}, 
        BCP47FromLanguageId{0x044d,        "as-IN"}, 
        BCP47FromLanguageId{0x044e,        "mr-IN"}, 
        BCP47FromLanguageId{0x044f,        "sa-IN"}, 
        BCP47FromLanguageId{0x0450,      "mn-Cyrl"}, 
        BCP47FromLanguageId{0x0451,        "bo-CN"}, 
        BCP47FromLanguageId{0x0452,        "cy-GB"}, 
        BCP47FromLanguageId{0x0453,        "km-KH"}, 
        BCP47FromLanguageId{0x0454,        "lo-LA"}, 
        BCP47FromLanguageId{0x0456,        "gl-ES"}, 
        BCP47FromLanguageId{0x0457,       "kok-IN"}, 
        BCP47FromLanguageId{0x045a,       "syr-SY"}, 
        BCP47FromLanguageId{0x045b,        "si-LK"}, 
        BCP47FromLanguageId{0x045d,   "iu-Cans-CA"}, 
        BCP47FromLanguageId{0x045e,        "am-ET"}, 
        BCP47FromLanguageId{0x0461,        "ne-NP"}, 
        BCP47FromLanguageId{0x0462,        "fy-NL"}, 
        BCP47FromLanguageId{0x0463,        "ps-AF"}, 
        BCP47FromLanguageId{0x0464,       "fil-PH"}, 
        BCP47FromLanguageId{0x0465,        "dv-MV"}, 
        BCP47FromLanguageId{0x0468,   "ha-Latn-NG"}, 
        BCP47FromLanguageId{0x046a,        "yo-NG"}, 
        BCP47FromLanguageId{0x046b,       "quz-BO"}, 
        BCP47FromLanguageId{0x046c,       "nso-ZA"}, 
        BCP47FromLanguageId{0x046d,        "ba-RU"}, 
        BCP47FromLanguageId{0x046e,        "lb-LU"}, 
        BCP47FromLanguageId{0x046f,        "kl-GL"}, 
        BCP47FromLanguageId{0x0470,        "ig-NG"}, 
        BCP47FromLanguageId{0x0478,        "ii-CN"}, 
        BCP47FromLanguageId{0x047a,       "arn-CL"}, 
        BCP47FromLanguageId{0x047c,       "moh-CA"}, 
        BCP47FromLanguageId{0x047e,        "br-FR"}, 
        BCP47FromLanguageId{0x0480,        "ug-CN"}, 
        BCP47FromLanguageId{0x0481,        "mi-NZ"}, 
        BCP47FromLanguageId{0x0482,        "oc-FR"}, 
        BCP47FromLanguageId{0x0483,        "co-FR"}, 
        BCP47FromLanguageId{0x0484,       "gsw-FR"}, 
        BCP47FromLanguageId{0x0485,       "sah-RU"}, 
        BCP47FromLanguageId{0x0486,       "qut-GT"}, 
        BCP47FromLanguageId{0x0487,        "rw-RW"}, 
        BCP47FromLanguageId{0x0488,        "wo-SN"}, 
        BCP47FromLanguageId{0x048c,       "prs-AF"}, 
        BCP47FromLanguageId{0x0491,        "gd-GB"}, 
        BCP47FromLanguageId{0x0801,        "ar-IQ"}, 
        BCP47FromLanguageId{0x0804,      "zh-Hans"}, 
        BCP47FromLanguageId{0x0807,        "de-CH"}, 
        BCP47FromLanguageId{0x0809,        "en-GB"}, 
        BCP47FromLanguageId{0x080a,        "es-MX"}, 
        BCP47FromLanguageId{0x080c,        "fr-BE"}, 
        BCP47FromLanguageId{0x0810,        "it-CH"}, 
        BCP47FromLanguageId{0x0813,        "nl-BE"}, 
        BCP47FromLanguageId{0x0814,        "nn-NO"}, 
        BCP47FromLanguageId{0x0816,        "pt-PT"}, 
        BCP47FromLanguageId{0x081a,   "sr-Latn-CS"}, 
        BCP47FromLanguageId{0x081d,        "sv-FI"}, 
        BCP47FromLanguageId{0x082c,   "az-Cyrl-AZ"}, 
        BCP47FromLanguageId{0x082e,       "dsb-DE"}, 
        BCP47FromLanguageId{0x082e,          "dsb"}, 
        BCP47FromLanguageId{0x083b,        "se-SE"}, 
        BCP47FromLanguageId{0x083c,        "ga-IE"}, 
        BCP47FromLanguageId{0x083e,        "ms-BN"}, 
        BCP47FromLanguageId{0x0843,   "uz-Cyrl-UZ"}, 
        BCP47FromLanguageId{0x0845,        "bn-BD"}, 
        BCP47FromLanguageId{0x0850,   "mn-Mong-CN"}, 
        BCP47FromLanguageId{0x085d,   "iu-Latn-CA"}, 
        BCP47FromLanguageId{0x085f,  "tzm-Latn-DZ"}, 
        BCP47FromLanguageId{0x086b,       "quz-EC"}, 
        BCP47FromLanguageId{0x0c01,        "ar-EG"}, 
        BCP47FromLanguageId{0x0c04,      "zh-Hant"}, 
        BCP47FromLanguageId{0x0c07,        "de-AT"}, 
        BCP47FromLanguageId{0x0c09,        "en-AU"}, 
        BCP47FromLanguageId{0x0c0a,        "es-ES"}, 
        BCP47FromLanguageId{0x0c0c,        "fr-CA"}, 
        BCP47FromLanguageId{0x0c1a,   "sr-Cyrl-CS"}, 
        BCP47FromLanguageId{0x0c3b,        "se-FI"}, 
        BCP47FromLanguageId{0x0c6b,       "quz-PE"}, 
        BCP47FromLanguageId{0x1001,        "ar-LY"}, 
        BCP47FromLanguageId{0x1004,        "zh-SG"}, 
        BCP47FromLanguageId{0x1007,        "de-LU"}, 
        BCP47FromLanguageId{0x1009,        "en-CA"}, 
        BCP47FromLanguageId{0x100a,        "es-GT"}, 
        BCP47FromLanguageId{0x100c,        "fr-CH"}, 
        BCP47FromLanguageId{0x101a,        "hr-BA"}, 
        BCP47FromLanguageId{0x103b,       "smj-NO"}, 
        BCP47FromLanguageId{0x1401,        "ar-DZ"}, 
        BCP47FromLanguageId{0x1404,        "zh-MO"}, 
        BCP47FromLanguageId{0x1407,        "de-LI"}, 
        BCP47FromLanguageId{0x1409,        "en-NZ"}, 
        BCP47FromLanguageId{0x140a,        "es-CR"}, 
        BCP47FromLanguageId{0x140c,        "fr-LU"}, 
        BCP47FromLanguageId{0x141a,   "bs-Latn-BA"}, 
        BCP47FromLanguageId{0x141a,           "bs"}, 
        BCP47FromLanguageId{0x143b,       "smj-SE"}, 
        BCP47FromLanguageId{0x143b,          "smj"}, 
        BCP47FromLanguageId{0x1801,        "ar-MA"}, 
        BCP47FromLanguageId{0x1809,        "en-IE"}, 
        BCP47FromLanguageId{0x180a,        "es-PA"}, 
        BCP47FromLanguageId{0x180c,        "fr-MC"}, 
        BCP47FromLanguageId{0x181a,   "sr-Latn-BA"}, 
        BCP47FromLanguageId{0x183b,       "sma-NO"}, 
        BCP47FromLanguageId{0x1c01,        "ar-TN"}, 
        BCP47FromLanguageId{0x1c09,        "en-ZA"}, 
        BCP47FromLanguageId{0x1c0a,        "es-DO"}, 
        BCP47FromLanguageId{0x1c1a,   "sr-Cyrl-BA"}, 
        BCP47FromLanguageId{0x1c3b,       "sma-SE"}, 
        BCP47FromLanguageId{0x1c3b,          "sma"}, 
        BCP47FromLanguageId{0x2001,        "ar-OM"}, 
        BCP47FromLanguageId{0x2009,        "en-JM"}, 
        BCP47FromLanguageId{0x200a,        "es-VE"}, 
        BCP47FromLanguageId{0x201a,   "bs-Cyrl-BA"}, 
        BCP47FromLanguageId{0x201a,      "bs-Cyrl"}, 
        BCP47FromLanguageId{0x203b,       "sms-FI"}, 
        BCP47FromLanguageId{0x203b,          "sms"}, 
        BCP47FromLanguageId{0x2401,        "ar-YE"}, 
        BCP47FromLanguageId{0x2409,       "en-029"}, 
        BCP47FromLanguageId{0x240a,        "es-CO"}, 
        BCP47FromLanguageId{0x241a,   "sr-Latn-RS"}, 
        BCP47FromLanguageId{0x243b,       "smn-FI"}, 
        BCP47FromLanguageId{0x2801,        "ar-SY"}, 
        BCP47FromLanguageId{0x2809,        "en-BZ"}, 
        BCP47FromLanguageId{0x280a,        "es-PE"}, 
        BCP47FromLanguageId{0x281a,   "sr-Cyrl-RS"}, 
        BCP47FromLanguageId{0x2c01,        "ar-JO"}, 
        BCP47FromLanguageId{0x2c09,        "en-TT"}, 
        BCP47FromLanguageId{0x2c0a,        "es-AR"}, 
        BCP47FromLanguageId{0x2c1a,   "sr-Latn-ME"}, 
        BCP47FromLanguageId{0x3001,        "ar-LB"}, 
        BCP47FromLanguageId{0x3009,        "en-ZW"}, 
        BCP47FromLanguageId{0x300a,        "es-EC"}, 
        BCP47FromLanguageId{0x301a,   "sr-Cyrl-ME"}, 
        BCP47FromLanguageId{0x3401,        "ar-KW"}, 
        BCP47FromLanguageId{0x3409,        "en-PH"}, 
        BCP47FromLanguageId{0x340a,        "es-CL"}, 
        BCP47FromLanguageId{0x3801,        "ar-AE"}, 
        BCP47FromLanguageId{0x380a,        "es-UY"}, 
        BCP47FromLanguageId{0x3c01,        "ar-BH"}, 
        BCP47FromLanguageId{0x3c0a,        "es-PY"}, 
        BCP47FromLanguageId{0x4001,        "ar-QA"}, 
        BCP47FromLanguageId{0x4009,        "en-IN"}, 
        BCP47FromLanguageId{0x400a,        "es-BO"}, 
        BCP47FromLanguageId{0x4409,        "en-MY"}, 
        BCP47FromLanguageId{0x440a,        "es-SV"}, 
        BCP47FromLanguageId{0x4809,        "en-SG"}, 
        BCP47FromLanguageId{0x480a,        "es-HN"}, 
        BCP47FromLanguageId{0x4c0a,        "es-NI"}, 
        BCP47FromLanguageId{0x500a,        "es-PR"}, 
        BCP47FromLanguageId{0x540a,        "es-US"}, 
});

namespace {
bool BCP47FromLanguageIdLess(const BCP47FromLanguageId& a, const BCP47FromLanguageId& b) {
    return a.languageID < b.languageID;
}
}  

bool SkOTTableName::Iterator::next(SkOTTableName::Iterator::Record& record) {
    SkOTTableName nameTable;
    if (fNameTableSize < sizeof(nameTable)) {
        return false;
    }
    memcpy(&nameTable, fNameTable, sizeof(nameTable));

    const uint8_t* nameRecords = fNameTable + sizeof(nameTable);
    const size_t nameRecordsSize = fNameTableSize - sizeof(nameTable);

    const size_t stringTableOffset = SkEndian_SwapBE16(nameTable.stringOffset);
    if (fNameTableSize < stringTableOffset) {
        return false;
    }
    const uint8_t* stringTable = fNameTable + stringTableOffset;
    const size_t stringTableSize = fNameTableSize - stringTableOffset;

    
    SkOTTableName::Record nameRecord;
    const size_t nameRecordsCount = SkEndian_SwapBE16(nameTable.count);
    const size_t nameRecordsMax = std::min(nameRecordsCount, nameRecordsSize / sizeof(nameRecord));
    do {
        if (fIndex >= nameRecordsMax) {
            return false;
        }

        memcpy(&nameRecord, nameRecords + sizeof(nameRecord)*fIndex, sizeof(nameRecord));
        ++fIndex;
    } while (fType != -1 && nameRecord.nameID.fontSpecific != fType);

    record.type = nameRecord.nameID.fontSpecific;

    
    const size_t nameOffset = SkEndian_SwapBE16(nameRecord.offset);
    const size_t nameLength = SkEndian_SwapBE16(nameRecord.length);
    if (stringTableSize < nameOffset + nameLength) {
        return false; 
    }
    const uint8_t* nameString = stringTable + nameOffset;
    switch (nameRecord.platformID.value) {
        case SkOTTableName::Record::PlatformID::Windows:
            if (SkOTTableName::Record::EncodingID::Windows::UnicodeBMPUCS2
                   != nameRecord.encodingID.windows.value
                && SkOTTableName::Record::EncodingID::Windows::UnicodeUCS4
                   != nameRecord.encodingID.windows.value
                && SkOTTableName::Record::EncodingID::Windows::Symbol
                   != nameRecord.encodingID.windows.value)
            {
                record.name.reset();
                break; 
            }
            [[fallthrough]];
        case SkOTTableName::Record::PlatformID::Unicode:
        case SkOTTableName::Record::PlatformID::ISO:
            SkString_from_UTF16BE(nameString, nameLength, record.name);
            break;

        case SkOTTableName::Record::PlatformID::Macintosh:
            
            if (SkOTTableName::Record::EncodingID::Macintosh::Roman
                != nameRecord.encodingID.macintosh.value)
            {
                record.name.reset();
                break;  
            }
            SkStringFromMacRoman(nameString, nameLength, record.name);
            break;

        case SkOTTableName::Record::PlatformID::Custom:
            
        default:
            SkASSERT(false);
            record.name.reset();
            break;  
    }

    
    const uint16_t languageID = SkEndian_SwapBE16(nameRecord.languageID.languageTagID);

    
    if (SkOTTableName::format_1 == nameTable.format && languageID >= 0x8000) {
        const uint16_t languageTagRecordIndex = languageID - 0x8000;

        if (nameRecordsSize < sizeof(nameRecord)*nameRecordsCount) {
            return false; 
        }
        const uint8_t* format1extData = nameRecords + sizeof(nameRecord)*nameRecordsCount;
        size_t format1extSize = nameRecordsSize - sizeof(nameRecord)*nameRecordsCount;
        SkOTTableName::Format1Ext format1ext;
        if (format1extSize < sizeof(format1ext)) {
            return false; 
        }
        memcpy(&format1ext, format1extData, sizeof(format1ext));

        const uint8_t* languageTagRecords = format1extData + sizeof(format1ext);
        size_t languageTagRecordsSize = format1extSize - sizeof(format1ext);
        if (languageTagRecordIndex < SkEndian_SwapBE16(format1ext.langTagCount)) {
            SkOTTableName::Format1Ext::LangTagRecord languageTagRecord;
            if (languageTagRecordsSize < sizeof(languageTagRecord)*(languageTagRecordIndex+1)) {
                return false; 
            }
            const uint8_t* languageTagData = languageTagRecords
                                           + sizeof(languageTagRecord)*languageTagRecordIndex;
            memcpy(&languageTagRecord, languageTagData, sizeof(languageTagRecord));

            uint16_t languageOffset = SkEndian_SwapBE16(languageTagRecord.offset);
            uint16_t languageLength = SkEndian_SwapBE16(languageTagRecord.length);

            if (fNameTableSize < stringTableOffset + languageOffset + languageLength) {
                return false; 
            }
            const uint8_t* languageString = stringTable + languageOffset;
            SkString_from_UTF16BE(languageString, languageLength, record.language);
            return true;
        }
    }

    
    const BCP47FromLanguageId target = { languageID, "" };
    int languageIndex = SkTSearch<BCP47FromLanguageId, BCP47FromLanguageIdLess>(
            BCP47FromLanguageID.data(), std::size(BCP47FromLanguageID), target, sizeof(target));
    if (languageIndex >= 0) {
        record.language = BCP47FromLanguageID[languageIndex].bcp47;
        return true;
    }

    
    record.language = "und";
    return true;
}
