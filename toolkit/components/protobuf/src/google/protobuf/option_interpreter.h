






#ifndef GOOGLE_PROTOBUF_OPTION_INTERPRETER_H__
#define GOOGLE_PROTOBUF_OPTION_INTERPRETER_H__

#include <cstdint>
#include <string>
#include <vector>

#include "absl/container/flat_hash_map.h"
#include "absl/functional/function_ref.h"
#include "google/protobuf/descriptor.h"
#include "google/protobuf/descriptor_builder.h"
#include "google/protobuf/dynamic_message.h"
#include "google/protobuf/message.h"
#include "google/protobuf/text_format.h"


#include "google/protobuf/port_def.inc"

namespace google {
namespace protobuf {
namespace internal {































class OptionInterpreter {
 public:
  
  
  
  
  explicit OptionInterpreter(DescriptorBuilder* builder,
                             bool update_source_code_info);
  OptionInterpreter(const OptionInterpreter&) = delete;
  OptionInterpreter& operator=(const OptionInterpreter&) = delete;

  ~OptionInterpreter();

  
  
  
  bool InterpretOptionExtensions(OptionsToInterpret* options_to_interpret);

  
  
  
  bool InterpretNonExtensionOptions(OptionsToInterpret* options_to_interpret);

  
  
  void UpdateSourceCodeInfo(SourceCodeInfo* info);

 private:
  bool InterpretOptionsImpl(OptionsToInterpret* options_to_interpret,
                            bool skip_extensions);

  
  
  
  
  
  
  
  
  bool InterpretSingleOption(Message* options, const SourceCodePath& src_path,
                             const SourceCodePath& options_path,
                             bool skip_extensions);

  
  
  
  void AddWithoutInterpreting(const UninterpretedOption& uninterpreted_option,
                              Message* options);

  
  
  
  bool ExamineIfOptionIsSet(std::vector<const FieldDescriptor*>::const_iterator
                                intermediate_fields_iter,
                            std::vector<const FieldDescriptor*>::const_iterator
                                intermediate_fields_end,
                            const FieldDescriptor* innermost_field,
                            const std::string& debug_msg_name,
                            const UnknownFieldSet& unknown_fields);

  
  
  bool SetOptionValue(const FieldDescriptor* option_field,
                      UnknownFieldSet* unknown_fields, Message* options,
                      const SourceCodePath& src_path,
                      const SourceCodePath& dest_path);

  
  
  bool SetAggregateOption(const FieldDescriptor* option_field,
                          UnknownFieldSet* unknown_fields, Message* options,
                          const SourceCodePath& src_path,
                          const SourceCodePath& dest_path);

  
  
  struct AggregateFieldLocation {
    
    
    
    
    
    SourceCodePath uninterpreted_path;
    
    SourceCodePath field_dest_path;
    
    int value_marker;
    
    
    TextFormat::ParseLocationRange name_range;
    
    
    TextFormat::ParseLocationRange val_range;
  };

  
  
  void CollectAggregateFieldLocations(const Message& message,
                                      const TextFormat::ParseInfoTree& tree,
                                      const SourceCodePath& uninterpreted_path,
                                      SourceCodePath& dest_path);

  
  
  
  
  
  bool MaybeCollectAnyFieldInAggregateOption(
      const Message& message, const TextFormat::ParseInfoTree& tree,
      const SourceCodePath& uninterpreted_path, SourceCodePath& dest_path);

  
  
  int GetValueMarker(const FieldDescriptor* field, const Message& message,
                     int index);

  
  
  
  void SetSpan(SourceCodeInfo_Location* loc,
               const SourceCodeInfo_Location& base_loc,
               const TextFormat::ParseLocationRange& range);

  
  
  void SetInt32(int number, int32_t value, FieldDescriptor::Type type,
                UnknownFieldSet* unknown_fields);
  void SetInt64(int number, int64_t value, FieldDescriptor::Type type,
                UnknownFieldSet* unknown_fields);
  void SetUInt32(int number, uint32_t value, FieldDescriptor::Type type,
                 UnknownFieldSet* unknown_fields);
  void SetUInt64(int number, uint64_t value, FieldDescriptor::Type type,
                 UnknownFieldSet* unknown_fields);

  
  
  bool AddOptionError(DescriptorPool::ErrorCollector::ErrorLocation location,
                      absl::FunctionRef<std::string()> make_error) {
    builder_->AddError(options_to_interpret_->element_name,
                       *uninterpreted_option_, location, make_error);
    return false;
  }

  
  
  bool AddNameError(absl::FunctionRef<std::string()> make_error) {
#ifdef PROTOBUF_INTERNAL_IGNORE_FIELD_NAME_ERRORS_
    return true;
#else   
    return AddOptionError(DescriptorPool::ErrorCollector::OPTION_NAME,
                          make_error);
#endif  
  }

  
  
  bool AddValueError(absl::FunctionRef<std::string()> make_error) {
    return AddOptionError(DescriptorPool::ErrorCollector::OPTION_VALUE,
                          make_error);
  }

  
  
  DescriptorBuilder* builder_;

  
  
  const OptionsToInterpret* options_to_interpret_;

  
  
  
  
  const UninterpretedOption* uninterpreted_option_;

  
  
  
  absl::flat_hash_map<SourceCodePath, SourceCodePath> interpreted_paths_;

  
  
  
  absl::flat_hash_map<SourceCodePath, int> repeated_option_counts_;

  
  
  DynamicMessageFactory dynamic_factory_;

  
  
  std::vector<AggregateFieldLocation> aggregate_field_locations_;

  
  
  
  bool update_source_code_info_;
};

}  
}  
}  

#include "google/protobuf/port_undef.inc"

#endif  
