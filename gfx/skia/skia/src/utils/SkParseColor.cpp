





#include <array>
#include "include/utils/SkParse.h"

#include "include/core/SkColor.h"
#include "include/core/SkTypes.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <string_view>

static constexpr const std::string_view gColorNames[] = {
        "aliceblue",
        "antiquewhite",
        "aqua",
        "aquamarine",
        "azure",
        "beige",
        "bisque",
        "black",
        "blanchedalmond",
        "blue",
        "blueviolet",
        "brown",
        "burlywood",
        "cadetblue",
        "chartreuse",
        "chocolate",
        "coral",
        "cornflowerblue",
        "cornsilk",
        "crimson",
        "cyan",
        "darkblue",
        "darkcyan",
        "darkgoldenrod",
        "darkgray",
        "darkgreen",
        "darkkhaki",
        "darkmagenta",
        "darkolivegreen",
        "darkorange",
        "darkorchid",
        "darkred",
        "darksalmon",
        "darkseagreen",
        "darkslateblue",
        "darkslategray",
        "darkturquoise",
        "darkviolet",
        "deeppink",
        "deepskyblue",
        "dimgray",
        "dodgerblue",
        "firebrick",
        "floralwhite",
        "forestgreen",
        "fuchsia",
        "gainsboro",
        "ghostwhite",
        "gold",
        "goldenrod",
        "gray",
        "green",
        "greenyellow",
        "honeydew",
        "hotpink",
        "indianred",
        "indigo",
        "ivory",
        "khaki",
        "lavender",
        "lavenderblush",
        "lawngreen",
        "lemonchiffon",
        "lightblue",
        "lightcoral",
        "lightcyan",
        "lightgoldenrodyellow",
        "lightgreen",
        "lightgrey",
        "lightpink",
        "lightsalmon",
        "lightseagreen",
        "lightskyblue",
        "lightslategray",
        "lightsteelblue",
        "lightyellow",
        "lime",
        "limegreen",
        "linen",
        "magenta",
        "maroon",
        "mediumaquamarine",
        "mediumblue",
        "mediumorchid",
        "mediumpurple",
        "mediumseagreen",
        "mediumslateblue",
        "mediumspringgreen",
        "mediumturquoise",
        "mediumvioletred",
        "midnightblue",
        "mintcream",
        "mistyrose",
        "moccasin",
        "navajowhite",
        "navy",
        "oldlace",
        "olive",
        "olivedrab",
        "orange",
        "orangered",
        "orchid",
        "palegoldenrod",
        "palegreen",
        "paleturquoise",
        "palevioletred",
        "papayawhip",
        "peachpuff",
        "peru",
        "pink",
        "plum",
        "powderblue",
        "purple",
        "red",
        "rosybrown",
        "royalblue",
        "saddlebrown",
        "salmon",
        "sandybrown",
        "seagreen",
        "seashell",
        "sienna",
        "silver",
        "skyblue",
        "slateblue",
        "slategray",
        "snow",
        "springgreen",
        "steelblue",
        "tan",
        "teal",
        "thistle",
        "tomato",
        "turquoise",
        "violet",
        "wheat",
        "white",
        "whitesmoke",
        "yellow",
        "yellowgreen",
};

struct ColorRec {
    uint8_t     r, g, b;
}; static constexpr auto gColors = std::to_array<ColorRec>({
    ColorRec{ 0xf0,0xf8,0xff }, 
    ColorRec{ 0xfa,0xeb,0xd7 }, 
    ColorRec{ 0x00,0xff,0xff }, 
    ColorRec{ 0x7f,0xff,0xd4 }, 
    ColorRec{ 0xf0,0xff,0xff }, 
    ColorRec{ 0xf5,0xf5,0xdc }, 
    ColorRec{ 0xff,0xe4,0xc4 }, 
    ColorRec{ 0x00,0x00,0x00 }, 
    ColorRec{ 0xff,0xeb,0xcd }, 
    ColorRec{ 0x00,0x00,0xff }, 
    ColorRec{ 0x8a,0x2b,0xe2 }, 
    ColorRec{ 0xa5,0x2a,0x2a }, 
    ColorRec{ 0xde,0xb8,0x87 }, 
    ColorRec{ 0x5f,0x9e,0xa0 }, 
    ColorRec{ 0x7f,0xff,0x00 }, 
    ColorRec{ 0xd2,0x69,0x1e }, 
    ColorRec{ 0xff,0x7f,0x50 }, 
    ColorRec{ 0x64,0x95,0xed }, 
    ColorRec{ 0xff,0xf8,0xdc }, 
    ColorRec{ 0xdc,0x14,0x3c }, 
    ColorRec{ 0x00,0xff,0xff }, 
    ColorRec{ 0x00,0x00,0x8b }, 
    ColorRec{ 0x00,0x8b,0x8b }, 
    ColorRec{ 0xb8,0x86,0x0b }, 
    ColorRec{ 0xa9,0xa9,0xa9 }, 
    ColorRec{ 0x00,0x64,0x00 }, 
    ColorRec{ 0xbd,0xb7,0x6b }, 
    ColorRec{ 0x8b,0x00,0x8b }, 
    ColorRec{ 0x55,0x6b,0x2f }, 
    ColorRec{ 0xff,0x8c,0x00 }, 
    ColorRec{ 0x99,0x32,0xcc }, 
    ColorRec{ 0x8b,0x00,0x00 }, 
    ColorRec{ 0xe9,0x96,0x7a }, 
    ColorRec{ 0x8f,0xbc,0x8f }, 
    ColorRec{ 0x48,0x3d,0x8b }, 
    ColorRec{ 0x2f,0x4f,0x4f }, 
    ColorRec{ 0x00,0xce,0xd1 }, 
    ColorRec{ 0x94,0x00,0xd3 }, 
    ColorRec{ 0xff,0x14,0x93 }, 
    ColorRec{ 0x00,0xbf,0xff }, 
    ColorRec{ 0x69,0x69,0x69 }, 
    ColorRec{ 0x1e,0x90,0xff }, 
    ColorRec{ 0xb2,0x22,0x22 }, 
    ColorRec{ 0xff,0xfa,0xf0 }, 
    ColorRec{ 0x22,0x8b,0x22 }, 
    ColorRec{ 0xff,0x00,0xff }, 
    ColorRec{ 0xdc,0xdc,0xdc }, 
    ColorRec{ 0xf8,0xf8,0xff }, 
    ColorRec{ 0xff,0xd7,0x00 }, 
    ColorRec{ 0xda,0xa5,0x20 }, 
    ColorRec{ 0x80,0x80,0x80 }, 
    ColorRec{ 0x00,0x80,0x00 }, 
    ColorRec{ 0xad,0xff,0x2f }, 
    ColorRec{ 0xf0,0xff,0xf0 }, 
    ColorRec{ 0xff,0x69,0xb4 }, 
    ColorRec{ 0xcd,0x5c,0x5c }, 
    ColorRec{ 0x4b,0x00,0x82 }, 
    ColorRec{ 0xff,0xff,0xf0 }, 
    ColorRec{ 0xf0,0xe6,0x8c }, 
    ColorRec{ 0xe6,0xe6,0xfa }, 
    ColorRec{ 0xff,0xf0,0xf5 }, 
    ColorRec{ 0x7c,0xfc,0x00 }, 
    ColorRec{ 0xff,0xfa,0xcd }, 
    ColorRec{ 0xad,0xd8,0xe6 }, 
    ColorRec{ 0xf0,0x80,0x80 }, 
    ColorRec{ 0xe0,0xff,0xff }, 
    ColorRec{ 0xfa,0xfa,0xd2 }, 
    ColorRec{ 0x90,0xee,0x90 }, 
    ColorRec{ 0xd3,0xd3,0xd3 }, 
    ColorRec{ 0xff,0xb6,0xc1 }, 
    ColorRec{ 0xff,0xa0,0x7a }, 
    ColorRec{ 0x20,0xb2,0xaa }, 
    ColorRec{ 0x87,0xce,0xfa }, 
    ColorRec{ 0x77,0x88,0x99 }, 
    ColorRec{ 0xb0,0xc4,0xde }, 
    ColorRec{ 0xff,0xff,0xe0 }, 
    ColorRec{ 0x00,0xff,0x00 }, 
    ColorRec{ 0x32,0xcd,0x32 }, 
    ColorRec{ 0xfa,0xf0,0xe6 }, 
    ColorRec{ 0xff,0x00,0xff }, 
    ColorRec{ 0x80,0x00,0x00 }, 
    ColorRec{ 0x66,0xcd,0xaa }, 
    ColorRec{ 0x00,0x00,0xcd }, 
    ColorRec{ 0xba,0x55,0xd3 }, 
    ColorRec{ 0x93,0x70,0xdb }, 
    ColorRec{ 0x3c,0xb3,0x71 }, 
    ColorRec{ 0x7b,0x68,0xee }, 
    ColorRec{ 0x00,0xfa,0x9a }, 
    ColorRec{ 0x48,0xd1,0xcc }, 
    ColorRec{ 0xc7,0x15,0x85 }, 
    ColorRec{ 0x19,0x19,0x70 }, 
    ColorRec{ 0xf5,0xff,0xfa }, 
    ColorRec{ 0xff,0xe4,0xe1 }, 
    ColorRec{ 0xff,0xe4,0xb5 }, 
    ColorRec{ 0xff,0xde,0xad }, 
    ColorRec{ 0x00,0x00,0x80 }, 
    ColorRec{ 0xfd,0xf5,0xe6 }, 
    ColorRec{ 0x80,0x80,0x00 }, 
    ColorRec{ 0x6b,0x8e,0x23 }, 
    ColorRec{ 0xff,0xa5,0x00 }, 
    ColorRec{ 0xff,0x45,0x00 }, 
    ColorRec{ 0xda,0x70,0xd6 }, 
    ColorRec{ 0xee,0xe8,0xaa }, 
    ColorRec{ 0x98,0xfb,0x98 }, 
    ColorRec{ 0xaf,0xee,0xee }, 
    ColorRec{ 0xdb,0x70,0x93 }, 
    ColorRec{ 0xff,0xef,0xd5 }, 
    ColorRec{ 0xff,0xda,0xb9 }, 
    ColorRec{ 0xcd,0x85,0x3f }, 
    ColorRec{ 0xff,0xc0,0xcb }, 
    ColorRec{ 0xdd,0xa0,0xdd }, 
    ColorRec{ 0xb0,0xe0,0xe6 }, 
    ColorRec{ 0x80,0x00,0x80 }, 
    ColorRec{ 0xff,0x00,0x00 }, 
    ColorRec{ 0xbc,0x8f,0x8f }, 
    ColorRec{ 0x41,0x69,0xe1 }, 
    ColorRec{ 0x8b,0x45,0x13 }, 
    ColorRec{ 0xfa,0x80,0x72 }, 
    ColorRec{ 0xf4,0xa4,0x60 }, 
    ColorRec{ 0x2e,0x8b,0x57 }, 
    ColorRec{ 0xff,0xf5,0xee }, 
    ColorRec{ 0xa0,0x52,0x2d }, 
    ColorRec{ 0xc0,0xc0,0xc0 }, 
    ColorRec{ 0x87,0xce,0xeb }, 
    ColorRec{ 0x6a,0x5a,0xcd }, 
    ColorRec{ 0x70,0x80,0x90 }, 
    ColorRec{ 0xff,0xfa,0xfa }, 
    ColorRec{ 0x00,0xff,0x7f }, 
    ColorRec{ 0x46,0x82,0xb4 }, 
    ColorRec{ 0xd2,0xb4,0x8c }, 
    ColorRec{ 0x00,0x80,0x80 }, 
    ColorRec{ 0xd8,0xbf,0xd8 }, 
    ColorRec{ 0xff,0x63,0x47 }, 
    ColorRec{ 0x40,0xe0,0xd0 }, 
    ColorRec{ 0xee,0x82,0xee }, 
    ColorRec{ 0xf5,0xde,0xb3 }, 
    ColorRec{ 0xff,0xff,0xff }, 
    ColorRec{ 0xf5,0xf5,0xf5 }, 
    ColorRec{ 0xff,0xff,0x00 }, 
    ColorRec{ 0x9a,0xcd,0x32 }, 
});

const char* SkParse::FindNamedColor(const char* name, size_t len, SkColor* color) {
    std::string_view key(name, len);
    const auto rec = std::lower_bound(std::begin(gColorNames), std::end(gColorNames), key);

    if (rec == std::end(gColorNames) || *rec != key) {
        return nullptr;
    }

    if (color) {
        int index = rec - gColorNames;
        *color = SkColorSetRGB(gColors[index].r, gColors[index].g, gColors[index].b);
    }

    return name + len;
}


















static inline unsigned nib2byte(unsigned n)
{
    SkASSERT((n & ~0xF) == 0);
    return (n << 4) | n;
}

const char* SkParse::FindColor(const char* value, SkColor* colorPtr) {
    unsigned int oldAlpha = SkColorGetA(*colorPtr);
    if (value[0] == '#') {
        uint32_t    hex;
        const char* end = SkParse::FindHex(value + 1, &hex);

        if (end == nullptr)
            return end;
        size_t len = end - value - 1;
        if (len == 3 || len == 4) {
            unsigned a = len == 4 ? nib2byte(hex >> 12) : oldAlpha;
            unsigned r = nib2byte((hex >> 8) & 0xF);
            unsigned g = nib2byte((hex >> 4) & 0xF);
            unsigned b = nib2byte(hex & 0xF);
            *colorPtr = SkColorSetARGB(a, r, g, b);
            return end;
        } else if (len == 6 || len == 8) {
            if (len == 6)
                hex |= oldAlpha << 24;
            *colorPtr = hex;
            return end;
        } else {

            return nullptr;
        }








        



    } else
        return FindNamedColor(value, strlen(value), colorPtr);
}
