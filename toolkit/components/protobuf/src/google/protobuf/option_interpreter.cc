






#include "google/protobuf/option_interpreter.h"

#include <fcntl.h>
#include <limits.h>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <limits>
#include <memory>
#include <new>  
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "absl/container/flat_hash_map.h"
#include "absl/container/flat_hash_set.h"
#include "absl/functional/function_ref.h"
#include "absl/log/absl_check.h"
#include "absl/log/absl_log.h"
#include "absl/status/statusor.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/str_format.h"
#include "absl/strings/string_view.h"
#include "absl/types/span.h"
#include "google/protobuf/any.h"
#include "google/protobuf/cpp_features.pb.h"
#include "google/protobuf/descriptor.h"
#include "google/protobuf/descriptor.pb.h"
#include "google/protobuf/descriptor_builder.h"
#include "google/protobuf/descriptor_lite.h"
#include "google/protobuf/dynamic_message.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/tokenizer.h"
#include "google/protobuf/json_enumvalue_options.pb.h"
#include "google/protobuf/message.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/parse_context.h"
#include "google/protobuf/repeated_ptr_field.h"
#include "google/protobuf/symbol.h"
#include "google/protobuf/symbol_checker.h"
#include "google/protobuf/text_format.h"
#include "google/protobuf/unknown_field_set.h"



#include "google/protobuf/port_def.inc"

namespace google {
namespace protobuf {
namespace internal {

OptionInterpreter::OptionInterpreter(DescriptorBuilder* builder,
                                     bool update_source_code_info)
    : builder_(builder), update_source_code_info_(update_source_code_info) {
  ABSL_CHECK(builder_);
}

OptionInterpreter::~OptionInterpreter() = default;

bool OptionInterpreter::InterpretOptionExtensions(
    OptionsToInterpret* options_to_interpret) {
  return InterpretOptionsImpl(options_to_interpret, false);
}
bool OptionInterpreter::InterpretNonExtensionOptions(
    OptionsToInterpret* options_to_interpret) {
  return InterpretOptionsImpl(options_to_interpret, true);
}
bool OptionInterpreter::InterpretOptionsImpl(
    OptionsToInterpret* options_to_interpret, bool skip_extensions) {
  
  
  Message* options = options_to_interpret->options;
  const Message* original_options = options_to_interpret->original_options;

  bool failed = false;
  options_to_interpret_ = options_to_interpret;

  
  
  const FieldDescriptor* uninterpreted_options_field =
      options->GetDescriptor()->FindFieldByName("uninterpreted_option");
  ABSL_CHECK(uninterpreted_options_field != nullptr)
      << "No field named \"uninterpreted_option\" in the Options proto.";
  options->GetReflection()->ClearField(options, uninterpreted_options_field);

  SourceCodePath src_path;
  if (update_source_code_info_) {
    src_path = options_to_interpret->element_path;
    src_path.push_back(uninterpreted_options_field->number());
  }

  
  const FieldDescriptor* original_uninterpreted_options_field =
      original_options->GetDescriptor()->FindFieldByName(
          "uninterpreted_option");
  ABSL_CHECK(original_uninterpreted_options_field != nullptr)
      << "No field named \"uninterpreted_option\" in the Options proto.";

  const int num_uninterpreted_options =
      original_options->GetReflection()->FieldSize(
          *original_options, original_uninterpreted_options_field);
  for (int i = 0; i < num_uninterpreted_options; ++i) {
    if (update_source_code_info_) {
      src_path.push_back(i);
    }
    uninterpreted_option_ = DownCastMessage<UninterpretedOption>(
        &original_options->GetReflection()->GetRepeatedMessage(
            *original_options, original_uninterpreted_options_field, i));
    if (!InterpretSingleOption(options, src_path,
                               options_to_interpret->element_path,
                               skip_extensions)) {
      
      failed = true;
      break;
    }
    if (update_source_code_info_) {
      src_path.pop_back();
    }
  }
  
  uninterpreted_option_ = nullptr;
  options_to_interpret_ = nullptr;

  if (failed) {
    return false;
  }

  
  
  
  
  
  
  
  

  
  std::unique_ptr<Message> unparsed_options(options->New());
  options->GetReflection()->Swap(unparsed_options.get(), options);

  std::string buf;
  if (!unparsed_options->AppendToString(&buf) ||
      !options->ParseFromString(buf)) {
    builder_->AddError(
        options_to_interpret->element_name, *original_options,
        DescriptorPool::ErrorCollector::OTHER, [&] {
          return absl::StrCat(
              "Some options could not be correctly parsed using the proto "
              "descriptors compiled into this binary.\n"
              "Unparsed options: ",
              unparsed_options->ShortDebugString(),
              "\n"
              "Parsing attempt:  ",
              options->ShortDebugString());
        });
    
    options->GetReflection()->Swap(unparsed_options.get(), options);
  }

  return true;
}

bool OptionInterpreter::InterpretSingleOption(
    Message* options, const SourceCodePath& src_path,
    const SourceCodePath& options_path, bool skip_extensions) {
  
  if (uninterpreted_option_->name_size() == 0) {
    
    
    if (skip_extensions) {
      
      return true;
    }
    return AddNameError(
        []() -> std::string { return "Option must have a name."; });
  }
  if (uninterpreted_option_->name(0).name_part() == "uninterpreted_option") {
    if (skip_extensions) {
      
      return true;
    }
    return AddNameError([]() -> std::string {
      return "Option must not use reserved name \"uninterpreted_option\".";
    });
  }

  if (skip_extensions == uninterpreted_option_->name(0).is_extension()) {
    
    
    
    
    return true;
  }

  const Descriptor* options_descriptor = nullptr;
  
  
  
  

  
  
  
  
  
  Symbol symbol = builder_->FindSymbolNotEnforcingDeps(
      options->GetDescriptor()->full_name());
  options_descriptor = symbol.descriptor();
  if (options_descriptor == nullptr) {
    
    
    
    options_descriptor = options->GetDescriptor();
  }
  ABSL_CHECK(options_descriptor);

  
  
  
  
  
  
  const Descriptor* descriptor = options_descriptor;
  const FieldDescriptor* field = nullptr;
  std::vector<const FieldDescriptor*> intermediate_fields;
  std::string debug_msg_name = "";

  SourceCodePath dest_path;
  if (update_source_code_info_) {
    dest_path = options_path;
  }

  for (int i = 0; i < uninterpreted_option_->name_size(); ++i) {
    builder_->undefine_resolved_name_.clear();
    const std::string& name_part = uninterpreted_option_->name(i).name_part();
    if (!debug_msg_name.empty()) {
      absl::StrAppend(&debug_msg_name, ".");
    }
    if (uninterpreted_option_->name(i).is_extension()) {
      absl::StrAppend(&debug_msg_name, "(", name_part, ")");
      
      
      
      
      
      symbol =
          builder_->LookupSymbol(name_part, options_to_interpret_->name_scope);
      field = symbol.field_descriptor();
      
      
      
      
    } else {
      absl::StrAppend(&debug_msg_name, name_part);
      
      field = descriptor->FindFieldByName(name_part);
    }

    if (field == nullptr) {
      if (DescriptorBuilder::get_allow_unknown(builder_->pool_)) {
        
        
        AddWithoutInterpreting(*uninterpreted_option_, options);
        return true;
      }
      if (!(builder_->undefine_resolved_name_).empty()) {
        
        return AddNameError([&] {
          return absl::StrCat(
              "Option \"", debug_msg_name, "\" is resolved to \"(",
              builder_->undefine_resolved_name_,
              ")\", which is not defined. The innermost scope is searched "
              "first "
              "in name resolution. Consider using a leading '.'(i.e., \"(.",
              debug_msg_name.substr(1),
              "\") to start from the outermost scope.");
        });
      }
      return AddNameError([&] {
        return absl::StrCat("Option \"", debug_msg_name,
                            "\" unknown. Ensure that your proto",
                            " definition file imports the proto which "
                            "defines the option (i.e. via import option "
                            "after edition 2024).");
      });
    }

    if (field->containing_type() != descriptor) {
      if (DescriptorBuilder::get_is_placeholder(field->containing_type())) {
        
        
        
        
        
        AddWithoutInterpreting(*uninterpreted_option_, options);
        return true;
      }
      
      
      
      return AddNameError([&] {
        return absl::StrCat("Option field \"", debug_msg_name,
                            "\" is not a field or extension of message \"",
                            descriptor->name(), "\".");
      });
    }

    if (update_source_code_info_) {
      
      dest_path.push_back(field->number());
    }

    
    
    
    if (field->file() == builder_->file_ &&
        uninterpreted_option_->name(0).name_part() == "features" &&
        !uninterpreted_option_->name(0).is_extension()) {
      return AddNameError([&] {
        return absl::StrCat(
            "Feature \"", debug_msg_name,
            "\" can't be used in the same file it's defined in.");
      });
    }

    if (i < uninterpreted_option_->name_size() - 1) {
      if (field->cpp_type() != FieldDescriptor::CPPTYPE_MESSAGE) {
        return AddNameError([&] {
          return absl::StrCat("Option \"", debug_msg_name,
                              "\" is an atomic type, not a message.");
        });
      }
      if (field->is_repeated()) {
        return AddNameError([&] {
          return absl::StrCat("Option field \"", debug_msg_name,
                              "\" is a repeated message. Repeated message "
                              "options must be initialized using an "
                              "aggregate value.");
        });
      }
      
      intermediate_fields.push_back(field);
      descriptor = field->message_type();
    }
  }

  
  
  
  
  
  

  
  if (!field->is_repeated() &&
      !ExamineIfOptionIsSet(
          intermediate_fields.begin(), intermediate_fields.end(), field,
          debug_msg_name,
          options->GetReflection()->GetUnknownFields(*options))) {
    return false;  
  }

  if (update_source_code_info_ && field->is_repeated()) {
    
    int index = repeated_option_counts_[dest_path]++;
    dest_path.push_back(index);
  }

  
  
  std::unique_ptr<UnknownFieldSet> unknown_fields =
      std::make_unique<UnknownFieldSet>();
  if (!SetOptionValue(field, unknown_fields.get(), options, src_path,
                      dest_path)) {
    return false;  
  }

  
  
  for (std::vector<const FieldDescriptor*>::reverse_iterator iter =
           intermediate_fields.rbegin();
       iter != intermediate_fields.rend(); ++iter) {
    std::unique_ptr<UnknownFieldSet> parent_unknown_fields =
        std::make_unique<UnknownFieldSet>();
    switch ((*iter)->type()) {
      case FieldDescriptor::TYPE_MESSAGE: {
        std::string outstr;
        ABSL_CHECK(unknown_fields->SerializeToString(&outstr))
            << "Unexpected failure while serializing option submessage "
            << debug_msg_name << "\".";
        parent_unknown_fields->AddLengthDelimited((*iter)->number(),
                                                  std::move(outstr));
        break;
      }

      case FieldDescriptor::TYPE_GROUP: {
        parent_unknown_fields->AddGroup((*iter)->number())
            ->MergeFrom(*unknown_fields);
        break;
      }

      default:
        ABSL_LOG(FATAL) << "Invalid wire type for CPPTYPE_MESSAGE: "
                        << (*iter)->type();
        return false;
    }
    unknown_fields = std::move(parent_unknown_fields);
  }

  
  
  options->GetReflection()->MutableUnknownFields(options)->MergeFrom(
      *unknown_fields);

  if (update_source_code_info_) {
    interpreted_paths_[src_path] = dest_path;
  }

  return true;
}

void OptionInterpreter::UpdateSourceCodeInfo(SourceCodeInfo* info) {
  if (!update_source_code_info_ || info == nullptr ||
      interpreted_paths_.empty()) {
    
    return;
  }

  
  
  
  absl::flat_hash_map<absl::Span<const int>,
                      std::vector<const AggregateFieldLocation*>>
      agg_loc_map;
  for (const AggregateFieldLocation& afl : aggregate_field_locations_) {
    agg_loc_map[afl.uninterpreted_path].push_back(&afl);
  }

  
  
  
  
  
  
  
  
  
  

  
  RepeatedPtrField<SourceCodeInfo_Location>* locs = info->mutable_location();

  
  
  RepeatedPtrField<SourceCodeInfo_Location> new_locs;

  
  
  
  
  bool copying = false;

  
  
  SourceCodePath match_src;

  
  
  SourceCodePath match_dest;

  
  
  
  bool matched = false;

  for (RepeatedPtrField<SourceCodeInfo_Location>::iterator loc = locs->begin();
       loc != locs->end(); loc++) {
    if (matched) {
      
      bool loc_matches = true;
      if (loc->path_size() < static_cast<int64_t>(match_src.size())) {
        loc_matches = false;
      } else {
        for (size_t j = 0; j < match_src.size(); j++) {
          if (loc->path(j) != match_src[j]) {
            loc_matches = false;
            break;
          }
        }
      }

      if (loc_matches) {
        
        
        
        continue;
      }

      matched = false;
    }

    SourceCodePath curr_path(loc->path().begin(), loc->path().end());
    auto entry = interpreted_paths_.find(curr_path);

    if (entry == interpreted_paths_.end()) {
      
      if (copying) {
        *new_locs.Add() = *loc;
      }
      continue;
    }

    matched = true;
    match_src = std::move(curr_path);
    match_dest = entry->second;

    if (!copying) {
      
      copying = true;
      new_locs.Reserve(locs->size());
      
      new_locs.Add(locs->begin(), loc);
    }

    
    SourceCodeInfo_Location* replacement = new_locs.Add();
    *replacement = *loc;
    replacement->mutable_path()->Assign(entry->second.begin(),
                                        entry->second.end());
  }

  
  if (copying) {
    *locs = std::move(new_locs);
  }
}

void OptionInterpreter::AddWithoutInterpreting(
    const UninterpretedOption& uninterpreted_option, Message* options) {
  const FieldDescriptor* field =
      options->GetDescriptor()->FindFieldByName("uninterpreted_option");
  ABSL_CHECK(field != nullptr);

  options->GetReflection()
      ->AddMessage(options, field)
      ->CopyFrom(uninterpreted_option);
}

bool OptionInterpreter::ExamineIfOptionIsSet(
    std::vector<const FieldDescriptor*>::const_iterator
        intermediate_fields_iter,
    std::vector<const FieldDescriptor*>::const_iterator intermediate_fields_end,
    const FieldDescriptor* innermost_field, const std::string& debug_msg_name,
    const UnknownFieldSet& unknown_fields) {
  
  
  

  if (intermediate_fields_iter == intermediate_fields_end) {
    
    for (int i = 0; i < unknown_fields.field_count(); i++) {
      if (unknown_fields.field(i).number() == innermost_field->number()) {
        return AddNameError([&] {
          return absl::StrCat("Option \"", debug_msg_name,
                              "\" was already set.");
        });
      }
    }
    return true;
  }

  for (int i = 0; i < unknown_fields.field_count(); i++) {
    if (unknown_fields.field(i).number() !=
        (*intermediate_fields_iter)->number()) {
      continue;
    }
    const UnknownField* unknown_field = &unknown_fields.field(i);
    FieldDescriptor::Type type = (*intermediate_fields_iter)->type();
    
    switch (type) {
      case FieldDescriptor::TYPE_MESSAGE:
        if (unknown_field->type() == UnknownField::TYPE_LENGTH_DELIMITED) {
          UnknownFieldSet intermediate_unknown_fields;
          if (intermediate_unknown_fields.ParseFromString(
                  unknown_field->length_delimited()) &&
              !ExamineIfOptionIsSet(intermediate_fields_iter + 1,
                                    intermediate_fields_end, innermost_field,
                                    debug_msg_name,
                                    intermediate_unknown_fields)) {
            return false;  
          }
        }
        break;

      case FieldDescriptor::TYPE_GROUP:
        if (unknown_field->type() == UnknownField::TYPE_GROUP &&
            !ExamineIfOptionIsSet(intermediate_fields_iter + 1,
                                  intermediate_fields_end, innermost_field,
                                  debug_msg_name, unknown_field->group())) {
          return false;  
        }
        break;

      default:
        ABSL_LOG(FATAL) << "Invalid wire type for CPPTYPE_MESSAGE: " << type;
        return false;
    }
  }
  return true;
}

namespace {


template <typename T>
std::string ValueOutOfRange(absl::string_view type_name,
                            absl::string_view option_name) {
  return absl::StrFormat("Value out of range, %d to %d, for %s option \"%s\".",
                         std::numeric_limits<T>::min(),
                         std::numeric_limits<T>::max(), type_name, option_name);
}

template <typename T>
std::string ValueMustBeInt(absl::string_view type_name,
                           absl::string_view option_name) {
  return absl::StrFormat(
      "Value must be integer, from %d to %d, for %s option \"%s\".",
      std::numeric_limits<T>::min(), std::numeric_limits<T>::max(), type_name,
      option_name);
}

}  

bool OptionInterpreter::SetOptionValue(const FieldDescriptor* option_field,
                                       UnknownFieldSet* unknown_fields,
                                       Message* options,
                                       const SourceCodePath& src_path,
                                       const SourceCodePath& dest_path) {
  
  switch (option_field->cpp_type()) {
    case FieldDescriptor::CPPTYPE_INT32:
      if (uninterpreted_option_->has_positive_int_value()) {
        if (uninterpreted_option_->positive_int_value() >
            static_cast<uint64_t>(std::numeric_limits<int32_t>::max())) {
          return AddValueError([&] {
            return ValueOutOfRange<int32_t>("int32", option_field->full_name());
          });
        }
        SetInt32(option_field->number(),
                 uninterpreted_option_->positive_int_value(),
                 option_field->type(), unknown_fields);
      } else if (uninterpreted_option_->has_negative_int_value()) {
        if (uninterpreted_option_->negative_int_value() <
            static_cast<int64_t>(std::numeric_limits<int32_t>::min())) {
          return AddValueError([&] {
            return ValueOutOfRange<int32_t>("int32", option_field->full_name());
          });
        }
        SetInt32(option_field->number(),
                 uninterpreted_option_->negative_int_value(),
                 option_field->type(), unknown_fields);
      } else {
        return AddValueError([&] {
          return ValueMustBeInt<int32_t>("int32", option_field->full_name());
        });
      }
      break;

    case FieldDescriptor::CPPTYPE_INT64:
      if (uninterpreted_option_->has_positive_int_value()) {
        if (uninterpreted_option_->positive_int_value() >
            static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
          return AddValueError([&] {
            return ValueOutOfRange<int64_t>("int64", option_field->full_name());
          });
        }
        SetInt64(option_field->number(),
                 uninterpreted_option_->positive_int_value(),
                 option_field->type(), unknown_fields);
      } else if (uninterpreted_option_->has_negative_int_value()) {
        SetInt64(option_field->number(),
                 uninterpreted_option_->negative_int_value(),
                 option_field->type(), unknown_fields);
      } else {
        return AddValueError([&] {
          return ValueMustBeInt<int64_t>("int64", option_field->full_name());
        });
      }
      break;

    case FieldDescriptor::CPPTYPE_UINT32:
      if (!uninterpreted_option_->has_positive_int_value()) {
        return AddValueError([&] {
          return ValueMustBeInt<uint32_t>("uint32", option_field->full_name());
        });
      }
      if (uninterpreted_option_->positive_int_value() >
          std::numeric_limits<uint32_t>::max()) {
        return AddValueError([&] {
          return ValueOutOfRange<uint32_t>("uint32", option_field->full_name());
        });
      }
      SetUInt32(option_field->number(),
                uninterpreted_option_->positive_int_value(),
                option_field->type(), unknown_fields);
      break;

    case FieldDescriptor::CPPTYPE_UINT64:
      if (!uninterpreted_option_->has_positive_int_value()) {
        return AddValueError([&] {
          return ValueMustBeInt<uint64_t>("uint64", option_field->full_name());
        });
      }
      SetUInt64(option_field->number(),
                uninterpreted_option_->positive_int_value(),
                option_field->type(), unknown_fields);
      break;

    case FieldDescriptor::CPPTYPE_FLOAT: {
      float value;
      if (uninterpreted_option_->has_double_value()) {
        value = uninterpreted_option_->double_value();
      } else if (uninterpreted_option_->has_positive_int_value()) {
        value = uninterpreted_option_->positive_int_value();
      } else if (uninterpreted_option_->has_negative_int_value()) {
        value = uninterpreted_option_->negative_int_value();
      } else if (uninterpreted_option_->identifier_value() == "inf") {
        value = std::numeric_limits<float>::infinity();
      } else if (uninterpreted_option_->identifier_value() == "nan") {
        value = std::numeric_limits<float>::quiet_NaN();
      } else {
        return AddValueError([&] {
          return absl::StrCat("Value must be number for float option \"",
                              option_field->full_name(), "\".");
        });
      }
      unknown_fields->AddFixed32(option_field->number(),
                                 internal::WireFormatLite::EncodeFloat(value));
      break;
    }

    case FieldDescriptor::CPPTYPE_DOUBLE: {
      double value;
      if (uninterpreted_option_->has_double_value()) {
        value = uninterpreted_option_->double_value();
      } else if (uninterpreted_option_->has_positive_int_value()) {
        value = uninterpreted_option_->positive_int_value();
      } else if (uninterpreted_option_->has_negative_int_value()) {
        value = uninterpreted_option_->negative_int_value();
      } else if (uninterpreted_option_->identifier_value() == "inf") {
        value = std::numeric_limits<double>::infinity();
      } else if (uninterpreted_option_->identifier_value() == "nan") {
        value = std::numeric_limits<double>::quiet_NaN();
      } else {
        return AddValueError([&] {
          return absl::StrCat("Value must be number for double option \"",
                              option_field->full_name(), "\".");
        });
      }
      unknown_fields->AddFixed64(option_field->number(),
                                 internal::WireFormatLite::EncodeDouble(value));
      break;
    }

    case FieldDescriptor::CPPTYPE_BOOL:
      uint64_t value;
      if (!uninterpreted_option_->has_identifier_value()) {
        return AddValueError([&] {
          return absl::StrCat("Value must be identifier for boolean option \"",
                              option_field->full_name(), "\".");
        });
      }
      if (uninterpreted_option_->identifier_value() == "true") {
        value = 1;
      } else if (uninterpreted_option_->identifier_value() == "false") {
        value = 0;
      } else {
        return AddValueError([&] {
          return absl::StrCat(
              "Value must be \"true\" or \"false\" for boolean option \"",
              option_field->full_name(), "\".");
        });
      }
      unknown_fields->AddVarint(option_field->number(), value);
      break;

    case FieldDescriptor::CPPTYPE_ENUM: {
      if (!uninterpreted_option_->has_identifier_value()) {
        return AddValueError([&] {
          return absl::StrCat(
              "Value must be identifier for enum-valued option \"",
              option_field->full_name(), "\".");
        });
      }
      const EnumDescriptor* enum_type = option_field->enum_type();
      const std::string& value_name = uninterpreted_option_->identifier_value();
      const EnumValueDescriptor* enum_value = nullptr;

      if (enum_type->file()->pool() != DescriptorPool::generated_pool()) {
        
        
        std::string fully_qualified_name = std::string(enum_type->full_name());
        fully_qualified_name.resize(fully_qualified_name.size() -
                                    enum_type->name().size());
        fully_qualified_name += value_name;

        
        
        
        
        
        Symbol symbol =
            builder_->FindSymbolNotEnforcingDeps(fully_qualified_name);
        if (auto* candidate_descriptor = symbol.enum_value_descriptor()) {
          if (candidate_descriptor->type() != enum_type) {
            return AddValueError([&] {
              return absl::StrCat(
                  "Enum type \"", enum_type->full_name(),
                  "\" has no value named \"", value_name, "\" for option \"",
                  option_field->full_name(),
                  "\". This appears to be a value from a sibling type.");
            });
          }
          enum_value = candidate_descriptor;
        }
      } else {
        
        
        enum_value = enum_type->FindValueByName(value_name);
      }

      if (enum_value == nullptr) {
        return AddValueError([&] {
          return absl::StrCat(
              "Enum type \"", option_field->enum_type()->full_name(),
              "\" has no value named \"", value_name, "\" for option \"",
              option_field->full_name(), "\".");
        });
      }
      
      
      unknown_fields->AddVarint(
          option_field->number(),
          static_cast<uint64_t>(static_cast<int64_t>(enum_value->number())));
      break;
    }

    case FieldDescriptor::CPPTYPE_STRING:
      if (!uninterpreted_option_->has_string_value()) {
        return AddValueError([&] {
          return absl::StrCat(
              "Value must be quoted string for string option \"",
              option_field->full_name(), "\".");
        });
      }
      
      unknown_fields->AddLengthDelimited(option_field->number(),
                                         uninterpreted_option_->string_value());
      break;
    case FieldDescriptor::CPPTYPE_MESSAGE:
      return SetAggregateOption(option_field, unknown_fields, options, src_path,
                                dest_path);
  }

  return true;
}

class AggregateOptionFinder : public TextFormat::Finder {
 public:
  DescriptorBuilder* builder_;

  const Descriptor* FindAnyType(const Message& ,
                                const std::string& prefix,
                                const std::string& name) const override {
    if (prefix != internal::kTypeGoogleApisComPrefix &&
        prefix != internal::kTypeGoogleProdComPrefix) {
      return nullptr;
    }
    DescriptorBuilder::assert_mutex_held(builder_->pool_);
    return builder_->FindSymbol(name).descriptor();
  }

  const FieldDescriptor* FindExtension(Message* message,
                                       const std::string& name) const override {
    DescriptorBuilder::assert_mutex_held(builder_->pool_);
    const Descriptor* descriptor = message->GetDescriptor();
    Symbol result =
        builder_->LookupSymbolNoPlaceholder(name, descriptor->full_name());
    if (auto* field = result.field_descriptor()) {
      return field;
    }
    if (result.type() != Symbol::MESSAGE ||
        !descriptor->options().message_set_wire_format()) {
      return nullptr;
    }
    const Descriptor* foreign_type = result.descriptor();
    
    
    
    
    
    for (int i = 0; i < foreign_type->extension_count(); i++) {
      const FieldDescriptor* extension = foreign_type->extension(i);
      if (extension->containing_type() == descriptor &&
          extension->type() == FieldDescriptor::TYPE_MESSAGE &&
          extension->label_ == FieldDescriptor::LABEL_OPTIONAL &&
          extension->message_type() == foreign_type) {
        
        return extension;
      }
    }
    return nullptr;
  }
};


namespace {
class AggregateErrorCollector : public io::ErrorCollector {
 public:
  std::string error_;

  void RecordError(int , int ,
                   const absl::string_view message) override {
    if (!error_.empty()) {
      absl::StrAppend(&error_, "; ");
    }
    absl::StrAppend(&error_, message);
  }

  void RecordWarning(int , int ,
                     const absl::string_view ) override {
    
  }
};
}  




bool OptionInterpreter::SetAggregateOption(const FieldDescriptor* option_field,
                                           UnknownFieldSet* unknown_fields,
                                           Message* options,
                                           const SourceCodePath& src_path,
                                           const SourceCodePath& dest_path) {
  if (!uninterpreted_option_->has_aggregate_value()) {
    return AddValueError([&] {
      return absl::StrCat("Option \"", option_field->full_name(),
                          "\" is a message. "
                          "To set the entire message, use syntax like \"",
                          option_field->name(),
                          " = { <proto text format> }\". "
                          "To set fields within it, use syntax like \"",
                          option_field->name(), ".foo = value\".");
    });
  }

  const Descriptor* type = option_field->message_type();
  std::unique_ptr<Message> dynamic(dynamic_factory_.GetPrototype(type)->New());
  ABSL_CHECK(dynamic.get() != nullptr)
      << "Could not create an instance of " << option_field->DebugString();

  AggregateErrorCollector collector;
  AggregateOptionFinder finder;
  finder.builder_ = builder_;
  TextFormat::Parser parser;
  parser.RecordErrorsTo(&collector);
  parser.SetFinder(&finder);
  TextFormat::ParseInfoTree info_tree;
  if (update_source_code_info_) {
    parser.WriteLocationsTo(&info_tree);
  }
  if (!parser.ParseFromString(uninterpreted_option_->aggregate_value(),
                              dynamic.get())) {
    if (DescriptorBuilder::get_allow_unknown(builder_->pool_)) {
      
      
      AddWithoutInterpreting(*uninterpreted_option_, options);
      return true;
    }
    return AddValueError([&] {
      return absl::StrCat("Error while parsing option value for \"",
                          option_field->name(), "\": ", collector.error_);
    });
  }

  if (update_source_code_info_) {
    SourceCodePath mutable_src_path = src_path;
    mutable_src_path.push_back(UninterpretedOption::kAggregateValueFieldNumber);
    SourceCodePath mutable_dest_path = dest_path;
    mutable_dest_path.push_back(
        -UninterpretedOption::kAggregateValueFieldNumber);
    CollectAggregateFieldLocations(*dynamic, info_tree, mutable_src_path,
                                   mutable_dest_path);
  }

  std::string serial;
  ABSL_CHECK(dynamic->SerializeToString(&serial));  
  if (option_field->type() == FieldDescriptor::TYPE_MESSAGE) {
    unknown_fields->AddLengthDelimited(option_field->number(), serial);
  } else {
    ABSL_CHECK_EQ(option_field->type(), FieldDescriptor::TYPE_GROUP);
    UnknownFieldSet* group = unknown_fields->AddGroup(option_field->number());
    
    (void)group->ParseFromString(serial);
  }
  return true;
}

void OptionInterpreter::CollectAggregateFieldLocations(
    const Message& message, const TextFormat::ParseInfoTree& tree,
    const SourceCodePath& uninterpreted_path, SourceCodePath& dest_path) {
  const Reflection* reflection = message.GetReflection();
  if (MaybeCollectAnyFieldInAggregateOption(message, tree, uninterpreted_path,
                                            dest_path)) {
    
    
    return;
  }

  std::vector<const FieldDescriptor*> fields;
  reflection->ListFields(message, &fields);

  for (const FieldDescriptor* field : fields) {
    auto record_field_location = [&](const TextFormat::FieldLocation& loc,
                                     size_t v_idx, int curr_idx) {
      int val_marker_idx = field->is_repeated() ? curr_idx : -1;
      dest_path.push_back(field->number());
      if (field->is_repeated()) {
        dest_path.push_back(curr_idx);
      }

      AggregateFieldLocation afl;
      afl.uninterpreted_path = uninterpreted_path;
      afl.field_dest_path = dest_path;
      afl.value_marker = GetValueMarker(field, message, val_marker_idx);
      afl.name_range = loc.name;
      afl.val_range = loc.values[v_idx];
      aggregate_field_locations_.push_back(std::move(afl));

      if (field->cpp_type() == FieldDescriptor::CPPTYPE_MESSAGE) {
        const Message& sub_message =
            field->is_repeated()
                ? reflection->GetRepeatedMessage(message, field, curr_idx)
                : reflection->GetMessage(message, field);
        const TextFormat::ParseInfoTree* sub_tree =
            tree.GetTreeForNested(field, val_marker_idx);
        if (sub_tree != nullptr) {
          dest_path.push_back(-UninterpretedOption::kAggregateValueFieldNumber);
          CollectAggregateFieldLocations(sub_message, *sub_tree,
                                         uninterpreted_path, dest_path);
          dest_path.pop_back();
        }
      }

      if (field->is_repeated()) {
        dest_path.pop_back();
      }
      dest_path.pop_back();
    };

    if (field->is_repeated()) {
      int curr_idx = 0;
      
      
      
      
      
      
      
      
      
      for (size_t field_occurrence = 0;; ++field_occurrence) {
        absl::StatusOr<TextFormat::FieldLocation> location =
            tree.GetFieldLocation(field, field_occurrence);
        if (!location.ok()) break;
        for (size_t v_idx = 0; v_idx < location->values.size(); ++v_idx) {
          record_field_location(*location, v_idx, curr_idx);
          ++curr_idx;
        }
      }
    } else {
      absl::StatusOr<TextFormat::FieldLocation> location =
          tree.GetFieldLocation(field);
      if (location.ok() && !location->values.empty()) {
        record_field_location(*location, 0, -1);
      } else {
        ABSL_LOG(WARNING) << "No location in textformat found for field: "
                          << field->name();
      }
    }
  }
}

bool OptionInterpreter::MaybeCollectAnyFieldInAggregateOption(
    const Message& message, const TextFormat::ParseInfoTree& tree,
    const SourceCodePath& uninterpreted_path, SourceCodePath& dest_path) {
  const Reflection* reflection = message.GetReflection();
  const FieldDescriptor* any_type_url_field = nullptr;
  const FieldDescriptor* any_value_field = nullptr;
  if (!internal::GetAnyFieldDescriptors(message, &any_type_url_field,
                                        &any_value_field) ||
      any_type_url_field == nullptr || any_value_field == nullptr) {
    
    return false;
  }
  std::string type_url = reflection->GetString(message, any_type_url_field);
  if (type_url.empty()) {
    
    
    
    return false;
  }
  std::string url_prefix, full_type_name;
  ABSL_CHECK(internal::ParseAnyTypeUrl(type_url, &url_prefix, &full_type_name))
      << "Invalid Any type_url: " << type_url;

  absl::StatusOr<TextFormat::FieldLocation> location =
      tree.GetFieldLocation(any_type_url_field);
  ABSL_CHECK_OK(location)
      << "Error finding location of Any type_url <" << full_type_name
      << "> in option. This should never happen in practice";

  dest_path.push_back(any_type_url_field->number());
  AggregateFieldLocation afl;
  afl.uninterpreted_path = uninterpreted_path;
  afl.field_dest_path = dest_path;
  afl.value_marker = UninterpretedOption::kStringValueFieldNumber;
  afl.val_range = location->name;
  aggregate_field_locations_.push_back(std::move(afl));
  dest_path.pop_back();

  DescriptorBuilder::assert_mutex_held(builder_->pool_);
  const Descriptor* sub_desc =
      builder_->FindSymbol(full_type_name).descriptor();
  ABSL_CHECK(sub_desc != nullptr)
      << "Unknown message type in Any type_url: " << full_type_name;
  
  
  
  
  std::unique_ptr<Message> sub_message(
      dynamic_factory_.GetPrototype(sub_desc)->New());
  ABSL_CHECK(sub_message != nullptr)
      << "Failed to create prototype for Any message type: " << full_type_name;
  ABSL_CHECK(sub_message->ParseFromString(
      reflection->GetString(message, any_value_field)))
      << "Failed to parse Any value for message type: " << full_type_name;
  dest_path.push_back(any_value_field->number());
  dest_path.push_back(-UninterpretedOption::kAggregateValueFieldNumber);
  CollectAggregateFieldLocations(*sub_message, tree, uninterpreted_path,
                                 dest_path);
  dest_path.pop_back();
  dest_path.pop_back();
  return true;
}

int OptionInterpreter::GetValueMarker(const FieldDescriptor* field,
                                      const Message& message, int index) {
  const Reflection* reflection = message.GetReflection();
  switch (field->cpp_type()) {
    case FieldDescriptor::CPPTYPE_INT32: {
      int32_t val = field->is_repeated()
                        ? reflection->GetRepeatedInt32(message, field, index)
                        : reflection->GetInt32(message, field);
      return val >= 0 ? UninterpretedOption::kPositiveIntValueFieldNumber
                      : UninterpretedOption::kNegativeIntValueFieldNumber;
    }
    case FieldDescriptor::CPPTYPE_INT64: {
      int64_t val = field->is_repeated()
                        ? reflection->GetRepeatedInt64(message, field, index)
                        : reflection->GetInt64(message, field);
      return val >= 0 ? UninterpretedOption::kPositiveIntValueFieldNumber
                      : UninterpretedOption::kNegativeIntValueFieldNumber;
    }
    case FieldDescriptor::CPPTYPE_UINT32:
    case FieldDescriptor::CPPTYPE_UINT64:
      return UninterpretedOption::kPositiveIntValueFieldNumber;
    case FieldDescriptor::CPPTYPE_BOOL:
    case FieldDescriptor::CPPTYPE_ENUM:
      return UninterpretedOption::kIdentifierValueFieldNumber;
    case FieldDescriptor::CPPTYPE_FLOAT:
    case FieldDescriptor::CPPTYPE_DOUBLE:
      return UninterpretedOption::kDoubleValueFieldNumber;
    case FieldDescriptor::CPPTYPE_STRING:
      return UninterpretedOption::kStringValueFieldNumber;
    case FieldDescriptor::CPPTYPE_MESSAGE:
      return UninterpretedOption::kAggregateValueFieldNumber;
    default:
      return 0;
  }
}

void OptionInterpreter::SetSpan(SourceCodeInfo_Location* loc,
                                const SourceCodeInfo_Location& base_loc,
                                const TextFormat::ParseLocationRange& range) {
  int base_line = base_loc.span(0);
  int base_col = base_loc.span(1);
  int start_line = base_line + range.start.line;
  int start_col = (range.start.line == 0) ? (base_col + 1 + range.start.column)
                                          : range.start.column;
  int end_line = base_line + range.end.line;
  int end_col = (range.end.line == 0) ? (base_col + 1 + range.end.column)
                                      : range.end.column;

  loc->add_span(start_line);
  loc->add_span(start_col);
  loc->add_span(end_line);
  loc->add_span(end_col);
}

void OptionInterpreter::SetInt32(int number, int32_t value,
                                 FieldDescriptor::Type type,
                                 UnknownFieldSet* unknown_fields) {
  switch (type) {
    case FieldDescriptor::TYPE_INT32:
      unknown_fields->AddVarint(
          number, static_cast<uint64_t>(static_cast<int64_t>(value)));
      break;

    case FieldDescriptor::TYPE_SFIXED32:
      unknown_fields->AddFixed32(number, static_cast<uint32_t>(value));
      break;

    case FieldDescriptor::TYPE_SINT32:
      unknown_fields->AddVarint(
          number, internal::WireFormatLite::ZigZagEncode32(value));
      break;

    default:
      ABSL_LOG(FATAL) << "Invalid wire type for CPPTYPE_INT32: " << type;
      break;
  }
}

void OptionInterpreter::SetInt64(int number, int64_t value,
                                 FieldDescriptor::Type type,
                                 UnknownFieldSet* unknown_fields) {
  switch (type) {
    case FieldDescriptor::TYPE_INT64:
      unknown_fields->AddVarint(number, static_cast<uint64_t>(value));
      break;

    case FieldDescriptor::TYPE_SFIXED64:
      unknown_fields->AddFixed64(number, static_cast<uint64_t>(value));
      break;

    case FieldDescriptor::TYPE_SINT64:
      unknown_fields->AddVarint(
          number, internal::WireFormatLite::ZigZagEncode64(value));
      break;

    default:
      ABSL_LOG(FATAL) << "Invalid wire type for CPPTYPE_INT64: " << type;
      break;
  }
}

void OptionInterpreter::SetUInt32(int number, uint32_t value,
                                  FieldDescriptor::Type type,
                                  UnknownFieldSet* unknown_fields) {
  switch (type) {
    case FieldDescriptor::TYPE_UINT32:
      unknown_fields->AddVarint(number, static_cast<uint64_t>(value));
      break;

    case FieldDescriptor::TYPE_FIXED32:
      unknown_fields->AddFixed32(number, static_cast<uint32_t>(value));
      break;

    default:
      ABSL_LOG(FATAL) << "Invalid wire type for CPPTYPE_UINT32: " << type;
      break;
  }
}

void OptionInterpreter::SetUInt64(int number, uint64_t value,
                                  FieldDescriptor::Type type,
                                  UnknownFieldSet* unknown_fields) {
  switch (type) {
    case FieldDescriptor::TYPE_UINT64:
      unknown_fields->AddVarint(number, value);
      break;

    case FieldDescriptor::TYPE_FIXED64:
      unknown_fields->AddFixed64(number, value);
      break;

    default:
      ABSL_LOG(FATAL) << "Invalid wire type for CPPTYPE_UINT64: " << type;
      break;
  }
}

}  
}  
}  

#include "google/protobuf/port_undef.inc"
