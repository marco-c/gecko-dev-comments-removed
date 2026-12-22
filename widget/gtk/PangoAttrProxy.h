



#ifndef WIDGET_PANGOATTRPROXY_H_
#define WIDGET_PANGOATTRPROXY_H_

#include <pango/pango-attributes.h>

#include <tuple>

#include "js/Value.h"
#include "mozilla/Attributes.h"
#include "mozilla/Maybe.h"
#include "mozilla/UniquePtr.h"

namespace mozilla::widget {

struct PangoAttrIteratorEmulator;

class MOZ_STACK_CLASS PangoAttrIteratorProxy final {
 public:
  PangoAttrIteratorProxy(const PangoAttrIteratorProxy&) = delete;
  PangoAttrIteratorProxy(PangoAttrIteratorProxy&&) = delete;
  PangoAttrIteratorProxy& operator=(const PangoAttrIteratorProxy&) = delete;
  ~PangoAttrIteratorProxy();

  explicit operator bool() const;

  
  bool Next();
  
  std::tuple<int, int> GetRangeStartAndEnd() const;
  
  Maybe<int> GetUnderline() const;
  
  Maybe<PangoColor> GetUnderlineColor() const;
  
  Maybe<PangoColor> GetForegroundColor() const;
  
  Maybe<PangoColor> GetBackgroundColor() const;

 private:
  PangoAttrIteratorProxy() = default;
  explicit PangoAttrIteratorProxy(PangoAttrIterator* aIter);
  explicit PangoAttrIteratorProxy(const PangoAttrIteratorEmulator&);

  PangoAttrIterator* mIter = nullptr;
  UniquePtr<PangoAttrIteratorEmulator> mEmulatorIter;

  friend class PangoAttrListProxy;
};

class MOZ_STACK_CLASS PangoAttrListProxy final {
 public:
  PangoAttrListProxy();
  explicit PangoAttrListProxy(PangoAttrList*& aAttrList);
  PangoAttrListProxy(const PangoAttrListProxy&) = delete;
  PangoAttrListProxy(PangoAttrListProxy&&) = delete;
  PangoAttrListProxy(JSContext* aCx, JS::Handle<JS::Value> aValue);
  ~PangoAttrListProxy();

  explicit operator bool() const { return mAttrList || mEmulatorStartIter; }

  PangoAttrListProxy& operator=(PangoAttrListProxy&&);

  
  PangoAttrIteratorProxy GetIterator() const;

 private:
  PangoAttrList* mAttrList = nullptr;
  UniquePtr<const PangoAttrIteratorEmulator> mEmulatorStartIter;
};

}  

#endif  
