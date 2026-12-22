





#ifndef LAYOUT_PAINTING_CACHEDWRPATH_H_
#define LAYOUT_PAINTING_CACHEDWRPATH_H_

#include "mozilla/Maybe.h"
#include "mozilla/gfx/Matrix.h"
#include "mozilla/webrender/WebRenderTypes.h"
#include "nsISupportsImpl.h"

namespace mozilla {
class WrPathRecorder;
namespace wr {
class DisplayListBuilder;
}








class CachedWrPath final {
 public:
  NS_INLINE_DECL_REFCOUNTING(CachedWrPath)

  
  bool Matches(const gfx::Matrix& aTransform,
               const gfx::Size& aAntialiasOutset) const;

  
  
  bool MatchesTransform(const gfx::Matrix& aTransform) const;

  
  
  bool IsValid() const { return !!mPath; }

  
  
  wr::LayoutRect ClipRect(const gfx::Matrix& aTransform) const;

  
  
  wr::WrClipId DefineClip(wr::DisplayListBuilder& aBuilder,
                          wr::FillRule aFillRule,
                          const gfx::Matrix& aTransform = gfx::Matrix()) const;

  struct StrokeClip {
    wr::WrClipId mClipId;
    
    wr::LayoutRect mRect;
  };

  
  
  
  
  
  Maybe<StrokeClip> DefineStrokeClip(wr::DisplayListBuilder& aBuilder,
                                     const wr::StrokeStyle& aStyle,
                                     const gfx::Matrix& aTransform) const;

 private:
  friend class WrPathRecorder;

  
  
  
  CachedWrPath(wr::WrPath* aPath, const wr::LayoutRect& aBounds,
               const gfx::Matrix& aTransform,
               const gfx::Size& aAntialiasOutset);
  ~CachedWrPath();

  
  wr::LayoutVector2D TranslationTo(const gfx::Matrix& aTransform) const;

  wr::WrPath* mPath;
  
  
  wr::LayoutRect mBounds;
  
  
  wr::LayoutRect mClipRect;
  gfx::Matrix mTransform;
  
  
  gfx::Size mAntialiasOutset;
};

}  

#endif  
