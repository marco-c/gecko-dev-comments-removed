#include "google/protobuf/type_id.h"

#include "absl/strings/string_view.h"
#include "google/protobuf/class_data.h"

namespace google {
namespace protobuf {

absl::string_view TypeId::name() const {
  if (!data_->is_lite) {
    
    return data_->descriptor_methods()->get_type_name(data_);
  }

  
  return data_->type_name();
}

}  
}  
