





#include "google/protobuf/empty.pb.h"

#include <algorithm>
#include <type_traits>
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/generated_message_tctable_impl.h"
#include "google/protobuf/internal_visibility.h"
#include "google/protobuf/extension_set.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/private_access.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/descriptor.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/wire_format.h"



#include "google/protobuf/port_def.inc"
PROTOBUF_PRAGMA_INIT_SEG
namespace _pb = ::google::protobuf;
namespace _pbi = ::google::protobuf::internal;
namespace _fl = ::google::protobuf::internal::field_layout;
#if defined(PROTOBUF_CUSTOM_VTABLE)
#define PROTOBUF_NO_CUSTOM_VTABLE_INLINE
#else
#define PROTOBUF_NO_CUSTOM_VTABLE_INLINE PROTOBUF_ALWAYS_INLINE
#endif
namespace {
PROTOBUF_CONSTINIT ::google::protobuf::internal::ReflectionData
    file_reflection_data[] = {
        
        {&::_pbi::kDescriptorMethods, &::descriptor_table_google_2fprotobuf_2fempty_2eproto,  nullptr,},
};
}  
namespace google {
namespace protobuf {
class Empty::_Internal {
 public:

  static constexpr Empty::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr Empty::ParseTableT_ Empty::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(Empty,
                            _impl_._cached_size_),  
      0, 
      0, 0,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967295,  
      offsetof(ParseTableT_, field_names),  
      0,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
    }}, {{
      65535, 65535
    }}, 
    {{
    }},
  };
}

template <typename>
constexpr Empty::Empty(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
      ) {
}
inline void* PROTOBUF_NONNULL Empty::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) Empty(arena);
}
constexpr auto Empty::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::ZeroInit(sizeof(Empty), alignof(Empty));
}
constexpr auto Empty::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &Empty::MergeImpl,
      Super_::GetNewImpl<Empty>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &Empty::SharedDtor,
      &Empty::Clear, &Empty::ByteSizeLong, &Empty::_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(Empty, _impl_._cached_size_),
      &file_reflection_data[0],
  };
}
struct EmptyGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr EmptyGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<Empty>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<Empty>(
                GetClassData())) {}
  ~EmptyGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) Empty _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<Empty>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(EmptyGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT PROTOBUF_EXPORT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const EmptyGlobalsTypeInternal Empty_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
}  
}  
static constexpr const ::_pb::EnumDescriptor* PROTOBUF_NONNULL* PROTOBUF_NULLABLE
    file_level_enum_descriptors_google_2fprotobuf_2fempty_2eproto = nullptr;
static constexpr const ::_pb::ServiceDescriptor* PROTOBUF_NONNULL* PROTOBUF_NULLABLE
    file_level_service_descriptors_google_2fprotobuf_2fempty_2eproto = nullptr;
const ::uint32_t
    TableStruct_google_2fprotobuf_2fempty_2eproto::offsets[] ABSL_ATTRIBUTE_SECTION_VARIABLE(
        protodesc_cold) = {
        0x000, 
};

static const ::_pbi::MigrationSchema
    schemas[] ABSL_ATTRIBUTE_SECTION_VARIABLE(protodesc_cold) = {
        {0, sizeof(::google::protobuf::Empty)},
};
static const ::_pbi::MessageGlobalsBase* PROTOBUF_NONNULL const
    file_message_globals[] = {
        &::google::protobuf::Empty_globals_,
};
const char descriptor_table_protodef_google_2fprotobuf_2fempty_2eproto[] ABSL_ATTRIBUTE_SECTION_VARIABLE(
    protodesc_cold) = {
    "\n\033google/protobuf/empty.proto\022\017google.pr"
    "otobuf\"\007\n\005EmptyB}\n\023com.google.protobufB\n"
    "EmptyProtoP\001Z.google.golang.org/protobuf"
    "/types/known/emptypb\370\001\001\242\002\003GPB\252\002\036Google.P"
    "rotobuf.WellKnownTypesb\006proto3"
};
static ::absl::once_flag descriptor_table_google_2fprotobuf_2fempty_2eproto_once;
PROTOBUF_CONSTINIT const ::_pbi::DescriptorTable descriptor_table_google_2fprotobuf_2fempty_2eproto = {
    false,
    false,
    190,
    descriptor_table_protodef_google_2fprotobuf_2fempty_2eproto,
    "google/protobuf/empty.proto",
    &descriptor_table_google_2fprotobuf_2fempty_2eproto_once,
    nullptr,
    0,
    1,
    schemas,
    file_message_globals,
    TableStruct_google_2fprotobuf_2fempty_2eproto::offsets,
    file_level_enum_descriptors_google_2fprotobuf_2fempty_2eproto,
    file_level_service_descriptors_google_2fprotobuf_2fempty_2eproto,
};
namespace google {
namespace protobuf {


Empty::Empty(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Empty_globals_.class_data) {
#else
    : Super_(arena) {
#endif

}
Empty::Empty(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const Empty& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Empty_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  Empty& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::google::protobuf::UnknownFieldSet>(
      from._internal_metadata_);

  
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
Empty::GetClassData() const {
  ::google::protobuf::internal::PrefetchToLocalCache(&Empty_globals_);
  ::google::protobuf::internal::PrefetchToLocalCache(
      ::google::protobuf::internal::MessageGlobalsBase::ToParseTableBase(&Empty_globals_));
  return &Empty_globals_.class_data;
}







::google::protobuf::Metadata Empty::GetMetadata() const {
  return Super_::GetMetadataImpl(Empty_globals_.class_data);
}

}  
}  
namespace google {
namespace protobuf {
}  
}  

PROTOBUF_ATTRIBUTE_INIT_PRIORITY2 static ::std::false_type
    _static_init2_ [[maybe_unused]] =
        (::_pbi::AddDescriptors(&descriptor_table_google_2fprotobuf_2fempty_2eproto),
         ::std::false_type{});
#include "google/protobuf/port_undef.inc"

