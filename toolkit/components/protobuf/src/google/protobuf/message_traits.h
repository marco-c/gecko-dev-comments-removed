












#ifndef GOOGLE_PROTOBUF_MESSAGE_TRAITS_H__
#define GOOGLE_PROTOBUF_MESSAGE_TRAITS_H__

#include <type_traits>

namespace google {
namespace protobuf {

class Message;
class MessageLite;

namespace internal {

struct MessageGlobalsBase;
struct ClassData;

template <typename MessageT>
const ClassData* GetClassData(const MessageT& msg);

template <typename T, typename Globals = MessageGlobalsBase>
struct FallbackMessageTraits {
  static const auto* class_data() {
    return Globals::GetClassData(
        Globals::FromDefaultInstance(&T::default_instance()));
  }
  
  
  static constexpr auto StrongPointer() { return &T::default_instance; }
};







struct MessageTraitsImpl {
  template <typename T>
  static FallbackMessageTraits<T> value;
};
template <typename T>
using MessageTraits = decltype(MessageTraitsImpl::value<T>);




template <typename MessageT>
const ClassData* GetClassData(const MessageT& msg) {
  if constexpr (std::is_same_v<MessageT, MessageLite> ||
                std::is_same_v<MessageT, Message>) {
    return msg.GetClassData();
  } else {
    return MessageTraits<MessageT>::class_data();
  }
}

}  
}  
}  

#endif  
