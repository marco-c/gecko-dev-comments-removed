





#include "opentelemetry/proto/trace/v1/trace.pb.h"

#include <algorithm>
#include <type_traits>
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/generated_message_tctable_impl.h"
#include "google/protobuf/internal_visibility.h"
#include "google/protobuf/extension_set.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/private_access.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/zero_copy_stream_impl_lite.h"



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
namespace opentelemetry {
namespace proto {
namespace trace {
namespace v1 {
class Status::_Internal {
 public:
  using HasBits = decltype(::std::declval<Status>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(Status, _impl_._has_bits_);

  static constexpr Status::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr Status::ParseTableT_ Status::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(Status, _impl_._has_bits_),
      0, 
      3, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967289,  
      offsetof(ParseTableT_, field_entries),
      2,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastUS1,
       {18, 0, 0,
        PROTOBUF_FIELD_OFFSET(Status, _impl_.message_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {24, 1, 0,
        PROTOBUF_FIELD_OFFSET(Status, _impl_.code_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(Status, _impl_.message_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kUtf8String | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Status, _impl_.code_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kOpenEnum)},
    }},
    
    {{
      "\43\7\0\0\0\0\0\0"
      "opentelemetry.proto.trace.v1.Status"
      "message"
    }},
  };
}


inline constexpr Status::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : message_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        code_{static_cast< ::opentelemetry::proto::trace::v1::Status_StatusCode >(0)} {}

template <typename>
constexpr Status::Status(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL Status::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) Status(arena);
}
constexpr auto Status::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(Status), alignof(Status));
}
constexpr auto Status::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &Status::MergeImpl,
      Super_::GetNewImpl<Status>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &Status::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(Status, _impl_._cached_size_),
      "opentelemetry.proto.trace.v1.Status",
  };
}
struct StatusGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr StatusGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<Status>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<Status>(
                GetClassData())) {}
  ~StatusGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) Status _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<Status>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(StatusGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const StatusGlobalsTypeInternal Status_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class Span_Link::_Internal {
 public:
  using HasBits = decltype(::std::declval<Span_Link>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(Span_Link, _impl_._has_bits_);

  static constexpr Span_Link::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr Span_Link::ParseTableT_ Span_Link::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(Span_Link, _impl_._has_bits_),
      0, 
      6, 56,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967232,  
      offsetof(ParseTableT_, field_entries),
      6,  
      1,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastBS1,
       {10, 1, 0,
        PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.trace_id_)}},
      
      {::_pbi::TcParser::FastBS1,
       {18, 2, 0,
        PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.span_id_)}},
      
      {::_pbi::TcParser::FastUS1,
       {26, 3, 0,
        PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.trace_state_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {34, 0, 0,
        PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.attributes_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {40, 4, 0,
        PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.dropped_attributes_count_)}},
      
      {::_pbi::TcParser::FastF32S1,
       {53, 5, 0,
        PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.flags_)}},
      {::_pbi::TcParser::MiniParse, {}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.trace_id_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.span_id_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.trace_state_), _Internal::kHasBitsOffset + 3, 0, (0 | ::_fl::kFcOptional | ::_fl::kUtf8String | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.attributes_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.dropped_attributes_count_), _Internal::kHasBitsOffset + 4, 0, (0 | ::_fl::kFcOptional | ::_fl::kUInt32)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.flags_), _Internal::kHasBitsOffset + 5, 0, (0 | ::_fl::kFcOptional | ::_fl::kFixed32)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::common::v1::KeyValue_globals_},
    }},
    {{
      "\46\0\0\13\0\0\0\0"
      "opentelemetry.proto.trace.v1.Span.Link"
      "trace_state"
    }},
  };
}


inline constexpr Span_Link::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : attributes_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span_Link,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span_Link, _impl_.attributes_)>()
         }
        ,
        trace_id_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        span_id_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        trace_state_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        dropped_attributes_count_{0u},
        flags_{0u} {}

template <typename>
constexpr Span_Link::Span_Link(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL Span_Link::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) Span_Link(arena);
}
constexpr auto Span_Link::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(Span_Link), alignof(Span_Link));
}
constexpr auto Span_Link::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &Span_Link::MergeImpl,
      Super_::GetNewImpl<Span_Link>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &Span_Link::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(Span_Link, _impl_._cached_size_),
      "opentelemetry.proto.trace.v1.Span.Link",
  };
}
struct Span_LinkGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr Span_LinkGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<Span_Link>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<Span_Link>(
                GetClassData())) {}
  ~Span_LinkGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) Span_Link _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<Span_Link>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(Span_LinkGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const Span_LinkGlobalsTypeInternal Span_Link_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class Span_Event::_Internal {
 public:
  using HasBits = decltype(::std::declval<Span_Event>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(Span_Event, _impl_._has_bits_);

  static constexpr Span_Event::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr Span_Event::ParseTableT_ Span_Event::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(Span_Event, _impl_._has_bits_),
      0, 
      4, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967280,  
      offsetof(ParseTableT_, field_entries),
      4,  
      1,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastV32S1,
       {32, 3, 0,
        PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.dropped_attributes_count_)}},
      
      {::_pbi::TcParser::FastF64S1,
       {9, 2, 0,
        PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.time_unix_nano_)}},
      
      {::_pbi::TcParser::FastUS1,
       {18, 1, 0,
        PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.name_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {26, 0, 0,
        PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.attributes_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.time_unix_nano_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kFixed64)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.name_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kUtf8String | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.attributes_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.dropped_attributes_count_), _Internal::kHasBitsOffset + 3, 0, (0 | ::_fl::kFcOptional | ::_fl::kUInt32)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::common::v1::KeyValue_globals_},
    }},
    {{
      "\47\0\4\0\0\0\0\0"
      "opentelemetry.proto.trace.v1.Span.Event"
      "name"
    }},
  };
}


inline constexpr Span_Event::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : attributes_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span_Event,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span_Event, _impl_.attributes_)>()
         }
        ,
        name_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        time_unix_nano_{::uint64_t{0u}},
        dropped_attributes_count_{0u} {}

template <typename>
constexpr Span_Event::Span_Event(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL Span_Event::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) Span_Event(arena);
}
constexpr auto Span_Event::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(Span_Event), alignof(Span_Event));
}
constexpr auto Span_Event::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &Span_Event::MergeImpl,
      Super_::GetNewImpl<Span_Event>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &Span_Event::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(Span_Event, _impl_._cached_size_),
      "opentelemetry.proto.trace.v1.Span.Event",
  };
}
struct Span_EventGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr Span_EventGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<Span_Event>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<Span_Event>(
                GetClassData())) {}
  ~Span_EventGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) Span_Event _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<Span_Event>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(Span_EventGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const Span_EventGlobalsTypeInternal Span_Event_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class Span::_Internal {
 public:
  using HasBits = decltype(::std::declval<Span>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(Span, _impl_._has_bits_);

  static constexpr Span::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr Span::ParseTableT_ Span::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(Span, _impl_._has_bits_),
      0, 
      16, 120,  
      offsetof(ParseTableT_, field_lookup_table),
      4294901760,  
      offsetof(ParseTableT_, field_entries),
      16,  
      4,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastF32S2,
       {389, 15, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.flags_)}},
      
      {::_pbi::TcParser::FastBS1,
       {10, 3, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.trace_id_)}},
      
      {::_pbi::TcParser::FastBS1,
       {18, 4, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.span_id_)}},
      
      {::_pbi::TcParser::FastUS1,
       {26, 5, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.trace_state_)}},
      
      {::_pbi::TcParser::FastBS1,
       {34, 6, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.parent_span_id_)}},
      
      {::_pbi::TcParser::FastUS1,
       {42, 7, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.name_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {48, 11, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.kind_)}},
      
      {::_pbi::TcParser::FastF64S1,
       {57, 9, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.start_time_unix_nano_)}},
      
      {::_pbi::TcParser::FastF64S1,
       {65, 10, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.end_time_unix_nano_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {74, 0, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.attributes_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {80, 12, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.dropped_attributes_count_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {90, 1, 1,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.events_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {96, 13, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.dropped_events_count_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {106, 2, 2,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.links_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {112, 14, 0,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.dropped_links_count_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {122, 8, 3,
        PROTOBUF_FIELD_OFFSET(Span, _impl_.status_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.trace_id_), _Internal::kHasBitsOffset + 3, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.span_id_), _Internal::kHasBitsOffset + 4, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.trace_state_), _Internal::kHasBitsOffset + 5, 0, (0 | ::_fl::kFcOptional | ::_fl::kUtf8String | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.parent_span_id_), _Internal::kHasBitsOffset + 6, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.name_), _Internal::kHasBitsOffset + 7, 0, (0 | ::_fl::kFcOptional | ::_fl::kUtf8String | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.kind_), _Internal::kHasBitsOffset + 11, 0, (0 | ::_fl::kFcOptional | ::_fl::kOpenEnum)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.start_time_unix_nano_), _Internal::kHasBitsOffset + 9, 0, (0 | ::_fl::kFcOptional | ::_fl::kFixed64)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.end_time_unix_nano_), _Internal::kHasBitsOffset + 10, 0, (0 | ::_fl::kFcOptional | ::_fl::kFixed64)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.attributes_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.dropped_attributes_count_), _Internal::kHasBitsOffset + 12, 0, (0 | ::_fl::kFcOptional | ::_fl::kUInt32)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.events_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.dropped_events_count_), _Internal::kHasBitsOffset + 13, 0, (0 | ::_fl::kFcOptional | ::_fl::kUInt32)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.links_), _Internal::kHasBitsOffset + 2, 2, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.dropped_links_count_), _Internal::kHasBitsOffset + 14, 0, (0 | ::_fl::kFcOptional | ::_fl::kUInt32)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.status_), _Internal::kHasBitsOffset + 8, 3, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(Span, _impl_.flags_), _Internal::kHasBitsOffset + 15, 0, (0 | ::_fl::kFcOptional | ::_fl::kFixed32)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::common::v1::KeyValue_globals_},
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::trace::v1::Span_Event_globals_},
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::trace::v1::Span_Link_globals_},
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::trace::v1::Status_globals_},
    }},
    {{
      "\41\0\0\13\0\4\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
      "opentelemetry.proto.trace.v1.Span"
      "trace_state"
      "name"
    }},
  };
}


inline constexpr Span::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : attributes_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.attributes_)>()
         }
        ,
        events_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.events_)>()
         }
        ,
        links_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.links_)>()
         }
        ,
        trace_id_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        span_id_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        trace_state_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        parent_span_id_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        name_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        status_{nullptr},
        start_time_unix_nano_{::uint64_t{0u}},
        end_time_unix_nano_{::uint64_t{0u}},
        kind_{static_cast< ::opentelemetry::proto::trace::v1::Span_SpanKind >(0)},
        dropped_attributes_count_{0u},
        dropped_events_count_{0u},
        dropped_links_count_{0u},
        flags_{0u} {}

template <typename>
constexpr Span::Span(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL Span::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) Span(arena);
}
constexpr auto Span::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(Span), alignof(Span));
}
constexpr auto Span::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &Span::MergeImpl,
      Super_::GetNewImpl<Span>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &Span::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(Span, _impl_._cached_size_),
      "opentelemetry.proto.trace.v1.Span",
  };
}
struct SpanGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr SpanGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<Span>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<Span>(
                GetClassData())) {}
  ~SpanGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) Span _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<Span>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(SpanGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const SpanGlobalsTypeInternal Span_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ScopeSpans::_Internal {
 public:
  using HasBits = decltype(::std::declval<ScopeSpans>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_._has_bits_);

  static constexpr ScopeSpans::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ScopeSpans::ParseTableT_ ScopeSpans::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_._has_bits_),
      0, 
      3, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967288,  
      offsetof(ParseTableT_, field_entries),
      3,  
      2,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastMcS1,
       {10, 2, 0,
        PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_.scope_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {18, 0, 1,
        PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_.spans_)}},
      
      {::_pbi::TcParser::FastUS1,
       {26, 1, 0,
        PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_.schema_url_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_.scope_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_.spans_), _Internal::kHasBitsOffset + 0, 1, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_.schema_url_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kUtf8String | ::_fl::kRepAString)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::common::v1::InstrumentationScope_globals_},
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::trace::v1::Span_globals_},
    }},
    {{
      "\47\0\0\12\0\0\0\0"
      "opentelemetry.proto.trace.v1.ScopeSpans"
      "schema_url"
    }},
  };
}


inline constexpr ScopeSpans::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : spans_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::ScopeSpans,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::ScopeSpans, _impl_.spans_)>()
         }
        ,
        schema_url_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        scope_{nullptr} {}

template <typename>
constexpr ScopeSpans::ScopeSpans(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ScopeSpans::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ScopeSpans(arena);
}
constexpr auto ScopeSpans::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ScopeSpans), alignof(ScopeSpans));
}
constexpr auto ScopeSpans::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ScopeSpans::MergeImpl,
      Super_::GetNewImpl<ScopeSpans>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ScopeSpans::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ScopeSpans, _impl_._cached_size_),
      "opentelemetry.proto.trace.v1.ScopeSpans",
  };
}
struct ScopeSpansGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ScopeSpansGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ScopeSpans>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ScopeSpans>(
                GetClassData())) {}
  ~ScopeSpansGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ScopeSpans _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ScopeSpans>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ScopeSpansGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ScopeSpansGlobalsTypeInternal ScopeSpans_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ResourceSpans::_Internal {
 public:
  using HasBits = decltype(::std::declval<ResourceSpans>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_._has_bits_);

  static constexpr ResourceSpans::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ResourceSpans::ParseTableT_ ResourceSpans::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_._has_bits_),
      0, 
      3, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967288,  
      offsetof(ParseTableT_, field_entries),
      3,  
      2,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastMcS1,
       {10, 2, 0,
        PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_.resource_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {18, 0, 1,
        PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_.scope_spans_)}},
      
      {::_pbi::TcParser::FastUS1,
       {26, 1, 0,
        PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_.schema_url_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_.resource_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_.scope_spans_), _Internal::kHasBitsOffset + 0, 1, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_.schema_url_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kUtf8String | ::_fl::kRepAString)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::resource::v1::Resource_globals_},
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::trace::v1::ScopeSpans_globals_},
    }},
    {{
      "\52\0\0\12\0\0\0\0"
      "opentelemetry.proto.trace.v1.ResourceSpans"
      "schema_url"
    }},
  };
}


inline constexpr ResourceSpans::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : scope_spans_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::ResourceSpans,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::ResourceSpans, _impl_.scope_spans_)>()
         }
        ,
        schema_url_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        resource_{nullptr} {}

template <typename>
constexpr ResourceSpans::ResourceSpans(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ResourceSpans::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ResourceSpans(arena);
}
constexpr auto ResourceSpans::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ResourceSpans), alignof(ResourceSpans));
}
constexpr auto ResourceSpans::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ResourceSpans::MergeImpl,
      Super_::GetNewImpl<ResourceSpans>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ResourceSpans::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ResourceSpans, _impl_._cached_size_),
      "opentelemetry.proto.trace.v1.ResourceSpans",
  };
}
struct ResourceSpansGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ResourceSpansGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ResourceSpans>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ResourceSpans>(
                GetClassData())) {}
  ~ResourceSpansGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ResourceSpans _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ResourceSpans>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ResourceSpansGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ResourceSpansGlobalsTypeInternal ResourceSpans_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class TracesData::_Internal {
 public:
  using HasBits = decltype(::std::declval<TracesData>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(TracesData, _impl_._has_bits_);

  static constexpr TracesData::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr TracesData::ParseTableT_ TracesData::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(TracesData, _impl_._has_bits_),
      0, 
      1, 0,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967294,  
      offsetof(ParseTableT_, field_entries),
      1,  
      1,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastMcR1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(TracesData, _impl_.resource_spans_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(TracesData, _impl_.resource_spans_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::opentelemetry::proto::trace::v1::ResourceSpans_globals_},
    }},
    {{
    }},
  };
}


inline constexpr TracesData::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : resource_spans_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::TracesData,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::TracesData, _impl_.resource_spans_)>()
         }
     {}

template <typename>
constexpr TracesData::TracesData(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL TracesData::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) TracesData(arena);
}
constexpr auto TracesData::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(TracesData), alignof(TracesData));
}
constexpr auto TracesData::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &TracesData::MergeImpl,
      Super_::GetNewImpl<TracesData>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &TracesData::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(TracesData, _impl_._cached_size_),
      "opentelemetry.proto.trace.v1.TracesData",
  };
}
struct TracesDataGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr TracesDataGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<TracesData>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<TracesData>(
                GetClassData())) {}
  ~TracesDataGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) TracesData _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<TracesData>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(TracesDataGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const TracesDataGlobalsTypeInternal TracesData_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
}  
}  
}  
}  
namespace opentelemetry {
namespace proto {
namespace trace {
namespace v1 {
PROTOBUF_CONSTINIT const uint32_t Span_SpanKind_internal_data_[] = {
    393216u, 0u, };
static const char Span_SpanKind_names[] = {
    "SPAN_KIND_CLIENT"
    "SPAN_KIND_CONSUMER"
    "SPAN_KIND_INTERNAL"
    "SPAN_KIND_PRODUCER"
    "SPAN_KIND_SERVER"
    "SPAN_KIND_UNSPECIFIED"
};

static const ::google::protobuf::internal::EnumEntry Span_SpanKind_entries[] = {
    {{&Span_SpanKind_names[0], 16}, 3},
    {{&Span_SpanKind_names[16], 18}, 5},
    {{&Span_SpanKind_names[34], 18}, 1},
    {{&Span_SpanKind_names[52], 18}, 4},
    {{&Span_SpanKind_names[70], 16}, 2},
    {{&Span_SpanKind_names[86], 21}, 0},
};

static const int Span_SpanKind_entries_by_number[] = {
    5,  
    2,  
    4,  
    0,  
    3,  
    1,  
};

[[nodiscard]] bool Span_SpanKind_Parse(::absl::string_view name,
                                  Span_SpanKind* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      Span_SpanKind_entries, 6, name, &int_value);
  if (success) {
    *value = static_cast<Span_SpanKind>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    Span_SpanKind_strings[6] = {};

[[nodiscard]] const ::std::string& Span_SpanKind_Name(Span_SpanKind value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      Span_SpanKind_entries, Span_SpanKind_entries_by_number, 6,
      Span_SpanKind_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(Span_SpanKind_entries,
                                  Span_SpanKind_entries_by_number,
                                  6, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : Span_SpanKind_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t Status_StatusCode_internal_data_[] = {
    196608u, 0u, };
static const char Status_StatusCode_names[] = {
    "STATUS_CODE_ERROR"
    "STATUS_CODE_OK"
    "STATUS_CODE_UNSET"
};

static const ::google::protobuf::internal::EnumEntry Status_StatusCode_entries[] = {
    {{&Status_StatusCode_names[0], 17}, 2},
    {{&Status_StatusCode_names[17], 14}, 1},
    {{&Status_StatusCode_names[31], 17}, 0},
};

static const int Status_StatusCode_entries_by_number[] = {
    2,  
    1,  
    0,  
};

[[nodiscard]] bool Status_StatusCode_Parse(::absl::string_view name,
                                  Status_StatusCode* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      Status_StatusCode_entries, 3, name, &int_value);
  if (success) {
    *value = static_cast<Status_StatusCode>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    Status_StatusCode_strings[3] = {};

[[nodiscard]] const ::std::string& Status_StatusCode_Name(Status_StatusCode value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      Status_StatusCode_entries, Status_StatusCode_entries_by_number, 3,
      Status_StatusCode_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(Status_StatusCode_entries,
                                  Status_StatusCode_entries_by_number,
                                  3, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : Status_StatusCode_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t SpanFlags_internal_data_[] = {
    65536u, 196608u, 256u, 255u, 512u, };
static const char SpanFlags_names[] = {
    "SPAN_FLAGS_CONTEXT_HAS_IS_REMOTE_MASK"
    "SPAN_FLAGS_CONTEXT_IS_REMOTE_MASK"
    "SPAN_FLAGS_DO_NOT_USE"
    "SPAN_FLAGS_TRACE_FLAGS_MASK"
};

static const ::google::protobuf::internal::EnumEntry SpanFlags_entries[] = {
    {{&SpanFlags_names[0], 37}, 256},
    {{&SpanFlags_names[37], 33}, 512},
    {{&SpanFlags_names[70], 21}, 0},
    {{&SpanFlags_names[91], 27}, 255},
};

static const int SpanFlags_entries_by_number[] = {
    2,  
    3,  
    0,  
    1,  
};

[[nodiscard]] bool SpanFlags_Parse(::absl::string_view name,
                                  SpanFlags* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      SpanFlags_entries, 4, name, &int_value);
  if (success) {
    *value = static_cast<SpanFlags>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    SpanFlags_strings[4] = {};

[[nodiscard]] const ::std::string& SpanFlags_Name(SpanFlags value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      SpanFlags_entries, SpanFlags_entries_by_number, 4,
      SpanFlags_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(SpanFlags_entries,
                                  SpanFlags_entries_by_number,
                                  4, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : SpanFlags_strings[idx].get();
}


TracesData::TracesData(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &TracesData_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE TracesData::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::opentelemetry::proto::trace::v1::TracesData& from_msg)
      : _has_bits_{from._has_bits_},
        resource_spans_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::TracesData,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::TracesData, _impl_.resource_spans_)>()
          , arena, from.resource_spans_
        }
     {}

TracesData::TracesData(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const TracesData& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &TracesData_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  TracesData& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE TracesData::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : resource_spans_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::TracesData,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::TracesData, _impl_.resource_spans_)>()
         }
     {}

inline void TracesData::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
TracesData::~TracesData() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void TracesData::SharedDtor(
    MessageLite& self) {
  TracesData& this_ = static_cast<TracesData&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
TracesData::GetClassData() const {
  return &TracesData_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void TracesData::Clear(MessageLite& base) {
  TracesData& this_ = static_cast<TracesData&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.resource_spans_.Clear();
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void TracesData::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE TracesData::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const TracesData& this_ = static_cast<const TracesData&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    for (const auto& sub : this_._impl_.resource_spans_) {
      target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
          1, sub, sub.GetCachedSize(), target, stream);
    }
  }

  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE TracesData::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t TracesData::ByteSizeLong(const MessageLite& base) {
  const TracesData& this_ = static_cast<const TracesData&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
   {
    
    cached_has_bits = this_._impl_._has_bits_[0];
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_resource_spans_size();
      for (const auto& msg : this_._internal_resource_spans()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t TracesData::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void TracesData::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  TracesData& this_ = static_cast<TracesData&>(to_msg);
  auto& from = static_cast<const TracesData&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._internal_mutable_resource_spans()->InternalMergeFromWithArena(
        ::google::protobuf::MessageLite::internal_visibility(), arena,
        from._internal_resource_spans());
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void TracesData::CopyFrom(const TracesData& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void TracesData::InternalSwap(TracesData* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.resource_spans_.InternalSwap(&other->_impl_.resource_spans_);
}



void ResourceSpans::clear_resource() {
  ::google::protobuf::internal::TSanWrite(&_impl_);
  if (_impl_.resource_ != nullptr) _impl_.resource_->Clear();
  ClearHasBit(_impl_._has_bits_[0], 0x00000004U);
}
ResourceSpans::ResourceSpans(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ResourceSpans_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ResourceSpans::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::opentelemetry::proto::trace::v1::ResourceSpans& from_msg)
      : _has_bits_{from._has_bits_},
        scope_spans_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::ResourceSpans,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::ResourceSpans, _impl_.scope_spans_)>()
          , arena, from.scope_spans_
        }
        ,
        schema_url_(arena, from.schema_url_) {}

ResourceSpans::ResourceSpans(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ResourceSpans& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ResourceSpans_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ResourceSpans& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.resource_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.resource_)
                 : nullptr;

  
}
PROTOBUF_NDEBUG_INLINE ResourceSpans::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : scope_spans_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::ResourceSpans,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::ResourceSpans, _impl_.scope_spans_)>()
         }
        ,
        schema_url_(arena) {}

inline void ResourceSpans::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  _impl_.resource_ = {};
}
ResourceSpans::~ResourceSpans() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ResourceSpans::SharedDtor(
    MessageLite& self) {
  ResourceSpans& this_ = static_cast<ResourceSpans&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.schema_url_.Destroy();
  delete this_._impl_.resource_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ResourceSpans::GetClassData() const {
  return &ResourceSpans_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ResourceSpans::Clear(MessageLite& base) {
  ResourceSpans& this_ = static_cast<ResourceSpans&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.scope_spans_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.schema_url_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.resource_ != nullptr);
      this_._impl_.resource_->Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ResourceSpans::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ResourceSpans::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ResourceSpans& this_ = static_cast<const ResourceSpans&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.resource_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            1, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.scope_spans_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            2, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_schema_url().empty()) {
        const ::std::string& _s = this_._internal_schema_url();
        ::google::protobuf::internal::WireFormatLite::VerifyUtf8String(
            _s.data(), static_cast<int>(_s.length()), ::google::protobuf::internal::WireFormatLite::SERIALIZE, "opentelemetry.proto.trace.v1.ResourceSpans.schema_url");
        target = stream->WriteStringMaybeAliased(3, _s, target);
      }
    }

  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE ResourceSpans::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ResourceSpans::ByteSizeLong(const MessageLite& base) {
  const ResourceSpans& this_ = static_cast<const ResourceSpans&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_scope_spans_size();
      for (const auto& msg : this_._internal_scope_spans()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_schema_url().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                        this_._internal_schema_url());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.resource_);
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ResourceSpans::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ResourceSpans::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ResourceSpans& this_ = static_cast<ResourceSpans&>(to_msg);
  auto& from = static_cast<const ResourceSpans&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_mutable_scope_spans()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_scope_spans());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!from._internal_schema_url().empty()) {
        this_._internal_set_schema_url(from._internal_schema_url());
      } else if (this_._impl_.schema_url_.IsDefault()) {
        this_._internal_set_schema_url("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.resource_ != nullptr);
      {
        auto*& sub = this_._impl_.resource_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.resource_);
        } else {
          sub->MergeFrom(*from._impl_.resource_);
        }
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ResourceSpans::CopyFrom(const ResourceSpans& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ResourceSpans::InternalSwap(ResourceSpans* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.scope_spans_.InternalSwap(&other->_impl_.scope_spans_);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.schema_url_, &other->_impl_.schema_url_, arena);
  swap(_impl_.resource_, other->_impl_.resource_);
}



void ScopeSpans::clear_scope() {
  ::google::protobuf::internal::TSanWrite(&_impl_);
  if (_impl_.scope_ != nullptr) _impl_.scope_->Clear();
  ClearHasBit(_impl_._has_bits_[0], 0x00000004U);
}
ScopeSpans::ScopeSpans(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ScopeSpans_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ScopeSpans::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::opentelemetry::proto::trace::v1::ScopeSpans& from_msg)
      : _has_bits_{from._has_bits_},
        spans_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::ScopeSpans,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::ScopeSpans, _impl_.spans_)>()
          , arena, from.spans_
        }
        ,
        schema_url_(arena, from.schema_url_) {}

ScopeSpans::ScopeSpans(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ScopeSpans& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ScopeSpans_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ScopeSpans& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.scope_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.scope_)
                 : nullptr;

  
}
PROTOBUF_NDEBUG_INLINE ScopeSpans::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : spans_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::ScopeSpans,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::ScopeSpans, _impl_.spans_)>()
         }
        ,
        schema_url_(arena) {}

inline void ScopeSpans::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  _impl_.scope_ = {};
}
ScopeSpans::~ScopeSpans() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ScopeSpans::SharedDtor(
    MessageLite& self) {
  ScopeSpans& this_ = static_cast<ScopeSpans&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.schema_url_.Destroy();
  delete this_._impl_.scope_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ScopeSpans::GetClassData() const {
  return &ScopeSpans_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ScopeSpans::Clear(MessageLite& base) {
  ScopeSpans& this_ = static_cast<ScopeSpans&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.spans_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.schema_url_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.scope_ != nullptr);
      this_._impl_.scope_->Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ScopeSpans::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ScopeSpans::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ScopeSpans& this_ = static_cast<const ScopeSpans&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.scope_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            1, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.spans_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            2, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_schema_url().empty()) {
        const ::std::string& _s = this_._internal_schema_url();
        ::google::protobuf::internal::WireFormatLite::VerifyUtf8String(
            _s.data(), static_cast<int>(_s.length()), ::google::protobuf::internal::WireFormatLite::SERIALIZE, "opentelemetry.proto.trace.v1.ScopeSpans.schema_url");
        target = stream->WriteStringMaybeAliased(3, _s, target);
      }
    }

  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE ScopeSpans::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ScopeSpans::ByteSizeLong(const MessageLite& base) {
  const ScopeSpans& this_ = static_cast<const ScopeSpans&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_spans_size();
      for (const auto& msg : this_._internal_spans()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_schema_url().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                        this_._internal_schema_url());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.scope_);
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ScopeSpans::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ScopeSpans::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ScopeSpans& this_ = static_cast<ScopeSpans&>(to_msg);
  auto& from = static_cast<const ScopeSpans&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_mutable_spans()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_spans());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!from._internal_schema_url().empty()) {
        this_._internal_set_schema_url(from._internal_schema_url());
      } else if (this_._impl_.schema_url_.IsDefault()) {
        this_._internal_set_schema_url("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.scope_ != nullptr);
      {
        auto*& sub = this_._impl_.scope_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.scope_);
        } else {
          sub->MergeFrom(*from._impl_.scope_);
        }
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ScopeSpans::CopyFrom(const ScopeSpans& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ScopeSpans::InternalSwap(ScopeSpans* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.spans_.InternalSwap(&other->_impl_.spans_);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.schema_url_, &other->_impl_.schema_url_, arena);
  swap(_impl_.scope_, other->_impl_.scope_);
}



void Span_Event::clear_attributes() {
  ::google::protobuf::internal::TSanWrite(&_impl_);
  _impl_.attributes_.Clear();
  ClearHasBit(_impl_._has_bits_[0], 0x00000001U);
}
Span_Event::Span_Event(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Span_Event_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE Span_Event::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::opentelemetry::proto::trace::v1::Span_Event& from_msg)
      : _has_bits_{from._has_bits_},
        attributes_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::Span_Event,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span_Event, _impl_.attributes_)>()
          , arena, from.attributes_
        }
        ,
        name_(arena, from.name_) {}

Span_Event::Span_Event(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const Span_Event& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Span_Event_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  Span_Event& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, time_unix_nano_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, time_unix_nano_),
           offsetof(Impl_, dropped_attributes_count_) -
               offsetof(Impl_, time_unix_nano_) +
               sizeof(Impl_::dropped_attributes_count_));

  
}
PROTOBUF_NDEBUG_INLINE Span_Event::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : attributes_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span_Event,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span_Event, _impl_.attributes_)>()
         }
        ,
        name_(arena) {}

inline void Span_Event::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, time_unix_nano_),
           0,
           offsetof(Impl_, dropped_attributes_count_) -
               offsetof(Impl_, time_unix_nano_) +
               sizeof(Impl_::dropped_attributes_count_));
}
Span_Event::~Span_Event() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void Span_Event::SharedDtor(
    MessageLite& self) {
  Span_Event& this_ = static_cast<Span_Event&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.name_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
Span_Event::GetClassData() const {
  return &Span_Event_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void Span_Event::Clear(MessageLite& base) {
  Span_Event& this_ = static_cast<Span_Event&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x00000003U)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.attributes_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.name_.ClearNonDefaultToEmpty();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x0000000cU)) {
    ::memset(&this_._impl_.time_unix_nano_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.dropped_attributes_count_) -
                 reinterpret_cast<char*>(&this_._impl_.time_unix_nano_)) +
                 sizeof(_impl_.dropped_attributes_count_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void Span_Event::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE Span_Event::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const Span_Event& this_ = static_cast<const Span_Event&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      if (this_._internal_time_unix_nano() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteFixed64ToArray(
            1, this_._internal_time_unix_nano(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_name().empty()) {
        const ::std::string& _s = this_._internal_name();
        ::google::protobuf::internal::WireFormatLite::VerifyUtf8String(
            _s.data(), static_cast<int>(_s.length()), ::google::protobuf::internal::WireFormatLite::SERIALIZE, "opentelemetry.proto.trace.v1.Span.Event.name");
        target = stream->WriteStringMaybeAliased(2, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.attributes_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (this_._internal_dropped_attributes_count() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteUInt32ToArray(
            4, this_._internal_dropped_attributes_count(), target);
      }
    }

  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE Span_Event::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t Span_Event::ByteSizeLong(const MessageLite& base) {
  const Span_Event& this_ = static_cast<const Span_Event&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_attributes_size();
      for (const auto& msg : this_._internal_attributes()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_name().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                        this_._internal_name());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      if (this_._internal_time_unix_nano() != 0) {
        total_size += 9;
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (this_._internal_dropped_attributes_count() != 0) {
        total_size += ::_pbi::WireFormatLite::UInt32SizePlusOne(
            this_._internal_dropped_attributes_count());
      }
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t Span_Event::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void Span_Event::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  Span_Event& this_ = static_cast<Span_Event&>(to_msg);
  auto& from = static_cast<const Span_Event&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_mutable_attributes()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_attributes());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!from._internal_name().empty()) {
        this_._internal_set_name(from._internal_name());
      } else if (this_._impl_.name_.IsDefault()) {
        this_._internal_set_name("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      if (from._internal_time_unix_nano() != 0) {
        this_._impl_.time_unix_nano_ = from._impl_.time_unix_nano_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (from._internal_dropped_attributes_count() != 0) {
        this_._impl_.dropped_attributes_count_ = from._impl_.dropped_attributes_count_;
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void Span_Event::CopyFrom(const Span_Event& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void Span_Event::InternalSwap(Span_Event* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.attributes_.InternalSwap(&other->_impl_.attributes_);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.name_, &other->_impl_.name_, arena);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.dropped_attributes_count_)
      + sizeof(Span_Event::_impl_.dropped_attributes_count_)
      - PROTOBUF_FIELD_OFFSET(Span_Event, _impl_.time_unix_nano_)>(
          reinterpret_cast<char*>(&_impl_.time_unix_nano_),
          reinterpret_cast<char*>(&other->_impl_.time_unix_nano_));
}



void Span_Link::clear_attributes() {
  ::google::protobuf::internal::TSanWrite(&_impl_);
  _impl_.attributes_.Clear();
  ClearHasBit(_impl_._has_bits_[0], 0x00000001U);
}
Span_Link::Span_Link(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Span_Link_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE Span_Link::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::opentelemetry::proto::trace::v1::Span_Link& from_msg)
      : _has_bits_{from._has_bits_},
        attributes_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::Span_Link,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span_Link, _impl_.attributes_)>()
          , arena, from.attributes_
        }
        ,
        trace_id_(arena, from.trace_id_),
        span_id_(arena, from.span_id_),
        trace_state_(arena, from.trace_state_) {}

Span_Link::Span_Link(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const Span_Link& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Span_Link_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  Span_Link& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, dropped_attributes_count_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, dropped_attributes_count_),
           offsetof(Impl_, flags_) -
               offsetof(Impl_, dropped_attributes_count_) +
               sizeof(Impl_::flags_));

  
}
PROTOBUF_NDEBUG_INLINE Span_Link::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : attributes_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span_Link,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span_Link, _impl_.attributes_)>()
         }
        ,
        trace_id_(arena),
        span_id_(arena),
        trace_state_(arena) {}

inline void Span_Link::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, dropped_attributes_count_),
           0,
           offsetof(Impl_, flags_) -
               offsetof(Impl_, dropped_attributes_count_) +
               sizeof(Impl_::flags_));
}
Span_Link::~Span_Link() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void Span_Link::SharedDtor(
    MessageLite& self) {
  Span_Link& this_ = static_cast<Span_Link&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.trace_id_.Destroy();
  this_._impl_.span_id_.Destroy();
  this_._impl_.trace_state_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
Span_Link::GetClassData() const {
  return &Span_Link_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void Span_Link::Clear(MessageLite& base) {
  Span_Link& this_ = static_cast<Span_Link&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x0000000fU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.attributes_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.trace_id_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.span_id_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.trace_state_.ClearNonDefaultToEmpty();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x00000030U)) {
    ::memset(&this_._impl_.dropped_attributes_count_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.flags_) -
                 reinterpret_cast<char*>(&this_._impl_.dropped_attributes_count_)) +
                 sizeof(_impl_.flags_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void Span_Link::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE Span_Link::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const Span_Link& this_ = static_cast<const Span_Link&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_trace_id().empty()) {
        const ::std::string& _s = this_._internal_trace_id();
        target = stream->WriteBytesMaybeAliased(1, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      if (!this_._internal_span_id().empty()) {
        const ::std::string& _s = this_._internal_span_id();
        target = stream->WriteBytesMaybeAliased(2, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (!this_._internal_trace_state().empty()) {
        const ::std::string& _s = this_._internal_trace_state();
        ::google::protobuf::internal::WireFormatLite::VerifyUtf8String(
            _s.data(), static_cast<int>(_s.length()), ::google::protobuf::internal::WireFormatLite::SERIALIZE, "opentelemetry.proto.trace.v1.Span.Link.trace_state");
        target = stream->WriteStringMaybeAliased(3, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.attributes_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            4, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      if (this_._internal_dropped_attributes_count() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteUInt32ToArray(
            5, this_._internal_dropped_attributes_count(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      if (this_._internal_flags() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteFixed32ToArray(
            6, this_._internal_flags(), target);
      }
    }

  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE Span_Link::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t Span_Link::ByteSizeLong(const MessageLite& base) {
  const Span_Link& this_ = static_cast<const Span_Link&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_attributes_size();
      for (const auto& msg : this_._internal_attributes()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!this_._internal_trace_id().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                        this_._internal_trace_id());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      if (!this_._internal_span_id().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                        this_._internal_span_id());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (!this_._internal_trace_state().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                        this_._internal_trace_state());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      if (this_._internal_dropped_attributes_count() != 0) {
        total_size += ::_pbi::WireFormatLite::UInt32SizePlusOne(
            this_._internal_dropped_attributes_count());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      if (this_._internal_flags() != 0) {
        total_size += 5;
      }
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t Span_Link::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void Span_Link::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  Span_Link& this_ = static_cast<Span_Link&>(to_msg);
  auto& from = static_cast<const Span_Link&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_mutable_attributes()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_attributes());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (!from._internal_trace_id().empty()) {
        this_._internal_set_trace_id(from._internal_trace_id());
      } else if (this_._impl_.trace_id_.IsDefault()) {
        this_._internal_set_trace_id("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      if (!from._internal_span_id().empty()) {
        this_._internal_set_span_id(from._internal_span_id());
      } else if (this_._impl_.span_id_.IsDefault()) {
        this_._internal_set_span_id("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (!from._internal_trace_state().empty()) {
        this_._internal_set_trace_state(from._internal_trace_state());
      } else if (this_._impl_.trace_state_.IsDefault()) {
        this_._internal_set_trace_state("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      if (from._internal_dropped_attributes_count() != 0) {
        this_._impl_.dropped_attributes_count_ = from._impl_.dropped_attributes_count_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      if (from._internal_flags() != 0) {
        this_._impl_.flags_ = from._impl_.flags_;
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void Span_Link::CopyFrom(const Span_Link& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void Span_Link::InternalSwap(Span_Link* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.attributes_.InternalSwap(&other->_impl_.attributes_);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.trace_id_, &other->_impl_.trace_id_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.span_id_, &other->_impl_.span_id_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.trace_state_, &other->_impl_.trace_state_, arena);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.flags_)
      + sizeof(Span_Link::_impl_.flags_)
      - PROTOBUF_FIELD_OFFSET(Span_Link, _impl_.dropped_attributes_count_)>(
          reinterpret_cast<char*>(&_impl_.dropped_attributes_count_),
          reinterpret_cast<char*>(&other->_impl_.dropped_attributes_count_));
}



void Span::clear_attributes() {
  ::google::protobuf::internal::TSanWrite(&_impl_);
  _impl_.attributes_.Clear();
  ClearHasBit(_impl_._has_bits_[0], 0x00000001U);
}
Span::Span(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Span_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE Span::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::opentelemetry::proto::trace::v1::Span& from_msg)
      : _has_bits_{from._has_bits_},
        attributes_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::Span,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.attributes_)>()
          , arena, from.attributes_
        }
        ,
        events_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::Span,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.events_)>()
          , arena, from.events_
        }
        ,
        links_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::opentelemetry::proto::trace::v1::Span,
              PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.links_)>()
          , arena, from.links_
        }
        ,
        trace_id_(arena, from.trace_id_),
        span_id_(arena, from.span_id_),
        trace_state_(arena, from.trace_state_),
        parent_span_id_(arena, from.parent_span_id_),
        name_(arena, from.name_) {}

Span::Span(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const Span& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Span_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  Span& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.status_ = (CheckHasBit(cached_has_bits, 0x00000100U))
                 ? Super_::CopyConstruct(arena, *from._impl_.status_)
                 : nullptr;
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, start_time_unix_nano_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, start_time_unix_nano_),
           offsetof(Impl_, flags_) -
               offsetof(Impl_, start_time_unix_nano_) +
               sizeof(Impl_::flags_));

  
}
PROTOBUF_NDEBUG_INLINE Span::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : attributes_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.attributes_)>()
         }
        ,
        events_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.events_)>()
         }
        ,
        links_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::opentelemetry::proto::trace::v1::Span,
            PROTOBUF_FIELD_OFFSET(::opentelemetry::proto::trace::v1::Span, _impl_.links_)>()
         }
        ,
        trace_id_(arena),
        span_id_(arena),
        trace_state_(arena),
        parent_span_id_(arena),
        name_(arena) {}

inline void Span::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, status_),
           0,
           offsetof(Impl_, flags_) -
               offsetof(Impl_, status_) +
               sizeof(Impl_::flags_));
}
Span::~Span() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void Span::SharedDtor(
    MessageLite& self) {
  Span& this_ = static_cast<Span&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.trace_id_.Destroy();
  this_._impl_.span_id_.Destroy();
  this_._impl_.trace_state_.Destroy();
  this_._impl_.parent_span_id_.Destroy();
  this_._impl_.name_.Destroy();
  delete this_._impl_.status_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
Span::GetClassData() const {
  return &Span_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void Span::Clear(MessageLite& base) {
  Span& this_ = static_cast<Span&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x000001ffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.attributes_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.events_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.links_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.trace_id_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      this_._impl_.span_id_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      this_._impl_.trace_state_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000040U)) {
      this_._impl_.parent_span_id_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000080U)) {
      this_._impl_.name_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000100U)) {
      ABSL_DCHECK(this_._impl_.status_ != nullptr);
      this_._impl_.status_->Clear();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x0000fe00U)) {
    ::memset(&this_._impl_.start_time_unix_nano_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.flags_) -
                 reinterpret_cast<char*>(&this_._impl_.start_time_unix_nano_)) +
                 sizeof(_impl_.flags_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void Span::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE Span::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const Span& this_ = static_cast<const Span&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (!this_._internal_trace_id().empty()) {
        const ::std::string& _s = this_._internal_trace_id();
        target = stream->WriteBytesMaybeAliased(1, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      if (!this_._internal_span_id().empty()) {
        const ::std::string& _s = this_._internal_span_id();
        target = stream->WriteBytesMaybeAliased(2, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      if (!this_._internal_trace_state().empty()) {
        const ::std::string& _s = this_._internal_trace_state();
        ::google::protobuf::internal::WireFormatLite::VerifyUtf8String(
            _s.data(), static_cast<int>(_s.length()), ::google::protobuf::internal::WireFormatLite::SERIALIZE, "opentelemetry.proto.trace.v1.Span.trace_state");
        target = stream->WriteStringMaybeAliased(3, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000040U)) {
      if (!this_._internal_parent_span_id().empty()) {
        const ::std::string& _s = this_._internal_parent_span_id();
        target = stream->WriteBytesMaybeAliased(4, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000080U)) {
      if (!this_._internal_name().empty()) {
        const ::std::string& _s = this_._internal_name();
        ::google::protobuf::internal::WireFormatLite::VerifyUtf8String(
            _s.data(), static_cast<int>(_s.length()), ::google::protobuf::internal::WireFormatLite::SERIALIZE, "opentelemetry.proto.trace.v1.Span.name");
        target = stream->WriteStringMaybeAliased(5, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000800U)) {
      if (this_._internal_kind() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteEnumToArray(
            6, this_._internal_kind(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000200U)) {
      if (this_._internal_start_time_unix_nano() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteFixed64ToArray(
            7, this_._internal_start_time_unix_nano(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000400U)) {
      if (this_._internal_end_time_unix_nano() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteFixed64ToArray(
            8, this_._internal_end_time_unix_nano(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.attributes_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            9, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00001000U)) {
      if (this_._internal_dropped_attributes_count() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteUInt32ToArray(
            10, this_._internal_dropped_attributes_count(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      for (const auto& sub : this_._impl_.events_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            11, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00002000U)) {
      if (this_._internal_dropped_events_count() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteUInt32ToArray(
            12, this_._internal_dropped_events_count(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      for (const auto& sub : this_._impl_.links_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            13, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00004000U)) {
      if (this_._internal_dropped_links_count() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteUInt32ToArray(
            14, this_._internal_dropped_links_count(), target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000100U)) {
      {
        auto* sub = this_._impl_.status_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            15, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00008000U)) {
      if (this_._internal_flags() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteFixed32ToArray(
            16, this_._internal_flags(), target);
      }
    }

  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE Span::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t Span::ByteSizeLong(const MessageLite& base) {
  const Span& this_ = static_cast<const Span&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_attributes_size();
      for (const auto& msg : this_._internal_attributes()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1UL * this_._internal_events_size();
      for (const auto& msg : this_._internal_events()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += 1UL * this_._internal_links_size();
      for (const auto& msg : this_._internal_links()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (!this_._internal_trace_id().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                        this_._internal_trace_id());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      if (!this_._internal_span_id().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                        this_._internal_span_id());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      if (!this_._internal_trace_state().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                        this_._internal_trace_state());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000040U)) {
      if (!this_._internal_parent_span_id().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                        this_._internal_parent_span_id());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000080U)) {
      if (!this_._internal_name().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                        this_._internal_name());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000100U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.status_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000200U)) {
      if (this_._internal_start_time_unix_nano() != 0) {
        total_size += 9;
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000400U)) {
      if (this_._internal_end_time_unix_nano() != 0) {
        total_size += 9;
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000800U)) {
      if (this_._internal_kind() != 0) {
        total_size += 1 +
                      ::_pbi::WireFormatLite::EnumSize(this_._internal_kind());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00001000U)) {
      if (this_._internal_dropped_attributes_count() != 0) {
        total_size += ::_pbi::WireFormatLite::UInt32SizePlusOne(
            this_._internal_dropped_attributes_count());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00002000U)) {
      if (this_._internal_dropped_events_count() != 0) {
        total_size += ::_pbi::WireFormatLite::UInt32SizePlusOne(
            this_._internal_dropped_events_count());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00004000U)) {
      if (this_._internal_dropped_links_count() != 0) {
        total_size += ::_pbi::WireFormatLite::UInt32SizePlusOne(
            this_._internal_dropped_links_count());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00008000U)) {
      if (this_._internal_flags() != 0) {
        total_size += 6;
      }
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t Span::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void Span::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  Span& this_ = static_cast<Span&>(to_msg);
  auto& from = static_cast<const Span&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_mutable_attributes()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_attributes());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_mutable_events()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_events());
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._internal_mutable_links()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_links());
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      if (!from._internal_trace_id().empty()) {
        this_._internal_set_trace_id(from._internal_trace_id());
      } else if (this_._impl_.trace_id_.IsDefault()) {
        this_._internal_set_trace_id("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      if (!from._internal_span_id().empty()) {
        this_._internal_set_span_id(from._internal_span_id());
      } else if (this_._impl_.span_id_.IsDefault()) {
        this_._internal_set_span_id("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      if (!from._internal_trace_state().empty()) {
        this_._internal_set_trace_state(from._internal_trace_state());
      } else if (this_._impl_.trace_state_.IsDefault()) {
        this_._internal_set_trace_state("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000040U)) {
      if (!from._internal_parent_span_id().empty()) {
        this_._internal_set_parent_span_id(from._internal_parent_span_id());
      } else if (this_._impl_.parent_span_id_.IsDefault()) {
        this_._internal_set_parent_span_id("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000080U)) {
      if (!from._internal_name().empty()) {
        this_._internal_set_name(from._internal_name());
      } else if (this_._impl_.name_.IsDefault()) {
        this_._internal_set_name("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000100U)) {
      ABSL_DCHECK(from._impl_.status_ != nullptr);
      {
        auto*& sub = this_._impl_.status_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.status_);
        } else {
          sub->MergeFrom(*from._impl_.status_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000200U)) {
      if (from._internal_start_time_unix_nano() != 0) {
        this_._impl_.start_time_unix_nano_ = from._impl_.start_time_unix_nano_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000400U)) {
      if (from._internal_end_time_unix_nano() != 0) {
        this_._impl_.end_time_unix_nano_ = from._impl_.end_time_unix_nano_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000800U)) {
      if (from._internal_kind() != 0) {
        this_._impl_.kind_ = from._impl_.kind_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00001000U)) {
      if (from._internal_dropped_attributes_count() != 0) {
        this_._impl_.dropped_attributes_count_ = from._impl_.dropped_attributes_count_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00002000U)) {
      if (from._internal_dropped_events_count() != 0) {
        this_._impl_.dropped_events_count_ = from._impl_.dropped_events_count_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00004000U)) {
      if (from._internal_dropped_links_count() != 0) {
        this_._impl_.dropped_links_count_ = from._impl_.dropped_links_count_;
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00008000U)) {
      if (from._internal_flags() != 0) {
        this_._impl_.flags_ = from._impl_.flags_;
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void Span::CopyFrom(const Span& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void Span::InternalSwap(Span* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.attributes_.InternalSwap(&other->_impl_.attributes_);
  _impl_.events_.InternalSwap(&other->_impl_.events_);
  _impl_.links_.InternalSwap(&other->_impl_.links_);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.trace_id_, &other->_impl_.trace_id_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.span_id_, &other->_impl_.span_id_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.trace_state_, &other->_impl_.trace_state_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.parent_span_id_, &other->_impl_.parent_span_id_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.name_, &other->_impl_.name_, arena);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(Span, _impl_.flags_)
      + sizeof(Span::_impl_.flags_)
      - PROTOBUF_FIELD_OFFSET(Span, _impl_.status_)>(
          reinterpret_cast<char*>(&_impl_.status_),
          reinterpret_cast<char*>(&other->_impl_.status_));
}



Status::Status(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Status_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE Status::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::opentelemetry::proto::trace::v1::Status& from_msg)
      : _has_bits_{from._has_bits_},
        message_(arena, from.message_) {}

Status::Status(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const Status& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Status_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  Status& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  _impl_.code_ = from._impl_.code_;

  
}
PROTOBUF_NDEBUG_INLINE Status::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : message_(arena) {}

inline void Status::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  _impl_.code_ = {};
}
Status::~Status() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void Status::SharedDtor(
    MessageLite& self) {
  Status& this_ = static_cast<Status&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.message_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
Status::GetClassData() const {
  return &Status_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void Status::Clear(MessageLite& base) {
  Status& this_ = static_cast<Status&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.message_.ClearNonDefaultToEmpty();
  }
  this_._impl_.code_ = 0;
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void Status::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE Status::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const Status& this_ = static_cast<const Status&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      if (!this_._internal_message().empty()) {
        const ::std::string& _s = this_._internal_message();
        ::google::protobuf::internal::WireFormatLite::VerifyUtf8String(
            _s.data(), static_cast<int>(_s.length()), ::google::protobuf::internal::WireFormatLite::SERIALIZE, "opentelemetry.proto.trace.v1.Status.message");
        target = stream->WriteStringMaybeAliased(2, _s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (this_._internal_code() != 0) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteEnumToArray(
            3, this_._internal_code(), target);
      }
    }

  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE Status::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t Status::ByteSizeLong(const MessageLite& base) {
  const Status& this_ = static_cast<const Status&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      if (!this_._internal_message().empty()) {
        total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                        this_._internal_message());
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (this_._internal_code() != 0) {
        total_size += 1 +
                      ::_pbi::WireFormatLite::EnumSize(this_._internal_code());
      }
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t Status::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void Status::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  Status& this_ = static_cast<Status&>(to_msg);
  auto& from = static_cast<const Status&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      if (!from._internal_message().empty()) {
        this_._internal_set_message(from._internal_message());
      } else if (this_._impl_.message_.IsDefault()) {
        this_._internal_set_message("");
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      if (from._internal_code() != 0) {
        this_._impl_.code_ = from._impl_.code_;
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void Status::CopyFrom(const Status& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void Status::InternalSwap(Status* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.message_, &other->_impl_.message_, arena);
  swap(_impl_.code_, other->_impl_.code_);
}


}  
}  
}  
}  
namespace google {
namespace protobuf {
}  
}  

#include "google/protobuf/port_undef.inc"

