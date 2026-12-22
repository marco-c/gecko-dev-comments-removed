#ifndef GOOGLE_PROTOBUF_REPEATED_FIELD_PROXY_ITERATOR_H__
#define GOOGLE_PROTOBUF_REPEATED_FIELD_PROXY_ITERATOR_H__

#include <cstddef>
#include <iterator>
#include <type_traits>

#include "google/protobuf/repeated_field_proxy_traits.h"

namespace google {
namespace protobuf {

template <typename T>
class RepeatedFieldProxy;

namespace internal {

template <typename ElementType, bool kOrProxy>
class MutableRepeatedFieldProxyImpl;

template <typename ElementType, bool kOrProxy>
class RepeatedFieldProxyInternalPrivateAccessHelper;

template <typename ElementType>
class RepeatedFieldProxyIteratorInternalPrivateAccessHelper;







template <typename ElementType, bool kReverse, bool kOrProxy>
class RepeatedFieldProxyIteratorImpl {
  
  using iterator = RepeatedFieldProxyIteratorImpl;

  using Traits = RepeatedFieldTraits<std::remove_const_t<ElementType>>;
  using InternalForwardIterator =
      std::conditional_t<std::is_const_v<ElementType>,
                         typename Traits::type::const_iterator,
                         typename Traits::type::iterator>;
  using InternalIterator =
      std::conditional_t<kReverse,
                         std::reverse_iterator<InternalForwardIterator>,
                         InternalForwardIterator>;

 public:
  using value_type = std::remove_const_t<ElementType>;
  using difference_type = std::ptrdiff_t;
  using pointer = ElementType*;
  using reference = std::conditional_t<std::is_const_v<ElementType>,
                                       typename Traits::const_reference,
                                       typename Traits::reference>;

 private:
  static constexpr bool kReturnByValue = !std::is_reference_v<reference>;

  struct ArrowProxy {
    value_type view;
    const value_type* operator->() const { return &view; }
  };

 public:
  
  
  
  
  
  using iterator_category =
      std::conditional_t<kReturnByValue, std::input_iterator_tag,
                         std::random_access_iterator_tag>;
  
  
  
  using iterator_concept = std::random_access_iterator_tag;

  explicit RepeatedFieldProxyIteratorImpl(InternalIterator it) : it_(it) {}

  template <typename E = ElementType,
            typename = std::enable_if_t<std::is_const_v<E>>>
  
  RepeatedFieldProxyIteratorImpl(
      const RepeatedFieldProxyIteratorImpl<std::remove_const_t<E>, kReverse,
                                           kOrProxy>& other)
      : it_(other.it_) {}

  
  template <bool R = kReverse, typename = std::enable_if_t<R>>
  explicit RepeatedFieldProxyIteratorImpl(
      RepeatedFieldProxyIteratorImpl<ElementType, !R, kOrProxy> other)
      : it_(std::make_reverse_iterator(other.it_)) {}

  [[nodiscard]] reference operator*() const {
    return static_cast<reference>(*it_);
  }
  [[nodiscard]] auto operator->() const {
    if constexpr (kReturnByValue) {
      
      
      
      return ArrowProxy{static_cast<value_type>(*it_)};
    } else {
      return &(operator*());
    }
  }

  iterator& operator++() {
    ++it_;
    return *this;
  }
  iterator operator++(int) { return iterator(it_++); }
  iterator& operator--() {
    --it_;
    return *this;
  }
  iterator operator--(int) { return iterator(it_--); }

  friend bool operator==(const iterator& x, const iterator& y) {
    return x.it_ == y.it_;
  }
  friend bool operator!=(const iterator& x, const iterator& y) {
    return x.it_ != y.it_;
  }

  friend bool operator<(const iterator& x, const iterator& y) {
    return x.it_ < y.it_;
  }
  friend bool operator<=(const iterator& x, const iterator& y) {
    return x.it_ <= y.it_;
  }
  friend bool operator>(const iterator& x, const iterator& y) {
    return x.it_ > y.it_;
  }
  friend bool operator>=(const iterator& x, const iterator& y) {
    return x.it_ >= y.it_;
  }

  iterator& operator+=(difference_type d) {
    it_ += d;
    return *this;
  }
  friend iterator operator+(iterator it, const difference_type d) {
    it += d;
    return it;
  }
  friend iterator operator+(const difference_type d, iterator it) {
    it += d;
    return it;
  }
  iterator& operator-=(difference_type d) {
    it_ -= d;
    return *this;
  }
  friend iterator operator-(iterator it, difference_type d) {
    it -= d;
    return it;
  }

  [[nodiscard]] reference operator[](difference_type d) const {
    return static_cast<reference>(it_[d]);
  }

  friend difference_type operator-(iterator it1, iterator it2) {
    return it1.it_ - it2.it_;
  }

 private:
  template <typename, bool, bool>
  friend class RepeatedFieldProxyIteratorImpl;
  friend RepeatedFieldProxyIteratorInternalPrivateAccessHelper<ElementType>;
  friend MutableRepeatedFieldProxyImpl<std::remove_const_t<ElementType>,
                                       kOrProxy>;

  
  explicit operator InternalIterator() const { return it_; }

  InternalIterator it_;
};

template <typename ElementType>
class RepeatedFieldProxyIteratorInternalPrivateAccessHelper {
  using Traits = RepeatedFieldTraits<std::remove_const_t<ElementType>>;

 public:
  template <bool kReverse, bool kOrProxy>
  static auto iterator(
      const RepeatedFieldProxyIteratorImpl<ElementType, kReverse, kOrProxy>&
          it) {
    return it.it_;
  }
};

template <typename ElementType, bool kOrProxy>
class RepeatedFieldProxyBackInsertIteratorImpl {
  using Proxy = MutableRepeatedFieldProxyImpl<ElementType, kOrProxy>;

 public:
  using iterator_category = std::output_iterator_tag;
  using value_type = std::remove_const_t<ElementType>;
  using pointer = void;
  using reference = void;
  using difference_type = std::ptrdiff_t;

  explicit RepeatedFieldProxyBackInsertIteratorImpl(Proxy proxy)
      : proxy_(proxy) {}

  RepeatedFieldProxyBackInsertIteratorImpl(
      const RepeatedFieldProxyBackInsertIteratorImpl&) = default;
  RepeatedFieldProxyBackInsertIteratorImpl(
      RepeatedFieldProxyBackInsertIteratorImpl&&) = default;

  
  
  RepeatedFieldProxyBackInsertIteratorImpl& operator=(
      const RepeatedFieldProxyBackInsertIteratorImpl& other) {
    RepeatedFieldProxyInternalPrivateAccessHelper<
        ElementType, kOrProxy>::rebind(proxy_, other.proxy_);
    return *this;
  }
  RepeatedFieldProxyBackInsertIteratorImpl& operator=(
      RepeatedFieldProxyBackInsertIteratorImpl&& other) {
    RepeatedFieldProxyInternalPrivateAccessHelper<
        ElementType, kOrProxy>::rebind(proxy_, other.proxy_);
    return *this;
  }

  template <typename T = ElementType,
            typename = std::enable_if_t<RepeatedElementTypeIsPrimitive<T>>>
  RepeatedFieldProxyBackInsertIteratorImpl& operator=(ElementType value) {
    proxy_.push_back(value);
    return *this;
  }

  template <typename T = ElementType,
            typename = std::enable_if_t<RepeatedElementTypeIsMessage<T>>>
  RepeatedFieldProxyBackInsertIteratorImpl& operator=(
      const ElementType& value) {
    proxy_.push_back(value);
    return *this;
  }
  template <typename T = ElementType,
            typename = std::enable_if_t<RepeatedElementTypeIsMessage<T>>>
  RepeatedFieldProxyBackInsertIteratorImpl& operator=(ElementType&& value) {
    proxy_.push_back(std::move(value));
    return *this;
  }

  template <typename U, typename T = ElementType,
            typename = std::enable_if_t<RepeatedElementTypeIsString<T>>>
  RepeatedFieldProxyBackInsertIteratorImpl& operator=(U&& value) {
    proxy_.push_back(std::forward<U>(value));
    return *this;
  }

  RepeatedFieldProxyBackInsertIteratorImpl& operator*() { return *this; }
  RepeatedFieldProxyBackInsertIteratorImpl& operator++() { return *this; }
  RepeatedFieldProxyBackInsertIteratorImpl& operator++(int) { return *this; }

 private:
  Proxy proxy_;
};

}  


template <int&..., typename T, bool kReverse, bool kOrProxy, typename Compare>
void sort(internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> begin,
          internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> end,
          Compare cmp) {
  auto begin_it =
      internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
          T>::iterator(begin);
  auto end_it = internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
      T>::iterator(end);
  google::protobuf::sort(begin_it, end_it, cmp);
}

template <int&..., typename T, bool kReverse, bool kOrProxy>
void sort(internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> begin,
          internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> end) {
  auto begin_it =
      internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
          T>::iterator(begin);
  auto end_it = internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
      T>::iterator(end);
  google::protobuf::sort(begin_it, end_it);
}

template <int&..., typename T, bool kReverse, bool kOrProxy, typename Compare>
void stable_sort(
    internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> begin,
    internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> end,
    Compare cmp) {
  auto begin_it =
      internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
          T>::iterator(begin);
  auto end_it = internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
      T>::iterator(end);
  google::protobuf::stable_sort(begin_it, end_it, cmp);
}


template <int&..., typename T, bool kReverse, bool kOrProxy>
void stable_sort(
    internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> begin,
    internal::RepeatedFieldProxyIteratorImpl<T, kReverse, kOrProxy> end) {
  auto begin_it =
      internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
          T>::iterator(begin);
  auto end_it = internal::RepeatedFieldProxyIteratorInternalPrivateAccessHelper<
      T>::iterator(end);
  google::protobuf::stable_sort(begin_it, end_it);
}

}  
}  

#endif  
