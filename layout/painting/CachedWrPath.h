





#ifndef LAYOUT_PAINTING_CACHEDWRPATH_H_
#define LAYOUT_PAINTING_CACHEDWRPATH_H_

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

  
  bool Matches(const gfx::Matrix& aTransform) const;

  
  
  bool IsValid() const { return !!mPath; }

  
  
  wr::LayoutRect ClipRect(const gfx::Matrix& aTransform) const;

  
  
  wr::WrClipId DefineClip(wr::DisplayListBuilder& aBuilder,
                          wr::FillRule aFillRule,
                          const gfx::Matrix& aTransform = gfx::Matrix()) const;

 private:
  friend class WrPathRecorder;

  
  
  
  CachedWrPath(wr::WrPath* aPath, const wr::LayoutRect& aClipRect,
               const gfx::Matrix& aTransform)
      : mPath(aPath), mClipRect(aClipRect), mTransform(aTransform) {}
  ~CachedWrPath();

  
  wr::LayoutVector2D TranslationTo(const gfx::Matrix& aTransform) const;

  wr::WrPath* mPath;
  wr::LayoutRect mClipRect;
  gfx::Matrix mTransform;
};

}  

#endif  
