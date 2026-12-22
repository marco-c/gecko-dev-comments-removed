#ifndef GOOGLE_PROTOBUF_STATIC_MESSAGE_FACTORY_H__
#define GOOGLE_PROTOBUF_STATIC_MESSAGE_FACTORY_H__

#include "absl/log/absl_check.h"
#include "google/protobuf/arena.h"
#include "google/protobuf/class_data.h"
#include "google/protobuf/message_lite.h"


#include "google/protobuf/port_def.inc"

namespace google {
namespace protobuf {

namespace internal {

class ByClassData {
 public:
  explicit ByClassData(const internal::ClassData* class_data)
      : class_data_(class_data) {}

  MessageLite* New(Arena* arena) const { return class_data_->New(arena); }

  const MessageLite& Default() const {
    return *class_data_->default_instance();
  }

 private:
  const internal::ClassData* class_data_;
};

template <typename MessageType>
class ByTemplate {
 public:
  
  
  
  
  explicit ByTemplate() : ByTemplate(nullptr) {}
  explicit ByTemplate(const MessageType* default_instance)
      : default_instance_(default_instance) {}

  MessageLite* New(Arena* arena) const {
    return reinterpret_cast<MessageLite*>(
        Arena::DefaultConstruct<MessageType>(arena));
  }

  const MessageLite& Default() const {
    ABSL_DCHECK(default_instance_ != nullptr);
    return *reinterpret_cast<const MessageLite*>(default_instance_);
  }

 private:
  const MessageType* default_instance_;
};

}  
}  
}  

#include "google/protobuf/port_undef.inc"

#endif  
