






#ifndef SkStrikeRef_DEFINED
#define SkStrikeRef_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/core/SkScalar.h"
#include "include/core/SkSpan.h"
#include "include/core/SkTypes.h"

class SkFont;
class SkStrike;
struct SkRect;













class SK_API SkStrikeRef {
public:
    SkStrikeRef();
    ~SkStrikeRef();

    SkStrikeRef(const SkStrikeRef&);
    SkStrikeRef& operator=(const SkStrikeRef&);
    SkStrikeRef(SkStrikeRef&&);
    SkStrikeRef& operator=(SkStrikeRef&&);

    
    explicit operator bool() const { return fStrike != nullptr; }

    





    void getWidths(SkSpan<const SkGlyphID> glyphs, SkSpan<SkScalar> widths) const;

    




    SkScalar getWidth(SkGlyphID glyph) const;

    









    void getWidthsStrided(unsigned count,
                          SkSpan<const uint32_t> glyphs,
                          unsigned glyph_stride_32,
                          SkSpan<SkScalar> advances,
                          unsigned advance_stride_32) const;

    






    void getWidthsStrided(unsigned count,
                          const uint32_t* first_glyph,
                          unsigned glyph_stride_32,
                          SkScalar* first_advance,
                          unsigned advance_stride_32) const;

    







    void getWidthsBounds(SkSpan<const SkGlyphID> glyphs,
                         SkSpan<SkScalar> widths,
                         SkSpan<SkRect> bounds) const;

private:
    friend class SkFont;
    SkStrikeRef(sk_sp<SkStrike> strike, SkScalar strikeToSourceScale);

    sk_sp<SkStrike> fStrike;
    SkScalar fStrikeToSourceScale = 0;
};

#endif  
