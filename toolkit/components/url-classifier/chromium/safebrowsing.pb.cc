





#include "safebrowsing.pb.h"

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
namespace mozilla {
namespace safebrowsing {
class ThreatListDescriptor::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatListDescriptor>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_._has_bits_);

  static constexpr ThreatListDescriptor::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatListDescriptor::ParseTableT_ ThreatListDescriptor::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_._has_bits_),
      0, 
      3, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967288,  
      offsetof(ParseTableT_, field_entries),
      3,  
      3,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastEvS1,
       {8, 0, 0,
        PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.threat_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {16, 1, 8,
        PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.platform_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {24, 2, 6,
        PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.threat_entry_type_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.threat_type_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kEnum)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.platform_type_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.threat_entry_type_), _Internal::kHasBitsOffset + 2, 2, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
    }},
    {{
        {::_pbi::FieldAuxEnumData{}, ::mozilla::safebrowsing::ThreatType_internal_data_},
        {0, 8},
        {0, 6},
    }},
    {{
    }},
  };
}


inline constexpr ThreatListDescriptor::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : threat_type_{static_cast< ::mozilla::safebrowsing::ThreatType >(0)},
        platform_type_{static_cast< ::mozilla::safebrowsing::PlatformType >(0)},
        threat_entry_type_{static_cast< ::mozilla::safebrowsing::ThreatEntryType >(0)} {}

template <typename>
constexpr ThreatListDescriptor::ThreatListDescriptor(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatListDescriptor::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatListDescriptor(arena);
}
constexpr auto ThreatListDescriptor::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::ZeroInit(sizeof(ThreatListDescriptor), alignof(ThreatListDescriptor));
}
constexpr auto ThreatListDescriptor::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatListDescriptor::MergeImpl,
      Super_::GetNewImpl<ThreatListDescriptor>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatListDescriptor::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatListDescriptor",
  };
}
struct ThreatListDescriptorGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatListDescriptorGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatListDescriptor>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatListDescriptor>(
                GetClassData())) {}
  ~ThreatListDescriptorGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatListDescriptor _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatListDescriptor>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatListDescriptorGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatListDescriptorGlobalsTypeInternal ThreatListDescriptor_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatHit_UserInfo::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatHit_UserInfo>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfo, _impl_._has_bits_);

  static constexpr ThreatHit_UserInfo::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatHit_UserInfo::ParseTableT_ ThreatHit_UserInfo::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfo, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastBS1,
       {18, 1, 0,
        PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfo, _impl_.user_id_)}},
      
      {::_pbi::TcParser::FastBS1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfo, _impl_.region_code_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfo, _impl_.region_code_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfo, _impl_.user_id_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    
    {{
    }},
  };
}


inline constexpr ThreatHit_UserInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : region_code_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        user_id_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()) {}

template <typename>
constexpr ThreatHit_UserInfo::ThreatHit_UserInfo(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatHit_UserInfo::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatHit_UserInfo(arena);
}
constexpr auto ThreatHit_UserInfo::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ThreatHit_UserInfo), alignof(ThreatHit_UserInfo));
}
constexpr auto ThreatHit_UserInfo::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatHit_UserInfo::MergeImpl,
      Super_::GetNewImpl<ThreatHit_UserInfo>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatHit_UserInfo::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfo, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatHit.UserInfo",
  };
}
struct ThreatHit_UserInfoGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatHit_UserInfoGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatHit_UserInfo>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatHit_UserInfo>(
                GetClassData())) {}
  ~ThreatHit_UserInfoGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatHit_UserInfo _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatHit_UserInfo>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatHit_UserInfoGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatHit_UserInfoGlobalsTypeInternal ThreatHit_UserInfo_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatHit_ThreatSource::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatHit_ThreatSource>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_._has_bits_);

  static constexpr ThreatHit_ThreatSource::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatHit_ThreatSource::ParseTableT_ ThreatHit_ThreatSource::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_._has_bits_),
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
      
      {::_pbi::TcParser::FastBS1,
       {34, 2, 0,
        PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.referrer_)}},
      
      {::_pbi::TcParser::FastBS1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.url_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {16, 3, 4,
        PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.type_)}},
      
      {::_pbi::TcParser::FastBS1,
       {26, 1, 0,
        PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.remote_ip_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.url_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.type_), _Internal::kHasBitsOffset + 3, 0, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.remote_ip_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_.referrer_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    {{
        {0, 4},
    }},
    {{
    }},
  };
}


inline constexpr ThreatHit_ThreatSource::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : url_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        remote_ip_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        referrer_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        type_{static_cast< ::mozilla::safebrowsing::ThreatHit_ThreatSourceType >(0)} {}

template <typename>
constexpr ThreatHit_ThreatSource::ThreatHit_ThreatSource(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatHit_ThreatSource::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatHit_ThreatSource(arena);
}
constexpr auto ThreatHit_ThreatSource::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ThreatHit_ThreatSource), alignof(ThreatHit_ThreatSource));
}
constexpr auto ThreatHit_ThreatSource::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatHit_ThreatSource::MergeImpl,
      Super_::GetNewImpl<ThreatHit_ThreatSource>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatHit_ThreatSource::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSource, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatHit.ThreatSource",
  };
}
struct ThreatHit_ThreatSourceGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatHit_ThreatSourceGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatHit_ThreatSource>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatHit_ThreatSource>(
                GetClassData())) {}
  ~ThreatHit_ThreatSourceGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatHit_ThreatSource _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatHit_ThreatSource>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatHit_ThreatSourceGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatHit_ThreatSourceGlobalsTypeInternal ThreatHit_ThreatSource_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatEntryMetadata_MetadataEntry::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatEntryMetadata_MetadataEntry>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntry, _impl_._has_bits_);

  static constexpr ThreatEntryMetadata_MetadataEntry::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatEntryMetadata_MetadataEntry::ParseTableT_ ThreatEntryMetadata_MetadataEntry::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntry, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastBS1,
       {18, 1, 0,
        PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntry, _impl_.value_)}},
      
      {::_pbi::TcParser::FastBS1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntry, _impl_.key_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntry, _impl_.key_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntry, _impl_.value_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    
    {{
    }},
  };
}


inline constexpr ThreatEntryMetadata_MetadataEntry::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : key_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        value_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()) {}

template <typename>
constexpr ThreatEntryMetadata_MetadataEntry::ThreatEntryMetadata_MetadataEntry(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatEntryMetadata_MetadataEntry::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatEntryMetadata_MetadataEntry(arena);
}
constexpr auto ThreatEntryMetadata_MetadataEntry::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ThreatEntryMetadata_MetadataEntry), alignof(ThreatEntryMetadata_MetadataEntry));
}
constexpr auto ThreatEntryMetadata_MetadataEntry::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatEntryMetadata_MetadataEntry::MergeImpl,
      Super_::GetNewImpl<ThreatEntryMetadata_MetadataEntry>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatEntryMetadata_MetadataEntry::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntry, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatEntryMetadata.MetadataEntry",
  };
}
struct ThreatEntryMetadata_MetadataEntryGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatEntryMetadata_MetadataEntryGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatEntryMetadata_MetadataEntry>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatEntryMetadata_MetadataEntry>(
                GetClassData())) {}
  ~ThreatEntryMetadata_MetadataEntryGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatEntryMetadata_MetadataEntry _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatEntryMetadata_MetadataEntry>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata_MetadataEntryGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatEntryMetadata_MetadataEntryGlobalsTypeInternal ThreatEntryMetadata_MetadataEntry_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatEntry::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatEntry>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatEntry, _impl_._has_bits_);

  static constexpr ThreatEntry::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatEntry::ParseTableT_ ThreatEntry::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatEntry, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastBS1,
       {18, 1, 0,
        PROTOBUF_FIELD_OFFSET(ThreatEntry, _impl_.url_)}},
      
      {::_pbi::TcParser::FastBS1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(ThreatEntry, _impl_.hash_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntry, _impl_.hash_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntry, _impl_.url_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    
    {{
    }},
  };
}


inline constexpr ThreatEntry::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : hash_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        url_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()) {}

template <typename>
constexpr ThreatEntry::ThreatEntry(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatEntry::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatEntry(arena);
}
constexpr auto ThreatEntry::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ThreatEntry), alignof(ThreatEntry));
}
constexpr auto ThreatEntry::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatEntry::MergeImpl,
      Super_::GetNewImpl<ThreatEntry>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatEntry::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatEntry, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatEntry",
  };
}
struct ThreatEntryGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatEntryGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatEntry>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatEntry>(
                GetClassData())) {}
  ~ThreatEntryGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatEntry _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatEntry>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatEntryGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatEntryGlobalsTypeInternal ThreatEntry_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class RiceDeltaEncoding::_Internal {
 public:
  using HasBits = decltype(::std::declval<RiceDeltaEncoding>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_._has_bits_);

  static constexpr RiceDeltaEncoding::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr RiceDeltaEncoding::ParseTableT_ RiceDeltaEncoding::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_._has_bits_),
      0, 
      4, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967280,  
      offsetof(ParseTableT_, field_entries),
      4,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastBS1,
       {34, 0, 0,
        PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.encoded_data_)}},
      
      {::_pbi::TcParser::FastV64S1,
       {8, 1, 0,
        PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.first_value_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {16, 2, 0,
        PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.rice_parameter_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {24, 3, 0,
        PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.num_entries_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.first_value_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt64)},
      
      {PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.rice_parameter_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt32)},
      
      {PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.num_entries_), _Internal::kHasBitsOffset + 3, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt32)},
      
      {PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.encoded_data_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    
    {{
    }},
  };
}


inline constexpr RiceDeltaEncoding::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : encoded_data_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        first_value_{::int64_t{0}},
        rice_parameter_{0},
        num_entries_{0} {}

template <typename>
constexpr RiceDeltaEncoding::RiceDeltaEncoding(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL RiceDeltaEncoding::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) RiceDeltaEncoding(arena);
}
constexpr auto RiceDeltaEncoding::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(RiceDeltaEncoding), alignof(RiceDeltaEncoding));
}
constexpr auto RiceDeltaEncoding::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &RiceDeltaEncoding::MergeImpl,
      Super_::GetNewImpl<RiceDeltaEncoding>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &RiceDeltaEncoding::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_._cached_size_),
      "mozilla.safebrowsing.RiceDeltaEncoding",
  };
}
struct RiceDeltaEncodingGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr RiceDeltaEncodingGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<RiceDeltaEncoding>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<RiceDeltaEncoding>(
                GetClassData())) {}
  ~RiceDeltaEncodingGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) RiceDeltaEncoding _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<RiceDeltaEncoding>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(RiceDeltaEncodingGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const RiceDeltaEncodingGlobalsTypeInternal RiceDeltaEncoding_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class RawIndices::_Internal {
 public:
  using HasBits = decltype(::std::declval<RawIndices>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(RawIndices, _impl_._has_bits_);

  static constexpr RawIndices::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr RawIndices::ParseTableT_ RawIndices::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(RawIndices, _impl_._has_bits_),
      0, 
      1, 0,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967294,  
      offsetof(ParseTableT_, field_entries),
      1,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastV32R1,
       {8, 0, 0,
        PROTOBUF_FIELD_OFFSET(RawIndices, _impl_.indices_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(RawIndices, _impl_.indices_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kInt32)},
    }},
    
    {{
    }},
  };
}


inline constexpr RawIndices::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : indices_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::RawIndices,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::RawIndices, _impl_.indices_)>()
         }
     {}

template <typename>
constexpr RawIndices::RawIndices(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL RawIndices::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) RawIndices(arena);
}
constexpr auto RawIndices::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(RawIndices), alignof(RawIndices));
}
constexpr auto RawIndices::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &RawIndices::MergeImpl,
      Super_::GetNewImpl<RawIndices>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &RawIndices::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(RawIndices, _impl_._cached_size_),
      "mozilla.safebrowsing.RawIndices",
  };
}
struct RawIndicesGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr RawIndicesGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<RawIndices>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<RawIndices>(
                GetClassData())) {}
  ~RawIndicesGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) RawIndices _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<RawIndices>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(RawIndicesGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const RawIndicesGlobalsTypeInternal RawIndices_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class RawHashes::_Internal {
 public:
  using HasBits = decltype(::std::declval<RawHashes>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(RawHashes, _impl_._has_bits_);

  static constexpr RawHashes::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr RawHashes::ParseTableT_ RawHashes::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(RawHashes, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastBS1,
       {18, 0, 0,
        PROTOBUF_FIELD_OFFSET(RawHashes, _impl_.raw_hashes_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {8, 1, 0,
        PROTOBUF_FIELD_OFFSET(RawHashes, _impl_.prefix_size_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(RawHashes, _impl_.prefix_size_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt32)},
      
      {PROTOBUF_FIELD_OFFSET(RawHashes, _impl_.raw_hashes_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    
    {{
    }},
  };
}


inline constexpr RawHashes::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : raw_hashes_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        prefix_size_{0} {}

template <typename>
constexpr RawHashes::RawHashes(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL RawHashes::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) RawHashes(arena);
}
constexpr auto RawHashes::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(RawHashes), alignof(RawHashes));
}
constexpr auto RawHashes::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &RawHashes::MergeImpl,
      Super_::GetNewImpl<RawHashes>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &RawHashes::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(RawHashes, _impl_._cached_size_),
      "mozilla.safebrowsing.RawHashes",
  };
}
struct RawHashesGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr RawHashesGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<RawHashes>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<RawHashes>(
                GetClassData())) {}
  ~RawHashesGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) RawHashes _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<RawHashes>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(RawHashesGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const RawHashesGlobalsTypeInternal RawHashes_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_Internal {
 public:
  using HasBits = decltype(::std::declval<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_._has_bits_);

  static constexpr FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::ParseTableT_ FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_._has_bits_),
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
      
      {::_pbi::TcParser::FastEr0R1,
       {32, 0, 2,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.supported_compressions_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {8, 2, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.max_update_entries_)}},
      
      {::_pbi::TcParser::FastV32S1,
       {16, 3, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.max_database_entries_)}},
      
      {::_pbi::TcParser::FastBS1,
       {26, 1, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.region_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.max_update_entries_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt32)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.max_database_entries_), _Internal::kHasBitsOffset + 3, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt32)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.region_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.supported_compressions_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kEnumRange)},
    }},
    {{
        {0, 2},
    }},
    {{
    }},
  };
}


inline constexpr FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : supported_compressions_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.supported_compressions_)>()
         }
        ,
        region_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        max_update_entries_{0},
        max_database_entries_{0} {}

template <typename>
constexpr FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints(arena);
}
constexpr auto FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints), alignof(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints));
}
constexpr auto FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::MergeImpl,
      Super_::GetNewImpl<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_._cached_size_),
      "mozilla.safebrowsing.FetchThreatListUpdatesRequest.ListUpdateRequest.Constraints",
  };
}
struct FetchThreatListUpdatesRequest_ListUpdateRequest_ConstraintsGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FetchThreatListUpdatesRequest_ListUpdateRequest_ConstraintsGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints>(
                GetClassData())) {}
  ~FetchThreatListUpdatesRequest_ListUpdateRequest_ConstraintsGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_ConstraintsGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FetchThreatListUpdatesRequest_ListUpdateRequest_ConstraintsGlobalsTypeInternal FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class Duration::_Internal {
 public:
  using HasBits = decltype(::std::declval<Duration>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(Duration, _impl_._has_bits_);

  static constexpr Duration::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr Duration::ParseTableT_ Duration::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(Duration, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastV32S1,
       {16, 1, 0,
        PROTOBUF_FIELD_OFFSET(Duration, _impl_.nanos_)}},
      
      {::_pbi::TcParser::FastV64S1,
       {8, 0, 0,
        PROTOBUF_FIELD_OFFSET(Duration, _impl_.seconds_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(Duration, _impl_.seconds_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt64)},
      
      {PROTOBUF_FIELD_OFFSET(Duration, _impl_.nanos_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kInt32)},
    }},
    
    {{
    }},
  };
}


inline constexpr Duration::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : seconds_{::int64_t{0}},
        nanos_{0} {}

template <typename>
constexpr Duration::Duration(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL Duration::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) Duration(arena);
}
constexpr auto Duration::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::ZeroInit(sizeof(Duration), alignof(Duration));
}
constexpr auto Duration::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &Duration::MergeImpl,
      Super_::GetNewImpl<Duration>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &Duration::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(Duration, _impl_._cached_size_),
      "mozilla.safebrowsing.Duration",
  };
}
struct DurationGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr DurationGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<Duration>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<Duration>(
                GetClassData())) {}
  ~DurationGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) Duration _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<Duration>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(DurationGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const DurationGlobalsTypeInternal Duration_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ClientInfo::_Internal {
 public:
  using HasBits = decltype(::std::declval<ClientInfo>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ClientInfo, _impl_._has_bits_);

  static constexpr ClientInfo::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ClientInfo::ParseTableT_ ClientInfo::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ClientInfo, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastBS1,
       {18, 1, 0,
        PROTOBUF_FIELD_OFFSET(ClientInfo, _impl_.client_version_)}},
      
      {::_pbi::TcParser::FastBS1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(ClientInfo, _impl_.client_id_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ClientInfo, _impl_.client_id_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(ClientInfo, _impl_.client_version_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    
    {{
    }},
  };
}


inline constexpr ClientInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : client_id_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        client_version_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()) {}

template <typename>
constexpr ClientInfo::ClientInfo(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ClientInfo::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ClientInfo(arena);
}
constexpr auto ClientInfo::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ClientInfo), alignof(ClientInfo));
}
constexpr auto ClientInfo::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ClientInfo::MergeImpl,
      Super_::GetNewImpl<ClientInfo>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ClientInfo::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ClientInfo, _impl_._cached_size_),
      "mozilla.safebrowsing.ClientInfo",
  };
}
struct ClientInfoGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ClientInfoGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ClientInfo>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ClientInfo>(
                GetClassData())) {}
  ~ClientInfoGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ClientInfo _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ClientInfo>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ClientInfoGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ClientInfoGlobalsTypeInternal ClientInfo_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ChromeClientInfo::_Internal {
 public:
  using HasBits = decltype(::std::declval<ChromeClientInfo>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ChromeClientInfo, _impl_._has_bits_);

  static constexpr ChromeClientInfo::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ChromeClientInfo::ParseTableT_ ChromeClientInfo::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ChromeClientInfo, _impl_._has_bits_),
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
      
      {::_pbi::TcParser::FastEr0S1,
       {8, 0, 3,
        PROTOBUF_FIELD_OFFSET(ChromeClientInfo, _impl_.reporting_population_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ChromeClientInfo, _impl_.reporting_population_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
    }},
    {{
        {0, 3},
    }},
    {{
    }},
  };
}


inline constexpr ChromeClientInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : reporting_population_{static_cast< ::mozilla::safebrowsing::ChromeClientInfo_SafeBrowsingReportingPopulation >(0)} {}

template <typename>
constexpr ChromeClientInfo::ChromeClientInfo(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ChromeClientInfo::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ChromeClientInfo(arena);
}
constexpr auto ChromeClientInfo::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::ZeroInit(sizeof(ChromeClientInfo), alignof(ChromeClientInfo));
}
constexpr auto ChromeClientInfo::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ChromeClientInfo::MergeImpl,
      Super_::GetNewImpl<ChromeClientInfo>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ChromeClientInfo::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ChromeClientInfo, _impl_._cached_size_),
      "mozilla.safebrowsing.ChromeClientInfo",
  };
}
struct ChromeClientInfoGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ChromeClientInfoGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ChromeClientInfo>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ChromeClientInfo>(
                GetClassData())) {}
  ~ChromeClientInfoGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ChromeClientInfo _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ChromeClientInfo>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ChromeClientInfoGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ChromeClientInfoGlobalsTypeInternal ChromeClientInfo_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class Checksum::_Internal {
 public:
  using HasBits = decltype(::std::declval<Checksum>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(Checksum, _impl_._has_bits_);

  static constexpr Checksum::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr Checksum::ParseTableT_ Checksum::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(Checksum, _impl_._has_bits_),
      0, 
      1, 0,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967294,  
      offsetof(ParseTableT_, field_entries),
      1,  
      0,  
      offsetof(ParseTableT_, field_names),  
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastBS1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(Checksum, _impl_.sha256_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(Checksum, _impl_.sha256_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
    }},
    
    {{
    }},
  };
}


inline constexpr Checksum::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : sha256_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()) {}

template <typename>
constexpr Checksum::Checksum(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL Checksum::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) Checksum(arena);
}
constexpr auto Checksum::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(Checksum), alignof(Checksum));
}
constexpr auto Checksum::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &Checksum::MergeImpl,
      Super_::GetNewImpl<Checksum>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &Checksum::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(Checksum, _impl_._cached_size_),
      "mozilla.safebrowsing.Checksum",
  };
}
struct ChecksumGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ChecksumGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<Checksum>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<Checksum>(
                GetClassData())) {}
  ~ChecksumGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) Checksum _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<Checksum>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ChecksumGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ChecksumGlobalsTypeInternal Checksum_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatInfo::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatInfo>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_._has_bits_);

  static constexpr ThreatInfo::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatInfo::ParseTableT_ ThreatInfo::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_._has_bits_),
      0, 
      4, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967280,  
      offsetof(ParseTableT_, field_entries),
      4,  
      4,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastEr0R1,
       {32, 3, 6,
        PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.threat_entry_types_)}},
      
      {::_pbi::TcParser::FastEvR1,
       {8, 0, 1,
        PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.threat_types_)}},
      
      {::_pbi::TcParser::FastEr0R1,
       {16, 1, 8,
        PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.platform_types_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {26, 2, 0,
        PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.threat_entries_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.threat_types_), _Internal::kHasBitsOffset + 0, 1, (0 | ::_fl::kFcRepeated | ::_fl::kEnum)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.platform_types_), _Internal::kHasBitsOffset + 1, 2, (0 | ::_fl::kFcRepeated | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.threat_entries_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_.threat_entry_types_), _Internal::kHasBitsOffset + 3, 3, (0 | ::_fl::kFcRepeated | ::_fl::kEnumRange)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatEntry_globals_},
        {::_pbi::FieldAuxEnumData{}, ::mozilla::safebrowsing::ThreatType_internal_data_},
        {0, 8},
        {0, 6},
    }},
    {{
    }},
  };
}


inline constexpr ThreatInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : threat_types_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_types_)>()
         }
        ,
        platform_types_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.platform_types_)>()
         }
        ,
        threat_entries_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_entries_)>()
         }
        ,
        threat_entry_types_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_entry_types_)>()
         }
     {}

template <typename>
constexpr ThreatInfo::ThreatInfo(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatInfo::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatInfo(arena);
}
constexpr auto ThreatInfo::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ThreatInfo), alignof(ThreatInfo));
}
constexpr auto ThreatInfo::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatInfo::MergeImpl,
      Super_::GetNewImpl<ThreatInfo>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatInfo::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatInfo, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatInfo",
  };
}
struct ThreatInfoGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatInfoGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatInfo>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatInfo>(
                GetClassData())) {}
  ~ThreatInfoGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatInfo _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatInfo>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatInfoGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatInfoGlobalsTypeInternal ThreatInfo_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatHit::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatHit>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_._has_bits_);

  static constexpr ThreatHit::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatHit::ParseTableT_ ThreatHit::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_._has_bits_),
      0, 
      6, 56,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967232,  
      offsetof(ParseTableT_, field_entries),
      6,  
      6,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastEvS1,
       {8, 4, 4,
        PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.threat_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {16, 5, 8,
        PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.platform_type_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {26, 1, 0,
        PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.entry_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {34, 0, 1,
        PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.resources_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {42, 2, 2,
        PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.client_info_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {50, 3, 3,
        PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.user_info_)}},
      {::_pbi::TcParser::MiniParse, {}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.threat_type_), _Internal::kHasBitsOffset + 4, 4, (0 | ::_fl::kFcOptional | ::_fl::kEnum)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.platform_type_), _Internal::kHasBitsOffset + 5, 5, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.entry_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.resources_), _Internal::kHasBitsOffset + 0, 1, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.client_info_), _Internal::kHasBitsOffset + 2, 2, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.user_info_), _Internal::kHasBitsOffset + 3, 3, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatEntry_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatHit_ThreatSource_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ClientInfo_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatHit_UserInfo_globals_},
        {::_pbi::FieldAuxEnumData{}, ::mozilla::safebrowsing::ThreatType_internal_data_},
        {0, 8},
    }},
    {{
    }},
  };
}


inline constexpr ThreatHit::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : resources_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatHit,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatHit, _impl_.resources_)>()
         }
        ,
        entry_{nullptr},
        client_info_{nullptr},
        user_info_{nullptr},
        threat_type_{static_cast< ::mozilla::safebrowsing::ThreatType >(0)},
        platform_type_{static_cast< ::mozilla::safebrowsing::PlatformType >(0)} {}

template <typename>
constexpr ThreatHit::ThreatHit(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatHit::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatHit(arena);
}
constexpr auto ThreatHit::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ThreatHit), alignof(ThreatHit));
}
constexpr auto ThreatHit::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatHit::MergeImpl,
      Super_::GetNewImpl<ThreatHit>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatHit::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatHit",
  };
}
struct ThreatHitGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatHitGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatHit>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatHit>(
                GetClassData())) {}
  ~ThreatHitGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatHit _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatHit>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatHitGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatHitGlobalsTypeInternal ThreatHit_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatEntrySet::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatEntrySet>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_._has_bits_);

  static constexpr ThreatEntrySet::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatEntrySet::ParseTableT_ ThreatEntrySet::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_._has_bits_),
      0, 
      5, 56,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967264,  
      offsetof(ParseTableT_, field_entries),
      5,  
      5,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastEr0S1,
       {8, 4, 2,
        PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.compression_type_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {18, 0, 0,
        PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.raw_hashes_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {26, 1, 1,
        PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.raw_indices_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {34, 2, 2,
        PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.rice_hashes_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {42, 3, 3,
        PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.rice_indices_)}},
      {::_pbi::TcParser::MiniParse, {}},
      {::_pbi::TcParser::MiniParse, {}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.compression_type_), _Internal::kHasBitsOffset + 4, 4, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.raw_hashes_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.raw_indices_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.rice_hashes_), _Internal::kHasBitsOffset + 2, 2, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.rice_indices_), _Internal::kHasBitsOffset + 3, 3, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::RawHashes_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::RawIndices_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::RiceDeltaEncoding_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::RiceDeltaEncoding_globals_},
        {0, 2},
    }},
    {{
    }},
  };
}


inline constexpr ThreatEntrySet::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : raw_hashes_{nullptr},
        raw_indices_{nullptr},
        rice_hashes_{nullptr},
        rice_indices_{nullptr},
        compression_type_{static_cast< ::mozilla::safebrowsing::CompressionType >(0)} {}

template <typename>
constexpr ThreatEntrySet::ThreatEntrySet(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatEntrySet::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatEntrySet(arena);
}
constexpr auto ThreatEntrySet::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::ZeroInit(sizeof(ThreatEntrySet), alignof(ThreatEntrySet));
}
constexpr auto ThreatEntrySet::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatEntrySet::MergeImpl,
      Super_::GetNewImpl<ThreatEntrySet>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatEntrySet::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatEntrySet",
  };
}
struct ThreatEntrySetGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatEntrySetGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatEntrySet>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatEntrySet>(
                GetClassData())) {}
  ~ThreatEntrySetGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatEntrySet _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatEntrySet>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatEntrySetGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatEntrySetGlobalsTypeInternal ThreatEntrySet_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatEntryMetadata::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatEntryMetadata>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata, _impl_._has_bits_);

  static constexpr ThreatEntryMetadata::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatEntryMetadata::ParseTableT_ ThreatEntryMetadata::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata, _impl_._has_bits_),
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
        PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata, _impl_.entries_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata, _impl_.entries_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatEntryMetadata_MetadataEntry_globals_},
    }},
    {{
    }},
  };
}


inline constexpr ThreatEntryMetadata::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : entries_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatEntryMetadata,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatEntryMetadata, _impl_.entries_)>()
         }
     {}

template <typename>
constexpr ThreatEntryMetadata::ThreatEntryMetadata(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatEntryMetadata::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatEntryMetadata(arena);
}
constexpr auto ThreatEntryMetadata::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ThreatEntryMetadata), alignof(ThreatEntryMetadata));
}
constexpr auto ThreatEntryMetadata::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatEntryMetadata::MergeImpl,
      Super_::GetNewImpl<ThreatEntryMetadata>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatEntryMetadata::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatEntryMetadata, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatEntryMetadata",
  };
}
struct ThreatEntryMetadataGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatEntryMetadataGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatEntryMetadata>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatEntryMetadata>(
                GetClassData())) {}
  ~ThreatEntryMetadataGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatEntryMetadata _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatEntryMetadata>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatEntryMetadataGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatEntryMetadataGlobalsTypeInternal ThreatEntryMetadata_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ListThreatListsResponse::_Internal {
 public:
  using HasBits = decltype(::std::declval<ListThreatListsResponse>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ListThreatListsResponse, _impl_._has_bits_);

  static constexpr ListThreatListsResponse::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ListThreatListsResponse::ParseTableT_ ListThreatListsResponse::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ListThreatListsResponse, _impl_._has_bits_),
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
        PROTOBUF_FIELD_OFFSET(ListThreatListsResponse, _impl_.threat_lists_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ListThreatListsResponse, _impl_.threat_lists_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatListDescriptor_globals_},
    }},
    {{
    }},
  };
}


inline constexpr ListThreatListsResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : threat_lists_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ListThreatListsResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ListThreatListsResponse, _impl_.threat_lists_)>()
         }
     {}

template <typename>
constexpr ListThreatListsResponse::ListThreatListsResponse(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ListThreatListsResponse::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ListThreatListsResponse(arena);
}
constexpr auto ListThreatListsResponse::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(ListThreatListsResponse), alignof(ListThreatListsResponse));
}
constexpr auto ListThreatListsResponse::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ListThreatListsResponse::MergeImpl,
      Super_::GetNewImpl<ListThreatListsResponse>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ListThreatListsResponse::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ListThreatListsResponse, _impl_._cached_size_),
      "mozilla.safebrowsing.ListThreatListsResponse",
  };
}
struct ListThreatListsResponseGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ListThreatListsResponseGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ListThreatListsResponse>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ListThreatListsResponse>(
                GetClassData())) {}
  ~ListThreatListsResponseGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ListThreatListsResponse _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ListThreatListsResponse>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ListThreatListsResponseGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ListThreatListsResponseGlobalsTypeInternal ListThreatListsResponse_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FetchThreatListUpdatesRequest_ListUpdateRequest::_Internal {
 public:
  using HasBits = decltype(::std::declval<FetchThreatListUpdatesRequest_ListUpdateRequest>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_._has_bits_);

  static constexpr FetchThreatListUpdatesRequest_ListUpdateRequest::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FetchThreatListUpdatesRequest_ListUpdateRequest::ParseTableT_ FetchThreatListUpdatesRequest_ListUpdateRequest::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_._has_bits_),
      0, 
      5, 56,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967264,  
      offsetof(ParseTableT_, field_entries),
      5,  
      4,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastEvS1,
       {8, 2, 1,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.threat_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {16, 3, 8,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.platform_type_)}},
      
      {::_pbi::TcParser::FastBS1,
       {26, 0, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.state_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {34, 1, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.constraints_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {40, 4, 6,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.threat_entry_type_)}},
      {::_pbi::TcParser::MiniParse, {}},
      {::_pbi::TcParser::MiniParse, {}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.threat_type_), _Internal::kHasBitsOffset + 2, 1, (0 | ::_fl::kFcOptional | ::_fl::kEnum)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.platform_type_), _Internal::kHasBitsOffset + 3, 2, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.state_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.constraints_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.threat_entry_type_), _Internal::kHasBitsOffset + 4, 3, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints_globals_},
        {::_pbi::FieldAuxEnumData{}, ::mozilla::safebrowsing::ThreatType_internal_data_},
        {0, 8},
        {0, 6},
    }},
    {{
    }},
  };
}


inline constexpr FetchThreatListUpdatesRequest_ListUpdateRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : state_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        constraints_{nullptr},
        threat_type_{static_cast< ::mozilla::safebrowsing::ThreatType >(0)},
        platform_type_{static_cast< ::mozilla::safebrowsing::PlatformType >(0)},
        threat_entry_type_{static_cast< ::mozilla::safebrowsing::ThreatEntryType >(0)} {}

template <typename>
constexpr FetchThreatListUpdatesRequest_ListUpdateRequest::FetchThreatListUpdatesRequest_ListUpdateRequest(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FetchThreatListUpdatesRequest_ListUpdateRequest::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FetchThreatListUpdatesRequest_ListUpdateRequest(arena);
}
constexpr auto FetchThreatListUpdatesRequest_ListUpdateRequest::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FetchThreatListUpdatesRequest_ListUpdateRequest), alignof(FetchThreatListUpdatesRequest_ListUpdateRequest));
}
constexpr auto FetchThreatListUpdatesRequest_ListUpdateRequest::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FetchThreatListUpdatesRequest_ListUpdateRequest::MergeImpl,
      Super_::GetNewImpl<FetchThreatListUpdatesRequest_ListUpdateRequest>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FetchThreatListUpdatesRequest_ListUpdateRequest::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_._cached_size_),
      "mozilla.safebrowsing.FetchThreatListUpdatesRequest.ListUpdateRequest",
  };
}
struct FetchThreatListUpdatesRequest_ListUpdateRequestGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FetchThreatListUpdatesRequest_ListUpdateRequestGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FetchThreatListUpdatesRequest_ListUpdateRequest>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesRequest_ListUpdateRequest>(
                GetClassData())) {}
  ~FetchThreatListUpdatesRequest_ListUpdateRequestGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FetchThreatListUpdatesRequest_ListUpdateRequest _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesRequest_ListUpdateRequest>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequestGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FetchThreatListUpdatesRequest_ListUpdateRequestGlobalsTypeInternal FetchThreatListUpdatesRequest_ListUpdateRequest_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class ThreatMatch::_Internal {
 public:
  using HasBits = decltype(::std::declval<ThreatMatch>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_._has_bits_);

  static constexpr ThreatMatch::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr ThreatMatch::ParseTableT_ ThreatMatch::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_._has_bits_),
      0, 
      6, 56,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967232,  
      offsetof(ParseTableT_, field_entries),
      6,  
      6,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastEvS1,
       {8, 3, 3,
        PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {16, 4, 8,
        PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.platform_type_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {26, 0, 0,
        PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {34, 1, 1,
        PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_entry_metadata_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {42, 2, 2,
        PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.cache_duration_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {48, 5, 6,
        PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_entry_type_)}},
      {::_pbi::TcParser::MiniParse, {}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_type_), _Internal::kHasBitsOffset + 3, 3, (0 | ::_fl::kFcOptional | ::_fl::kEnum)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.platform_type_), _Internal::kHasBitsOffset + 4, 4, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_entry_metadata_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.cache_duration_), _Internal::kHasBitsOffset + 2, 2, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_entry_type_), _Internal::kHasBitsOffset + 5, 5, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatEntry_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatEntryMetadata_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::Duration_globals_},
        {::_pbi::FieldAuxEnumData{}, ::mozilla::safebrowsing::ThreatType_internal_data_},
        {0, 8},
        {0, 6},
    }},
    {{
    }},
  };
}


inline constexpr ThreatMatch::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : threat_{nullptr},
        threat_entry_metadata_{nullptr},
        cache_duration_{nullptr},
        threat_type_{static_cast< ::mozilla::safebrowsing::ThreatType >(0)},
        platform_type_{static_cast< ::mozilla::safebrowsing::PlatformType >(0)},
        threat_entry_type_{static_cast< ::mozilla::safebrowsing::ThreatEntryType >(0)} {}

template <typename>
constexpr ThreatMatch::ThreatMatch(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL ThreatMatch::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) ThreatMatch(arena);
}
constexpr auto ThreatMatch::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::ZeroInit(sizeof(ThreatMatch), alignof(ThreatMatch));
}
constexpr auto ThreatMatch::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &ThreatMatch::MergeImpl,
      Super_::GetNewImpl<ThreatMatch>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &ThreatMatch::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_._cached_size_),
      "mozilla.safebrowsing.ThreatMatch",
  };
}
struct ThreatMatchGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr ThreatMatchGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<ThreatMatch>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<ThreatMatch>(
                GetClassData())) {}
  ~ThreatMatchGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) ThreatMatch _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<ThreatMatch>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(ThreatMatchGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const ThreatMatchGlobalsTypeInternal ThreatMatch_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FindThreatMatchesRequest::_Internal {
 public:
  using HasBits = decltype(::std::declval<FindThreatMatchesRequest>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_._has_bits_);

  static constexpr FindThreatMatchesRequest::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FindThreatMatchesRequest::ParseTableT_ FindThreatMatchesRequest::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      2,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastMcS1,
       {18, 1, 1,
        PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_.threat_info_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_.client_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_.client_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_.threat_info_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ClientInfo_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatInfo_globals_},
    }},
    {{
    }},
  };
}


inline constexpr FindThreatMatchesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : client_{nullptr},
        threat_info_{nullptr} {}

template <typename>
constexpr FindThreatMatchesRequest::FindThreatMatchesRequest(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FindThreatMatchesRequest::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FindThreatMatchesRequest(arena);
}
constexpr auto FindThreatMatchesRequest::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::ZeroInit(sizeof(FindThreatMatchesRequest), alignof(FindThreatMatchesRequest));
}
constexpr auto FindThreatMatchesRequest::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FindThreatMatchesRequest::MergeImpl,
      Super_::GetNewImpl<FindThreatMatchesRequest>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FindThreatMatchesRequest::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_._cached_size_),
      "mozilla.safebrowsing.FindThreatMatchesRequest",
  };
}
struct FindThreatMatchesRequestGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FindThreatMatchesRequestGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FindThreatMatchesRequest>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FindThreatMatchesRequest>(
                GetClassData())) {}
  ~FindThreatMatchesRequestGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FindThreatMatchesRequest _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FindThreatMatchesRequest>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequestGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FindThreatMatchesRequestGlobalsTypeInternal FindThreatMatchesRequest_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FindFullHashesRequest::_Internal {
 public:
  using HasBits = decltype(::std::declval<FindFullHashesRequest>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_._has_bits_);

  static constexpr FindFullHashesRequest::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FindFullHashesRequest::ParseTableT_ FindFullHashesRequest::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_._has_bits_),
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
       {10, 1, 0,
        PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.client_)}},
      
      {::_pbi::TcParser::FastBR1,
       {18, 0, 0,
        PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.client_states_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {26, 2, 1,
        PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.threat_info_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.client_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.client_states_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kBytes | ::_fl::kRepSString)},
      
      {PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.threat_info_), _Internal::kHasBitsOffset + 2, 1, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ClientInfo_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatInfo_globals_},
    }},
    {{
    }},
  };
}


inline constexpr FindFullHashesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : client_states_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FindFullHashesRequest,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindFullHashesRequest, _impl_.client_states_)>()
         }
        ,
        client_{nullptr},
        threat_info_{nullptr} {}

template <typename>
constexpr FindFullHashesRequest::FindFullHashesRequest(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FindFullHashesRequest::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FindFullHashesRequest(arena);
}
constexpr auto FindFullHashesRequest::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FindFullHashesRequest), alignof(FindFullHashesRequest));
}
constexpr auto FindFullHashesRequest::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FindFullHashesRequest::MergeImpl,
      Super_::GetNewImpl<FindFullHashesRequest>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FindFullHashesRequest::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_._cached_size_),
      "mozilla.safebrowsing.FindFullHashesRequest",
  };
}
struct FindFullHashesRequestGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FindFullHashesRequestGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FindFullHashesRequest>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FindFullHashesRequest>(
                GetClassData())) {}
  ~FindFullHashesRequestGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FindFullHashesRequest _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FindFullHashesRequest>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FindFullHashesRequestGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FindFullHashesRequestGlobalsTypeInternal FindFullHashesRequest_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FetchThreatListUpdatesResponse_ListUpdateResponse::_Internal {
 public:
  using HasBits = decltype(::std::declval<FetchThreatListUpdatesResponse_ListUpdateResponse>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_._has_bits_);

  static constexpr FetchThreatListUpdatesResponse_ListUpdateResponse::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FetchThreatListUpdatesResponse_ListUpdateResponse::ParseTableT_ FetchThreatListUpdatesResponse_ListUpdateResponse::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_._has_bits_),
      0, 
      8, 56,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967040,  
      offsetof(ParseTableT_, field_entries),
      8,  
      7,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastMcS1,
       {66, 3, 2,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.checksum_)}},
      
      {::_pbi::TcParser::FastEvS1,
       {8, 4, 3,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.threat_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {16, 5, 6,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.threat_entry_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {24, 6, 8,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.platform_type_)}},
      
      {::_pbi::TcParser::FastEr0S1,
       {32, 7, 2,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.response_type_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {42, 0, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.additions_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {50, 1, 1,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.removals_)}},
      
      {::_pbi::TcParser::FastBS1,
       {58, 2, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.new_client_state_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.threat_type_), _Internal::kHasBitsOffset + 4, 3, (0 | ::_fl::kFcOptional | ::_fl::kEnum)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.threat_entry_type_), _Internal::kHasBitsOffset + 5, 4, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.platform_type_), _Internal::kHasBitsOffset + 6, 5, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.response_type_), _Internal::kHasBitsOffset + 7, 6, (0 | ::_fl::kFcOptional | ::_fl::kEnumRange)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.additions_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.removals_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.new_client_state_), _Internal::kHasBitsOffset + 2, 0, (0 | ::_fl::kFcOptional | ::_fl::kBytes | ::_fl::kRepAString)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.checksum_), _Internal::kHasBitsOffset + 3, 2, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatEntrySet_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatEntrySet_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::Checksum_globals_},
        {::_pbi::FieldAuxEnumData{}, ::mozilla::safebrowsing::ThreatType_internal_data_},
        {0, 6},
        {0, 8},
        {0, 2},
    }},
    {{
    }},
  };
}


inline constexpr FetchThreatListUpdatesResponse_ListUpdateResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : additions_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.additions_)>()
         }
        ,
        removals_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.removals_)>()
         }
        ,
        new_client_state_(
            &::google::protobuf::internal::fixed_address_empty_string,
            ::_pbi::ConstantInitialized()),
        checksum_{nullptr},
        threat_type_{static_cast< ::mozilla::safebrowsing::ThreatType >(0)},
        threat_entry_type_{static_cast< ::mozilla::safebrowsing::ThreatEntryType >(0)},
        platform_type_{static_cast< ::mozilla::safebrowsing::PlatformType >(0)},
        response_type_{static_cast< ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType >(0)} {}

template <typename>
constexpr FetchThreatListUpdatesResponse_ListUpdateResponse::FetchThreatListUpdatesResponse_ListUpdateResponse(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FetchThreatListUpdatesResponse_ListUpdateResponse::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FetchThreatListUpdatesResponse_ListUpdateResponse(arena);
}
constexpr auto FetchThreatListUpdatesResponse_ListUpdateResponse::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FetchThreatListUpdatesResponse_ListUpdateResponse), alignof(FetchThreatListUpdatesResponse_ListUpdateResponse));
}
constexpr auto FetchThreatListUpdatesResponse_ListUpdateResponse::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FetchThreatListUpdatesResponse_ListUpdateResponse::MergeImpl,
      Super_::GetNewImpl<FetchThreatListUpdatesResponse_ListUpdateResponse>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FetchThreatListUpdatesResponse_ListUpdateResponse::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_._cached_size_),
      "mozilla.safebrowsing.FetchThreatListUpdatesResponse.ListUpdateResponse",
  };
}
struct FetchThreatListUpdatesResponse_ListUpdateResponseGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FetchThreatListUpdatesResponse_ListUpdateResponseGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FetchThreatListUpdatesResponse_ListUpdateResponse>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesResponse_ListUpdateResponse>(
                GetClassData())) {}
  ~FetchThreatListUpdatesResponse_ListUpdateResponseGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FetchThreatListUpdatesResponse_ListUpdateResponse _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesResponse_ListUpdateResponse>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponseGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FetchThreatListUpdatesResponse_ListUpdateResponseGlobalsTypeInternal FetchThreatListUpdatesResponse_ListUpdateResponse_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FetchThreatListUpdatesRequest::_Internal {
 public:
  using HasBits = decltype(::std::declval<FetchThreatListUpdatesRequest>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_._has_bits_);

  static constexpr FetchThreatListUpdatesRequest::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FetchThreatListUpdatesRequest::ParseTableT_ FetchThreatListUpdatesRequest::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_._has_bits_),
      0, 
      4, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967282,  
      offsetof(ParseTableT_, field_entries),
      3,  
      3,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastMcS1,
       {34, 2, 2,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.chrome_client_info_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {10, 1, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.client_)}},
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastMcR1,
       {26, 0, 1,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.list_update_requests_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.client_), _Internal::kHasBitsOffset + 1, 0, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.list_update_requests_), _Internal::kHasBitsOffset + 0, 1, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.chrome_client_info_), _Internal::kHasBitsOffset + 2, 2, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ClientInfo_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ChromeClientInfo_globals_},
    }},
    {{
    }},
  };
}


inline constexpr FetchThreatListUpdatesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : list_update_requests_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesRequest,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesRequest, _impl_.list_update_requests_)>()
         }
        ,
        client_{nullptr},
        chrome_client_info_{nullptr} {}

template <typename>
constexpr FetchThreatListUpdatesRequest::FetchThreatListUpdatesRequest(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FetchThreatListUpdatesRequest::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FetchThreatListUpdatesRequest(arena);
}
constexpr auto FetchThreatListUpdatesRequest::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FetchThreatListUpdatesRequest), alignof(FetchThreatListUpdatesRequest));
}
constexpr auto FetchThreatListUpdatesRequest::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FetchThreatListUpdatesRequest::MergeImpl,
      Super_::GetNewImpl<FetchThreatListUpdatesRequest>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FetchThreatListUpdatesRequest::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_._cached_size_),
      "mozilla.safebrowsing.FetchThreatListUpdatesRequest",
  };
}
struct FetchThreatListUpdatesRequestGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FetchThreatListUpdatesRequestGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FetchThreatListUpdatesRequest>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesRequest>(
                GetClassData())) {}
  ~FetchThreatListUpdatesRequestGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FetchThreatListUpdatesRequest _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesRequest>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequestGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FetchThreatListUpdatesRequestGlobalsTypeInternal FetchThreatListUpdatesRequest_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FindThreatMatchesResponse::_Internal {
 public:
  using HasBits = decltype(::std::declval<FindThreatMatchesResponse>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FindThreatMatchesResponse, _impl_._has_bits_);

  static constexpr FindThreatMatchesResponse::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FindThreatMatchesResponse::ParseTableT_ FindThreatMatchesResponse::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FindThreatMatchesResponse, _impl_._has_bits_),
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
        PROTOBUF_FIELD_OFFSET(FindThreatMatchesResponse, _impl_.matches_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FindThreatMatchesResponse, _impl_.matches_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatMatch_globals_},
    }},
    {{
    }},
  };
}


inline constexpr FindThreatMatchesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : matches_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FindThreatMatchesResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindThreatMatchesResponse, _impl_.matches_)>()
         }
     {}

template <typename>
constexpr FindThreatMatchesResponse::FindThreatMatchesResponse(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FindThreatMatchesResponse::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FindThreatMatchesResponse(arena);
}
constexpr auto FindThreatMatchesResponse::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FindThreatMatchesResponse), alignof(FindThreatMatchesResponse));
}
constexpr auto FindThreatMatchesResponse::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FindThreatMatchesResponse::MergeImpl,
      Super_::GetNewImpl<FindThreatMatchesResponse>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FindThreatMatchesResponse::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FindThreatMatchesResponse, _impl_._cached_size_),
      "mozilla.safebrowsing.FindThreatMatchesResponse",
  };
}
struct FindThreatMatchesResponseGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FindThreatMatchesResponseGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FindThreatMatchesResponse>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FindThreatMatchesResponse>(
                GetClassData())) {}
  ~FindThreatMatchesResponseGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FindThreatMatchesResponse _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FindThreatMatchesResponse>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FindThreatMatchesResponseGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FindThreatMatchesResponseGlobalsTypeInternal FindThreatMatchesResponse_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FindFullHashesResponse::_Internal {
 public:
  using HasBits = decltype(::std::declval<FindFullHashesResponse>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_._has_bits_);

  static constexpr FindFullHashesResponse::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FindFullHashesResponse::ParseTableT_ FindFullHashesResponse::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_._has_bits_),
      0, 
      3, 24,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967288,  
      offsetof(ParseTableT_, field_entries),
      3,  
      3,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      {::_pbi::TcParser::MiniParse, {}},
      
      {::_pbi::TcParser::FastMcR1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.matches_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {18, 1, 1,
        PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.minimum_wait_duration_)}},
      
      {::_pbi::TcParser::FastMcS1,
       {26, 2, 2,
        PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.negative_cache_duration_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.matches_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.minimum_wait_duration_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.negative_cache_duration_), _Internal::kHasBitsOffset + 2, 2, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::ThreatMatch_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::Duration_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::Duration_globals_},
    }},
    {{
    }},
  };
}


inline constexpr FindFullHashesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : matches_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FindFullHashesResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindFullHashesResponse, _impl_.matches_)>()
         }
        ,
        minimum_wait_duration_{nullptr},
        negative_cache_duration_{nullptr} {}

template <typename>
constexpr FindFullHashesResponse::FindFullHashesResponse(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FindFullHashesResponse::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FindFullHashesResponse(arena);
}
constexpr auto FindFullHashesResponse::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FindFullHashesResponse), alignof(FindFullHashesResponse));
}
constexpr auto FindFullHashesResponse::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FindFullHashesResponse::MergeImpl,
      Super_::GetNewImpl<FindFullHashesResponse>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FindFullHashesResponse::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_._cached_size_),
      "mozilla.safebrowsing.FindFullHashesResponse",
  };
}
struct FindFullHashesResponseGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FindFullHashesResponseGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FindFullHashesResponse>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FindFullHashesResponse>(
                GetClassData())) {}
  ~FindFullHashesResponseGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FindFullHashesResponse _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FindFullHashesResponse>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FindFullHashesResponseGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FindFullHashesResponseGlobalsTypeInternal FindFullHashesResponse_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
class FetchThreatListUpdatesResponse::_Internal {
 public:
  using HasBits = decltype(::std::declval<FetchThreatListUpdatesResponse>()._impl_._has_bits_);
  static constexpr ::int32_t kHasBitsOffset =
      8 * PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse, _impl_._has_bits_);

  static constexpr FetchThreatListUpdatesResponse::ParseTableT_ GenerateParseTable(
      const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL class_data);
  static constexpr auto GenerateClassData();

  static void* PROTOBUF_NONNULL PlacementNew(const void* PROTOBUF_NONNULL,
                                      void* PROTOBUF_NONNULL mem,
                                      ::google::protobuf::Arena* PROTOBUF_NULLABLE arena);
  static constexpr auto NewImpl();
};

constexpr FetchThreatListUpdatesResponse::ParseTableT_ FetchThreatListUpdatesResponse::_Internal::GenerateParseTable(const ::_pbi::ClassData* class_data) {
  return ParseTableT_{
    {
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse, _impl_._has_bits_),
      0, 
      2, 8,  
      offsetof(ParseTableT_, field_lookup_table),
      4294967292,  
      offsetof(ParseTableT_, field_entries),
      2,  
      2,  
      offsetof(ParseTableT_, aux_entries),
      class_data,
      nullptr,  
      ::_pbi::TcParser::MpUnknownFields,  
    }, {{
      
      {::_pbi::TcParser::FastMcS1,
       {18, 1, 1,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse, _impl_.minimum_wait_duration_)}},
      
      {::_pbi::TcParser::FastMcR1,
       {10, 0, 0,
        PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse, _impl_.list_update_responses_)}},
    }}, {{
      65535, 65535
    }}, {{
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse, _impl_.list_update_responses_), _Internal::kHasBitsOffset + 0, 0, (0 | ::_fl::kFcRepeated | ::_fl::kMessage | ::_fl::kTvClassData)},
      
      {PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse, _impl_.minimum_wait_duration_), _Internal::kHasBitsOffset + 1, 1, (0 | ::_fl::kFcOptional | ::_fl::kMessage | ::_fl::kTvClassData)},
    }},
    {{
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse_globals_},
        {::_pbi::FieldAuxClassData(), &::mozilla::safebrowsing::Duration_globals_},
    }},
    {{
    }},
  };
}


inline constexpr FetchThreatListUpdatesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    ::_pbi::ConstantInitialized) noexcept
      : list_update_responses_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse, _impl_.list_update_responses_)>()
         }
        ,
        minimum_wait_duration_{nullptr} {}

template <typename>
constexpr FetchThreatListUpdatesResponse::FetchThreatListUpdatesResponse(::_pbi::ConstantInitialized,
                       const ::_pbi::ClassData* PROTOBUF_NONNULL class_data)
    : Super_(
#if defined(PROTOBUF_CUSTOM_VTABLE)
          class_data
#endif  
          ),
      _impl_(internal_visibility(), ::_pbi::ConstantInitialized()) {
}
inline void* PROTOBUF_NONNULL FetchThreatListUpdatesResponse::_Internal::PlacementNew(
    const void* PROTOBUF_NONNULL, void* PROTOBUF_NONNULL mem,
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena) {
  return ::new (mem) FetchThreatListUpdatesResponse(arena);
}
constexpr auto FetchThreatListUpdatesResponse::_Internal::NewImpl() {
  return ::google::protobuf::internal::MessageCreator::CopyInit(sizeof(FetchThreatListUpdatesResponse), alignof(FetchThreatListUpdatesResponse));
}
constexpr auto FetchThreatListUpdatesResponse::_Internal::GenerateClassData() {
  return ::google::protobuf::internal::ClassData{
      nullptr,  
      &FetchThreatListUpdatesResponse::MergeImpl,
      Super_::GetNewImpl<FetchThreatListUpdatesResponse>(),
#if defined(PROTOBUF_CUSTOM_VTABLE)
      &FetchThreatListUpdatesResponse::SharedDtor,
      &Clear, &ByteSizeLong, &_InternalSerialize,
#endif  
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse, _impl_._cached_size_),
      "mozilla.safebrowsing.FetchThreatListUpdatesResponse",
  };
}
struct FetchThreatListUpdatesResponseGlobalsTypeInternal : ::_pbi::MessageGlobalsBase {
  constexpr FetchThreatListUpdatesResponseGlobalsTypeInternal()
      : MessageGlobalsBase(
            ::_pbi::PrivateAccess::GenerateClassData<FetchThreatListUpdatesResponse>()),
        _default(::_pbi::ConstantInitialized{}, GetClassData()),
         _table(
            ::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesResponse>(
                GetClassData())) {}
  ~FetchThreatListUpdatesResponseGlobalsTypeInternal() {}
  union {
    alignas(::_pbi::kMaxMessageAlignment) FetchThreatListUpdatesResponse _default;
  };
  decltype(::_pbi::PrivateAccess::GenerateParseTable<FetchThreatListUpdatesResponse>(
      ::std::declval<const ::_pbi::ClassData*>())) _table;
};
static_assert(PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponseGlobalsTypeInternal, _default) ==
              ::_pbi::MessageGlobalsBase::OffsetToDefault());

PROTOBUF_ATTRIBUTE_NO_DESTROY PROTOBUF_CONSTINIT
    PROTOBUF_ATTRIBUTE_INIT_PRIORITY1 const FetchThreatListUpdatesResponseGlobalsTypeInternal FetchThreatListUpdatesResponse_globals_
        PROTOBUF_MESSAGE_GLOBALS_SECTION(.data.rel.ro);
}  
}  
namespace mozilla {
namespace safebrowsing {
PROTOBUF_CONSTINIT const uint32_t FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_internal_data_[] = {
    196608u, 0u, };
static const char FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_names[] = {
    "FULL_UPDATE"
    "PARTIAL_UPDATE"
    "RESPONSE_TYPE_UNSPECIFIED"
};

static const ::google::protobuf::internal::EnumEntry FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_entries[] = {
    {{&FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_names[0], 11}, 2},
    {{&FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_names[11], 14}, 1},
    {{&FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_names[25], 25}, 0},
};

static const int FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_entries_by_number[] = {
    2,  
    1,  
    0,  
};

[[nodiscard]] bool FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_Parse(::absl::string_view name,
                                  FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_entries, 3, name, &int_value);
  if (success) {
    *value = static_cast<FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_strings[3] = {};

[[nodiscard]] const ::std::string& FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_Name(FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_entries, FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_entries_by_number, 3,
      FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_entries,
                                  FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_entries_by_number,
                                  3, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : FetchThreatListUpdatesResponse_ListUpdateResponse_ResponseType_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t ThreatHit_ThreatSourceType_internal_data_[] = {
    327680u, 0u, };
static const char ThreatHit_ThreatSourceType_names[] = {
    "MATCHING_URL"
    "TAB_REDIRECT"
    "TAB_RESOURCE"
    "TAB_URL"
    "THREAT_SOURCE_TYPE_UNSPECIFIED"
};

static const ::google::protobuf::internal::EnumEntry ThreatHit_ThreatSourceType_entries[] = {
    {{&ThreatHit_ThreatSourceType_names[0], 12}, 1},
    {{&ThreatHit_ThreatSourceType_names[12], 12}, 3},
    {{&ThreatHit_ThreatSourceType_names[24], 12}, 4},
    {{&ThreatHit_ThreatSourceType_names[36], 7}, 2},
    {{&ThreatHit_ThreatSourceType_names[43], 30}, 0},
};

static const int ThreatHit_ThreatSourceType_entries_by_number[] = {
    4,  
    0,  
    3,  
    1,  
    2,  
};

[[nodiscard]] bool ThreatHit_ThreatSourceType_Parse(::absl::string_view name,
                                  ThreatHit_ThreatSourceType* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      ThreatHit_ThreatSourceType_entries, 5, name, &int_value);
  if (success) {
    *value = static_cast<ThreatHit_ThreatSourceType>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    ThreatHit_ThreatSourceType_strings[5] = {};

[[nodiscard]] const ::std::string& ThreatHit_ThreatSourceType_Name(ThreatHit_ThreatSourceType value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      ThreatHit_ThreatSourceType_entries, ThreatHit_ThreatSourceType_entries_by_number, 5,
      ThreatHit_ThreatSourceType_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(ThreatHit_ThreatSourceType_entries,
                                  ThreatHit_ThreatSourceType_entries_by_number,
                                  5, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : ThreatHit_ThreatSourceType_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t ChromeClientInfo_SafeBrowsingReportingPopulation_internal_data_[] = {
    262144u, 0u, };
static const char ChromeClientInfo_SafeBrowsingReportingPopulation_names[] = {
    "EXTENDED"
    "OPT_OUT"
    "SCOUT"
    "UNSPECIFIED"
};

static const ::google::protobuf::internal::EnumEntry ChromeClientInfo_SafeBrowsingReportingPopulation_entries[] = {
    {{&ChromeClientInfo_SafeBrowsingReportingPopulation_names[0], 8}, 2},
    {{&ChromeClientInfo_SafeBrowsingReportingPopulation_names[8], 7}, 1},
    {{&ChromeClientInfo_SafeBrowsingReportingPopulation_names[15], 5}, 3},
    {{&ChromeClientInfo_SafeBrowsingReportingPopulation_names[20], 11}, 0},
};

static const int ChromeClientInfo_SafeBrowsingReportingPopulation_entries_by_number[] = {
    3,  
    1,  
    0,  
    2,  
};

[[nodiscard]] bool ChromeClientInfo_SafeBrowsingReportingPopulation_Parse(::absl::string_view name,
                                  ChromeClientInfo_SafeBrowsingReportingPopulation* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      ChromeClientInfo_SafeBrowsingReportingPopulation_entries, 4, name, &int_value);
  if (success) {
    *value = static_cast<ChromeClientInfo_SafeBrowsingReportingPopulation>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    ChromeClientInfo_SafeBrowsingReportingPopulation_strings[4] = {};

[[nodiscard]] const ::std::string& ChromeClientInfo_SafeBrowsingReportingPopulation_Name(ChromeClientInfo_SafeBrowsingReportingPopulation value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      ChromeClientInfo_SafeBrowsingReportingPopulation_entries, ChromeClientInfo_SafeBrowsingReportingPopulation_entries_by_number, 4,
      ChromeClientInfo_SafeBrowsingReportingPopulation_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(ChromeClientInfo_SafeBrowsingReportingPopulation_entries,
                                  ChromeClientInfo_SafeBrowsingReportingPopulation_entries_by_number,
                                  4, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : ChromeClientInfo_SafeBrowsingReportingPopulation_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t ThreatType_internal_data_[] = {
    720896u, 32u, 4u, };
static const char ThreatType_names[] = {
    "API_ABUSE"
    "CLIENT_INCIDENT"
    "CSD_DOWNLOAD_WHITELIST"
    "CSD_WHITELIST"
    "MALICIOUS_BINARY"
    "MALWARE_THREAT"
    "POTENTIALLY_HARMFUL_APPLICATION"
    "SOCIAL_ENGINEERING"
    "SOCIAL_ENGINEERING_PUBLIC"
    "SUBRESOURCE_FILTER"
    "THREAT_TYPE_UNSPECIFIED"
    "UNWANTED_SOFTWARE"
};

static const ::google::protobuf::internal::EnumEntry ThreatType_entries[] = {
    {{&ThreatType_names[0], 9}, 6},
    {{&ThreatType_names[9], 15}, 10},
    {{&ThreatType_names[24], 22}, 9},
    {{&ThreatType_names[46], 13}, 8},
    {{&ThreatType_names[59], 16}, 7},
    {{&ThreatType_names[75], 14}, 1},
    {{&ThreatType_names[89], 31}, 4},
    {{&ThreatType_names[120], 18}, 5},
    {{&ThreatType_names[138], 25}, 2},
    {{&ThreatType_names[163], 18}, 13},
    {{&ThreatType_names[181], 23}, 0},
    {{&ThreatType_names[204], 17}, 3},
};

static const int ThreatType_entries_by_number[] = {
    10,  
    5,  
    8,  
    11,  
    6,  
    7,  
    0,  
    4,  
    3,  
    2,  
    1,  
    9,  
};

[[nodiscard]] bool ThreatType_Parse(::absl::string_view name,
                                  ThreatType* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      ThreatType_entries, 12, name, &int_value);
  if (success) {
    *value = static_cast<ThreatType>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    ThreatType_strings[12] = {};

[[nodiscard]] const ::std::string& ThreatType_Name(ThreatType value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      ThreatType_entries, ThreatType_entries_by_number, 12,
      ThreatType_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(ThreatType_entries,
                                  ThreatType_entries_by_number,
                                  12, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : ThreatType_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t PlatformType_internal_data_[] = {
    589824u, 0u, };
static const char PlatformType_names[] = {
    "ALL_PLATFORMS"
    "ANDROID_PLATFORM"
    "ANY_PLATFORM"
    "CHROME_PLATFORM"
    "IOS_PLATFORM"
    "LINUX_PLATFORM"
    "OSX_PLATFORM"
    "PLATFORM_TYPE_UNSPECIFIED"
    "WINDOWS_PLATFORM"
};

static const ::google::protobuf::internal::EnumEntry PlatformType_entries[] = {
    {{&PlatformType_names[0], 13}, 7},
    {{&PlatformType_names[13], 16}, 3},
    {{&PlatformType_names[29], 12}, 6},
    {{&PlatformType_names[41], 15}, 8},
    {{&PlatformType_names[56], 12}, 5},
    {{&PlatformType_names[68], 14}, 2},
    {{&PlatformType_names[82], 12}, 4},
    {{&PlatformType_names[94], 25}, 0},
    {{&PlatformType_names[119], 16}, 1},
};

static const int PlatformType_entries_by_number[] = {
    7,  
    8,  
    5,  
    1,  
    6,  
    4,  
    2,  
    0,  
    3,  
};

[[nodiscard]] bool PlatformType_Parse(::absl::string_view name,
                                  PlatformType* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      PlatformType_entries, 9, name, &int_value);
  if (success) {
    *value = static_cast<PlatformType>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    PlatformType_strings[9] = {};

[[nodiscard]] const ::std::string& PlatformType_Name(PlatformType value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      PlatformType_entries, PlatformType_entries_by_number, 9,
      PlatformType_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(PlatformType_entries,
                                  PlatformType_entries_by_number,
                                  9, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : PlatformType_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t CompressionType_internal_data_[] = {
    196608u, 0u, };
static const char CompressionType_names[] = {
    "COMPRESSION_TYPE_UNSPECIFIED"
    "RAW"
    "RICE"
};

static const ::google::protobuf::internal::EnumEntry CompressionType_entries[] = {
    {{&CompressionType_names[0], 28}, 0},
    {{&CompressionType_names[28], 3}, 1},
    {{&CompressionType_names[31], 4}, 2},
};

static const int CompressionType_entries_by_number[] = {
    0,  
    1,  
    2,  
};

[[nodiscard]] bool CompressionType_Parse(::absl::string_view name,
                                  CompressionType* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      CompressionType_entries, 3, name, &int_value);
  if (success) {
    *value = static_cast<CompressionType>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    CompressionType_strings[3] = {};

[[nodiscard]] const ::std::string& CompressionType_Name(CompressionType value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      CompressionType_entries, CompressionType_entries_by_number, 3,
      CompressionType_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(CompressionType_entries,
                                  CompressionType_entries_by_number,
                                  3, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : CompressionType_strings[idx].get();
}
PROTOBUF_CONSTINIT const uint32_t ThreatEntryType_internal_data_[] = {
    458752u, 0u, };
static const char ThreatEntryType_names[] = {
    "CERT"
    "CHROME_EXTENSION"
    "EXECUTABLE"
    "FILENAME"
    "IP_RANGE"
    "THREAT_ENTRY_TYPE_UNSPECIFIED"
    "URL"
};

static const ::google::protobuf::internal::EnumEntry ThreatEntryType_entries[] = {
    {{&ThreatEntryType_names[0], 4}, 6},
    {{&ThreatEntryType_names[4], 16}, 4},
    {{&ThreatEntryType_names[20], 10}, 2},
    {{&ThreatEntryType_names[30], 8}, 5},
    {{&ThreatEntryType_names[38], 8}, 3},
    {{&ThreatEntryType_names[46], 29}, 0},
    {{&ThreatEntryType_names[75], 3}, 1},
};

static const int ThreatEntryType_entries_by_number[] = {
    5,  
    6,  
    2,  
    4,  
    1,  
    3,  
    0,  
};

[[nodiscard]] bool ThreatEntryType_Parse(::absl::string_view name,
                                  ThreatEntryType* PROTOBUF_NONNULL value) {
  int int_value;
  bool success = ::google::protobuf::internal::LookUpEnumValue(
      ThreatEntryType_entries, 7, name, &int_value);
  if (success) {
    *value = static_cast<ThreatEntryType>(int_value);
  }
  return success;
}
static ::google::protobuf::internal::ExplicitlyConstructed<::std::string>
    ThreatEntryType_strings[7] = {};

[[nodiscard]] const ::std::string& ThreatEntryType_Name(ThreatEntryType value) {
  static const bool kDummy = ::google::protobuf::internal::InitializeEnumStrings(
      ThreatEntryType_entries, ThreatEntryType_entries_by_number, 7,
      ThreatEntryType_strings);
  (void)kDummy;

  int idx = ::google::protobuf::internal::LookUpEnumName(ThreatEntryType_entries,
                                  ThreatEntryType_entries_by_number,
                                  7, value);
  return idx == -1 ? ::google::protobuf::internal::GetEmptyString() : ThreatEntryType_strings[idx].get();
}


ThreatInfo::ThreatInfo(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatInfo_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatInfo& from_msg)
      : _has_bits_{from._has_bits_},
        threat_types_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::ThreatInfo,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_types_)>()
          , arena, from.threat_types_
        }
        ,
        platform_types_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::ThreatInfo,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.platform_types_)>()
          , arena, from.platform_types_
        }
        ,
        threat_entries_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::ThreatInfo,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_entries_)>()
          , arena, from.threat_entries_
        }
        ,
        threat_entry_types_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::ThreatInfo,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_entry_types_)>()
          , arena, from.threat_entry_types_
        }
     {}

ThreatInfo::ThreatInfo(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatInfo& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatInfo_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatInfo& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE ThreatInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : threat_types_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_types_)>()
         }
        ,
        platform_types_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.platform_types_)>()
         }
        ,
        threat_entries_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_entries_)>()
         }
        ,
        threat_entry_types_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatInfo,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatInfo, _impl_.threat_entry_types_)>()
         }
     {}

inline void ThreatInfo::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
ThreatInfo::~ThreatInfo() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatInfo::SharedDtor(
    MessageLite& self) {
  ThreatInfo& this_ = static_cast<ThreatInfo&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatInfo::GetClassData() const {
  return &ThreatInfo_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatInfo::Clear(MessageLite& base) {
  ThreatInfo& this_ = static_cast<ThreatInfo&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.threat_types_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.platform_types_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.threat_entries_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.threat_entry_types_.Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatInfo::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatInfo::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatInfo& this_ = static_cast<const ThreatInfo&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (int v : this_._internal_threat_types()) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteEnumToArray(1, v, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      for (int v : this_._internal_platform_types()) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteEnumToArray(2, v, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      for (const auto& sub : this_._impl_.threat_entries_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      for (int v : this_._internal_threat_entry_types()) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteEnumToArray(4, v, target);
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
::uint8_t* PROTOBUF_NULLABLE ThreatInfo::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatInfo::ByteSizeLong(const MessageLite& base) {
  const ThreatInfo& this_ = static_cast<const ThreatInfo&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      ::size_t data_size =
          ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_types());
      ::size_t tag_size = ::size_t{1} *
          ::_pbi::FromIntSize(this_._internal_threat_types_size());
      total_size += data_size + tag_size;
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ::size_t data_size =
          ::_pbi::WireFormatLite::EnumSize(this_._internal_platform_types());
      ::size_t tag_size = ::size_t{1} *
          ::_pbi::FromIntSize(this_._internal_platform_types_size());
      total_size += data_size + tag_size;
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += 1UL * this_._internal_threat_entries_size();
      for (const auto& msg : this_._internal_threat_entries()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      ::size_t data_size =
          ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_entry_types());
      ::size_t tag_size = ::size_t{1} *
          ::_pbi::FromIntSize(this_._internal_threat_entry_types_size());
      total_size += data_size + tag_size;
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatInfo::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatInfo::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatInfo& this_ = static_cast<ThreatInfo&>(to_msg);
  auto& from = static_cast<const ThreatInfo&>(from_msg);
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
      this_._internal_mutable_threat_types()->MergeFrom(from._internal_threat_types());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_mutable_platform_types()->MergeFrom(from._internal_platform_types());
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._internal_mutable_threat_entries()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_threat_entries());
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._internal_mutable_threat_entry_types()->MergeFrom(from._internal_threat_entry_types());
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatInfo::CopyFrom(const ThreatInfo& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatInfo::InternalSwap(ThreatInfo* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.threat_types_.InternalSwap(&other->_impl_.threat_types_);
  _impl_.platform_types_.InternalSwap(&other->_impl_.platform_types_);
  _impl_.threat_entries_.InternalSwap(&other->_impl_.threat_entries_);
  _impl_.threat_entry_types_.InternalSwap(&other->_impl_.threat_entry_types_);
}



ThreatMatch::ThreatMatch(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatMatch_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatMatch::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatMatch& from_msg)
      : _has_bits_{from._has_bits_} {}

ThreatMatch::ThreatMatch(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatMatch& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatMatch_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatMatch& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.threat_ = (CheckHasBit(cached_has_bits, 0x00000001U))
                 ? Super_::CopyConstruct(arena, *from._impl_.threat_)
                 : nullptr;
  _impl_.threat_entry_metadata_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.threat_entry_metadata_)
                 : nullptr;
  _impl_.cache_duration_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.cache_duration_)
                 : nullptr;
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, threat_type_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, threat_type_),
           offsetof(Impl_, threat_entry_type_) -
               offsetof(Impl_, threat_type_) +
               sizeof(Impl_::threat_entry_type_));

  
}
PROTOBUF_NDEBUG_INLINE ThreatMatch::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
     {}

inline void ThreatMatch::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, threat_),
           0,
           offsetof(Impl_, threat_entry_type_) -
               offsetof(Impl_, threat_) +
               sizeof(Impl_::threat_entry_type_));
}
ThreatMatch::~ThreatMatch() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatMatch::SharedDtor(
    MessageLite& self) {
  ThreatMatch& this_ = static_cast<ThreatMatch&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.threat_;
  delete this_._impl_.threat_entry_metadata_;
  delete this_._impl_.cache_duration_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatMatch::GetClassData() const {
  return &ThreatMatch_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatMatch::Clear(MessageLite& base) {
  ThreatMatch& this_ = static_cast<ThreatMatch&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x00000007U)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      ABSL_DCHECK(this_._impl_.threat_ != nullptr);
      this_._impl_.threat_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.threat_entry_metadata_ != nullptr);
      this_._impl_.threat_entry_metadata_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.cache_duration_ != nullptr);
      this_._impl_.cache_duration_->Clear();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x00000038U)) {
    ::memset(&this_._impl_.threat_type_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.threat_entry_type_) -
                 reinterpret_cast<char*>(&this_._impl_.threat_type_)) +
                 sizeof(_impl_.threat_entry_type_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatMatch::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatMatch::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatMatch& this_ = static_cast<const ThreatMatch&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          1, this_._internal_threat_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          2, this_._internal_platform_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      {
        auto* sub = this_._impl_.threat_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.threat_entry_metadata_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            4, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.cache_duration_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            5, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          6, this_._internal_threat_entry_type(), target);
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
::uint8_t* PROTOBUF_NULLABLE ThreatMatch::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatMatch::ByteSizeLong(const MessageLite& base) {
  const ThreatMatch& this_ = static_cast<const ThreatMatch&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.threat_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.threat_entry_metadata_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.cache_duration_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_platform_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_entry_type());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatMatch::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatMatch::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatMatch& this_ = static_cast<ThreatMatch&>(to_msg);
  auto& from = static_cast<const ThreatMatch&>(from_msg);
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
      ABSL_DCHECK(from._impl_.threat_ != nullptr);
      {
        auto*& sub = this_._impl_.threat_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.threat_);
        } else {
          sub->MergeFrom(*from._impl_.threat_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.threat_entry_metadata_ != nullptr);
      {
        auto*& sub = this_._impl_.threat_entry_metadata_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.threat_entry_metadata_);
        } else {
          sub->MergeFrom(*from._impl_.threat_entry_metadata_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.cache_duration_ != nullptr);
      {
        auto*& sub = this_._impl_.cache_duration_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.cache_duration_);
        } else {
          sub->MergeFrom(*from._impl_.cache_duration_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.threat_type_ = from._impl_.threat_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      this_._impl_.platform_type_ = from._impl_.platform_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      this_._impl_.threat_entry_type_ = from._impl_.threat_entry_type_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatMatch::CopyFrom(const ThreatMatch& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatMatch::InternalSwap(ThreatMatch* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_entry_type_)
      + sizeof(ThreatMatch::_impl_.threat_entry_type_)
      - PROTOBUF_FIELD_OFFSET(ThreatMatch, _impl_.threat_)>(
          reinterpret_cast<char*>(&_impl_.threat_),
          reinterpret_cast<char*>(&other->_impl_.threat_));
}



FindThreatMatchesRequest::FindThreatMatchesRequest(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindThreatMatchesRequest_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FindThreatMatchesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FindThreatMatchesRequest& from_msg)
      : _has_bits_{from._has_bits_} {}

FindThreatMatchesRequest::FindThreatMatchesRequest(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FindThreatMatchesRequest& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindThreatMatchesRequest_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FindThreatMatchesRequest& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.client_ = (CheckHasBit(cached_has_bits, 0x00000001U))
                 ? Super_::CopyConstruct(arena, *from._impl_.client_)
                 : nullptr;
  _impl_.threat_info_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.threat_info_)
                 : nullptr;

  
}
PROTOBUF_NDEBUG_INLINE FindThreatMatchesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
     {}

inline void FindThreatMatchesRequest::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, client_),
           0,
           offsetof(Impl_, threat_info_) -
               offsetof(Impl_, client_) +
               sizeof(Impl_::threat_info_));
}
FindThreatMatchesRequest::~FindThreatMatchesRequest() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FindThreatMatchesRequest::SharedDtor(
    MessageLite& self) {
  FindThreatMatchesRequest& this_ = static_cast<FindThreatMatchesRequest&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.client_;
  delete this_._impl_.threat_info_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FindThreatMatchesRequest::GetClassData() const {
  return &FindThreatMatchesRequest_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FindThreatMatchesRequest::Clear(MessageLite& base) {
  FindThreatMatchesRequest& this_ = static_cast<FindThreatMatchesRequest&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      ABSL_DCHECK(this_._impl_.client_ != nullptr);
      this_._impl_.client_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.threat_info_ != nullptr);
      this_._impl_.threat_info_->Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FindThreatMatchesRequest::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FindThreatMatchesRequest::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FindThreatMatchesRequest& this_ = static_cast<const FindThreatMatchesRequest&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      {
        auto* sub = this_._impl_.client_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            1, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.threat_info_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            2, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE FindThreatMatchesRequest::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FindThreatMatchesRequest::ByteSizeLong(const MessageLite& base) {
  const FindThreatMatchesRequest& this_ = static_cast<const FindThreatMatchesRequest&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.client_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.threat_info_);
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FindThreatMatchesRequest::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FindThreatMatchesRequest::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FindThreatMatchesRequest& this_ = static_cast<FindThreatMatchesRequest&>(to_msg);
  auto& from = static_cast<const FindThreatMatchesRequest&>(from_msg);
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
      ABSL_DCHECK(from._impl_.client_ != nullptr);
      {
        auto*& sub = this_._impl_.client_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.client_);
        } else {
          sub->MergeFrom(*from._impl_.client_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.threat_info_ != nullptr);
      {
        auto*& sub = this_._impl_.threat_info_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.threat_info_);
        } else {
          sub->MergeFrom(*from._impl_.threat_info_);
        }
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FindThreatMatchesRequest::CopyFrom(const FindThreatMatchesRequest& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FindThreatMatchesRequest::InternalSwap(FindThreatMatchesRequest* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_.threat_info_)
      + sizeof(FindThreatMatchesRequest::_impl_.threat_info_)
      - PROTOBUF_FIELD_OFFSET(FindThreatMatchesRequest, _impl_.client_)>(
          reinterpret_cast<char*>(&_impl_.client_),
          reinterpret_cast<char*>(&other->_impl_.client_));
}



FindThreatMatchesResponse::FindThreatMatchesResponse(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindThreatMatchesResponse_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FindThreatMatchesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FindThreatMatchesResponse& from_msg)
      : _has_bits_{from._has_bits_},
        matches_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FindThreatMatchesResponse,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindThreatMatchesResponse, _impl_.matches_)>()
          , arena, from.matches_
        }
     {}

FindThreatMatchesResponse::FindThreatMatchesResponse(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FindThreatMatchesResponse& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindThreatMatchesResponse_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FindThreatMatchesResponse& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE FindThreatMatchesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : matches_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FindThreatMatchesResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindThreatMatchesResponse, _impl_.matches_)>()
         }
     {}

inline void FindThreatMatchesResponse::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
FindThreatMatchesResponse::~FindThreatMatchesResponse() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FindThreatMatchesResponse::SharedDtor(
    MessageLite& self) {
  FindThreatMatchesResponse& this_ = static_cast<FindThreatMatchesResponse&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FindThreatMatchesResponse::GetClassData() const {
  return &FindThreatMatchesResponse_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FindThreatMatchesResponse::Clear(MessageLite& base) {
  FindThreatMatchesResponse& this_ = static_cast<FindThreatMatchesResponse&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.matches_.Clear();
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FindThreatMatchesResponse::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FindThreatMatchesResponse::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FindThreatMatchesResponse& this_ = static_cast<const FindThreatMatchesResponse&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    for (const auto& sub : this_._impl_.matches_) {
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
::uint8_t* PROTOBUF_NULLABLE FindThreatMatchesResponse::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FindThreatMatchesResponse::ByteSizeLong(const MessageLite& base) {
  const FindThreatMatchesResponse& this_ = static_cast<const FindThreatMatchesResponse&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
   {
    
    cached_has_bits = this_._impl_._has_bits_[0];
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_matches_size();
      for (const auto& msg : this_._internal_matches()) {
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
::size_t FindThreatMatchesResponse::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FindThreatMatchesResponse::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FindThreatMatchesResponse& this_ = static_cast<FindThreatMatchesResponse&>(to_msg);
  auto& from = static_cast<const FindThreatMatchesResponse&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._internal_mutable_matches()->InternalMergeFromWithArena(
        ::google::protobuf::MessageLite::internal_visibility(), arena,
        from._internal_matches());
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FindThreatMatchesResponse::CopyFrom(const FindThreatMatchesResponse& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FindThreatMatchesResponse::InternalSwap(FindThreatMatchesResponse* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.matches_.InternalSwap(&other->_impl_.matches_);
}



FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& from_msg)
      : _has_bits_{from._has_bits_},
        supported_compressions_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.supported_compressions_)>()
          , arena, from.supported_compressions_
        }
        ,
        region_(arena, from.region_) {}

FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, max_update_entries_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, max_update_entries_),
           offsetof(Impl_, max_database_entries_) -
               offsetof(Impl_, max_update_entries_) +
               sizeof(Impl_::max_database_entries_));

  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : supported_compressions_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.supported_compressions_)>()
         }
        ,
        region_(arena) {}

inline void FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, max_update_entries_),
           0,
           offsetof(Impl_, max_database_entries_) -
               offsetof(Impl_, max_update_entries_) +
               sizeof(Impl_::max_database_entries_));
}
FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::~FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::SharedDtor(
    MessageLite& self) {
  FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& this_ = static_cast<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.region_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::GetClassData() const {
  return &FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::Clear(MessageLite& base) {
  FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& this_ = static_cast<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x00000003U)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.supported_compressions_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.region_.ClearNonDefaultToEmpty();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x0000000cU)) {
    ::memset(&this_._impl_.max_update_entries_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.max_database_entries_) -
                 reinterpret_cast<char*>(&this_._impl_.max_update_entries_)) +
                 sizeof(_impl_.max_database_entries_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& this_ = static_cast<const FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt32ToArrayWithField<1>(
              stream, this_._internal_max_update_entries(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt32ToArrayWithField<2>(
              stream, this_._internal_max_database_entries(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      const ::std::string& _s = this_._internal_region();
      target = stream->WriteStringMaybeAliased(3, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (int v : this_._internal_supported_compressions()) {
        target = stream->EnsureSpace(target);
        target = ::_pbi::WireFormatLite::WriteEnumToArray(4, v, target);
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
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::ByteSizeLong(const MessageLite& base) {
  const FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& this_ = static_cast<const FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      ::size_t data_size =
          ::_pbi::WireFormatLite::EnumSize(this_._internal_supported_compressions());
      ::size_t tag_size = ::size_t{1} *
          ::_pbi::FromIntSize(this_._internal_supported_compressions_size());
      total_size += data_size + tag_size;
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_region());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += ::_pbi::WireFormatLite::Int32SizePlusOne(
          this_._internal_max_update_entries());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size += ::_pbi::WireFormatLite::Int32SizePlusOne(
          this_._internal_max_database_entries());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& this_ = static_cast<FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints&>(to_msg);
  auto& from = static_cast<const FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_mutable_supported_compressions()->MergeFrom(from._internal_supported_compressions());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_set_region(from._internal_region());
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.max_update_entries_ = from._impl_.max_update_entries_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.max_database_entries_ = from._impl_.max_database_entries_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::CopyFrom(const FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::InternalSwap(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.supported_compressions_.InternalSwap(&other->_impl_.supported_compressions_);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.region_, &other->_impl_.region_, arena);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.max_database_entries_)
      + sizeof(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints::_impl_.max_database_entries_)
      - PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest_Constraints, _impl_.max_update_entries_)>(
          reinterpret_cast<char*>(&_impl_.max_update_entries_),
          reinterpret_cast<char*>(&other->_impl_.max_update_entries_));
}



FetchThreatListUpdatesRequest_ListUpdateRequest::FetchThreatListUpdatesRequest_ListUpdateRequest(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesRequest_ListUpdateRequest_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesRequest_ListUpdateRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FetchThreatListUpdatesRequest_ListUpdateRequest& from_msg)
      : _has_bits_{from._has_bits_},
        state_(arena, from.state_) {}

FetchThreatListUpdatesRequest_ListUpdateRequest::FetchThreatListUpdatesRequest_ListUpdateRequest(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FetchThreatListUpdatesRequest_ListUpdateRequest& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesRequest_ListUpdateRequest_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FetchThreatListUpdatesRequest_ListUpdateRequest& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.constraints_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.constraints_)
                 : nullptr;
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, threat_type_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, threat_type_),
           offsetof(Impl_, threat_entry_type_) -
               offsetof(Impl_, threat_type_) +
               sizeof(Impl_::threat_entry_type_));

  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesRequest_ListUpdateRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : state_(arena) {}

inline void FetchThreatListUpdatesRequest_ListUpdateRequest::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, constraints_),
           0,
           offsetof(Impl_, threat_entry_type_) -
               offsetof(Impl_, constraints_) +
               sizeof(Impl_::threat_entry_type_));
}
FetchThreatListUpdatesRequest_ListUpdateRequest::~FetchThreatListUpdatesRequest_ListUpdateRequest() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FetchThreatListUpdatesRequest_ListUpdateRequest::SharedDtor(
    MessageLite& self) {
  FetchThreatListUpdatesRequest_ListUpdateRequest& this_ = static_cast<FetchThreatListUpdatesRequest_ListUpdateRequest&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.state_.Destroy();
  delete this_._impl_.constraints_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FetchThreatListUpdatesRequest_ListUpdateRequest::GetClassData() const {
  return &FetchThreatListUpdatesRequest_ListUpdateRequest_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FetchThreatListUpdatesRequest_ListUpdateRequest::Clear(MessageLite& base) {
  FetchThreatListUpdatesRequest_ListUpdateRequest& this_ = static_cast<FetchThreatListUpdatesRequest_ListUpdateRequest&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x00000003U)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.state_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.constraints_ != nullptr);
      this_._impl_.constraints_->Clear();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x0000001cU)) {
    ::memset(&this_._impl_.threat_type_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.threat_entry_type_) -
                 reinterpret_cast<char*>(&this_._impl_.threat_type_)) +
                 sizeof(_impl_.threat_entry_type_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FetchThreatListUpdatesRequest_ListUpdateRequest::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesRequest_ListUpdateRequest::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FetchThreatListUpdatesRequest_ListUpdateRequest& this_ = static_cast<const FetchThreatListUpdatesRequest_ListUpdateRequest&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          1, this_._internal_threat_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          2, this_._internal_platform_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_state();
      target = stream->WriteBytesMaybeAliased(3, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.constraints_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            4, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          5, this_._internal_threat_entry_type(), target);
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
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesRequest_ListUpdateRequest::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FetchThreatListUpdatesRequest_ListUpdateRequest::ByteSizeLong(const MessageLite& base) {
  const FetchThreatListUpdatesRequest_ListUpdateRequest& this_ = static_cast<const FetchThreatListUpdatesRequest_ListUpdateRequest&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_state());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.constraints_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_platform_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_entry_type());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FetchThreatListUpdatesRequest_ListUpdateRequest::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FetchThreatListUpdatesRequest_ListUpdateRequest::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FetchThreatListUpdatesRequest_ListUpdateRequest& this_ = static_cast<FetchThreatListUpdatesRequest_ListUpdateRequest&>(to_msg);
  auto& from = static_cast<const FetchThreatListUpdatesRequest_ListUpdateRequest&>(from_msg);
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
      this_._internal_set_state(from._internal_state());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.constraints_ != nullptr);
      {
        auto*& sub = this_._impl_.constraints_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.constraints_);
        } else {
          sub->MergeFrom(*from._impl_.constraints_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.threat_type_ = from._impl_.threat_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.platform_type_ = from._impl_.platform_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      this_._impl_.threat_entry_type_ = from._impl_.threat_entry_type_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FetchThreatListUpdatesRequest_ListUpdateRequest::CopyFrom(const FetchThreatListUpdatesRequest_ListUpdateRequest& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FetchThreatListUpdatesRequest_ListUpdateRequest::InternalSwap(FetchThreatListUpdatesRequest_ListUpdateRequest* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.state_, &other->_impl_.state_, arena);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.threat_entry_type_)
      + sizeof(FetchThreatListUpdatesRequest_ListUpdateRequest::_impl_.threat_entry_type_)
      - PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest_ListUpdateRequest, _impl_.constraints_)>(
          reinterpret_cast<char*>(&_impl_.constraints_),
          reinterpret_cast<char*>(&other->_impl_.constraints_));
}



FetchThreatListUpdatesRequest::FetchThreatListUpdatesRequest(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesRequest_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FetchThreatListUpdatesRequest& from_msg)
      : _has_bits_{from._has_bits_},
        list_update_requests_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FetchThreatListUpdatesRequest,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesRequest, _impl_.list_update_requests_)>()
          , arena, from.list_update_requests_
        }
     {}

FetchThreatListUpdatesRequest::FetchThreatListUpdatesRequest(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FetchThreatListUpdatesRequest& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesRequest_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FetchThreatListUpdatesRequest& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.client_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.client_)
                 : nullptr;
  _impl_.chrome_client_info_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.chrome_client_info_)
                 : nullptr;

  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : list_update_requests_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesRequest,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesRequest, _impl_.list_update_requests_)>()
         }
     {}

inline void FetchThreatListUpdatesRequest::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, client_),
           0,
           offsetof(Impl_, chrome_client_info_) -
               offsetof(Impl_, client_) +
               sizeof(Impl_::chrome_client_info_));
}
FetchThreatListUpdatesRequest::~FetchThreatListUpdatesRequest() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FetchThreatListUpdatesRequest::SharedDtor(
    MessageLite& self) {
  FetchThreatListUpdatesRequest& this_ = static_cast<FetchThreatListUpdatesRequest&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.client_;
  delete this_._impl_.chrome_client_info_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FetchThreatListUpdatesRequest::GetClassData() const {
  return &FetchThreatListUpdatesRequest_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FetchThreatListUpdatesRequest::Clear(MessageLite& base) {
  FetchThreatListUpdatesRequest& this_ = static_cast<FetchThreatListUpdatesRequest&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.list_update_requests_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.client_ != nullptr);
      this_._impl_.client_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.chrome_client_info_ != nullptr);
      this_._impl_.chrome_client_info_->Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FetchThreatListUpdatesRequest::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesRequest::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FetchThreatListUpdatesRequest& this_ = static_cast<const FetchThreatListUpdatesRequest&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.client_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            1, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.list_update_requests_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.chrome_client_info_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            4, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesRequest::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FetchThreatListUpdatesRequest::ByteSizeLong(const MessageLite& base) {
  const FetchThreatListUpdatesRequest& this_ = static_cast<const FetchThreatListUpdatesRequest&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_list_update_requests_size();
      for (const auto& msg : this_._internal_list_update_requests()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.client_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.chrome_client_info_);
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FetchThreatListUpdatesRequest::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FetchThreatListUpdatesRequest::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FetchThreatListUpdatesRequest& this_ = static_cast<FetchThreatListUpdatesRequest&>(to_msg);
  auto& from = static_cast<const FetchThreatListUpdatesRequest&>(from_msg);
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
      this_._internal_mutable_list_update_requests()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_list_update_requests());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.client_ != nullptr);
      {
        auto*& sub = this_._impl_.client_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.client_);
        } else {
          sub->MergeFrom(*from._impl_.client_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.chrome_client_info_ != nullptr);
      {
        auto*& sub = this_._impl_.chrome_client_info_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.chrome_client_info_);
        } else {
          sub->MergeFrom(*from._impl_.chrome_client_info_);
        }
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FetchThreatListUpdatesRequest::CopyFrom(const FetchThreatListUpdatesRequest& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FetchThreatListUpdatesRequest::InternalSwap(FetchThreatListUpdatesRequest* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.list_update_requests_.InternalSwap(&other->_impl_.list_update_requests_);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.chrome_client_info_)
      + sizeof(FetchThreatListUpdatesRequest::_impl_.chrome_client_info_)
      - PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesRequest, _impl_.client_)>(
          reinterpret_cast<char*>(&_impl_.client_),
          reinterpret_cast<char*>(&other->_impl_.client_));
}



FetchThreatListUpdatesResponse_ListUpdateResponse::FetchThreatListUpdatesResponse_ListUpdateResponse(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesResponse_ListUpdateResponse_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesResponse_ListUpdateResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse& from_msg)
      : _has_bits_{from._has_bits_},
        additions_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.additions_)>()
          , arena, from.additions_
        }
        ,
        removals_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.removals_)>()
          , arena, from.removals_
        }
        ,
        new_client_state_(arena, from.new_client_state_) {}

FetchThreatListUpdatesResponse_ListUpdateResponse::FetchThreatListUpdatesResponse_ListUpdateResponse(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FetchThreatListUpdatesResponse_ListUpdateResponse& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesResponse_ListUpdateResponse_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FetchThreatListUpdatesResponse_ListUpdateResponse& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.checksum_ = (CheckHasBit(cached_has_bits, 0x00000008U))
                 ? Super_::CopyConstruct(arena, *from._impl_.checksum_)
                 : nullptr;
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, threat_type_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, threat_type_),
           offsetof(Impl_, response_type_) -
               offsetof(Impl_, threat_type_) +
               sizeof(Impl_::response_type_));

  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesResponse_ListUpdateResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : additions_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.additions_)>()
         }
        ,
        removals_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.removals_)>()
         }
        ,
        new_client_state_(arena) {}

inline void FetchThreatListUpdatesResponse_ListUpdateResponse::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, checksum_),
           0,
           offsetof(Impl_, response_type_) -
               offsetof(Impl_, checksum_) +
               sizeof(Impl_::response_type_));
}
FetchThreatListUpdatesResponse_ListUpdateResponse::~FetchThreatListUpdatesResponse_ListUpdateResponse() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FetchThreatListUpdatesResponse_ListUpdateResponse::SharedDtor(
    MessageLite& self) {
  FetchThreatListUpdatesResponse_ListUpdateResponse& this_ = static_cast<FetchThreatListUpdatesResponse_ListUpdateResponse&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.new_client_state_.Destroy();
  delete this_._impl_.checksum_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FetchThreatListUpdatesResponse_ListUpdateResponse::GetClassData() const {
  return &FetchThreatListUpdatesResponse_ListUpdateResponse_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FetchThreatListUpdatesResponse_ListUpdateResponse::Clear(MessageLite& base) {
  FetchThreatListUpdatesResponse_ListUpdateResponse& this_ = static_cast<FetchThreatListUpdatesResponse_ListUpdateResponse&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x0000000fU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.additions_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.removals_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.new_client_state_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      ABSL_DCHECK(this_._impl_.checksum_ != nullptr);
      this_._impl_.checksum_->Clear();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x000000f0U)) {
    ::memset(&this_._impl_.threat_type_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.response_type_) -
                 reinterpret_cast<char*>(&this_._impl_.threat_type_)) +
                 sizeof(_impl_.response_type_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FetchThreatListUpdatesResponse_ListUpdateResponse::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesResponse_ListUpdateResponse::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FetchThreatListUpdatesResponse_ListUpdateResponse& this_ = static_cast<const FetchThreatListUpdatesResponse_ListUpdateResponse&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          1, this_._internal_threat_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          2, this_._internal_threat_entry_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000040U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          3, this_._internal_platform_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000080U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          4, this_._internal_response_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.additions_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            5, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      for (const auto& sub : this_._impl_.removals_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            6, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      const ::std::string& _s = this_._internal_new_client_state();
      target = stream->WriteBytesMaybeAliased(7, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      {
        auto* sub = this_._impl_.checksum_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            8, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesResponse_ListUpdateResponse::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FetchThreatListUpdatesResponse_ListUpdateResponse::ByteSizeLong(const MessageLite& base) {
  const FetchThreatListUpdatesResponse_ListUpdateResponse& this_ = static_cast<const FetchThreatListUpdatesResponse_ListUpdateResponse&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_additions_size();
      for (const auto& msg : this_._internal_additions()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1UL * this_._internal_removals_size();
      for (const auto& msg : this_._internal_removals()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_new_client_state());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.checksum_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_entry_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000040U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_platform_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000080U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_response_type());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FetchThreatListUpdatesResponse_ListUpdateResponse::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FetchThreatListUpdatesResponse_ListUpdateResponse::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FetchThreatListUpdatesResponse_ListUpdateResponse& this_ = static_cast<FetchThreatListUpdatesResponse_ListUpdateResponse&>(to_msg);
  auto& from = static_cast<const FetchThreatListUpdatesResponse_ListUpdateResponse&>(from_msg);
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
      this_._internal_mutable_additions()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_additions());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_mutable_removals()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_removals());
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._internal_set_new_client_state(from._internal_new_client_state());
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      ABSL_DCHECK(from._impl_.checksum_ != nullptr);
      {
        auto*& sub = this_._impl_.checksum_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.checksum_);
        } else {
          sub->MergeFrom(*from._impl_.checksum_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      this_._impl_.threat_type_ = from._impl_.threat_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      this_._impl_.threat_entry_type_ = from._impl_.threat_entry_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000040U)) {
      this_._impl_.platform_type_ = from._impl_.platform_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000080U)) {
      this_._impl_.response_type_ = from._impl_.response_type_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FetchThreatListUpdatesResponse_ListUpdateResponse::CopyFrom(const FetchThreatListUpdatesResponse_ListUpdateResponse& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FetchThreatListUpdatesResponse_ListUpdateResponse::InternalSwap(FetchThreatListUpdatesResponse_ListUpdateResponse* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.additions_.InternalSwap(&other->_impl_.additions_);
  _impl_.removals_.InternalSwap(&other->_impl_.removals_);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.new_client_state_, &other->_impl_.new_client_state_, arena);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.response_type_)
      + sizeof(FetchThreatListUpdatesResponse_ListUpdateResponse::_impl_.response_type_)
      - PROTOBUF_FIELD_OFFSET(FetchThreatListUpdatesResponse_ListUpdateResponse, _impl_.checksum_)>(
          reinterpret_cast<char*>(&_impl_.checksum_),
          reinterpret_cast<char*>(&other->_impl_.checksum_));
}



FetchThreatListUpdatesResponse::FetchThreatListUpdatesResponse(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesResponse_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FetchThreatListUpdatesResponse& from_msg)
      : _has_bits_{from._has_bits_},
        list_update_responses_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FetchThreatListUpdatesResponse,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse, _impl_.list_update_responses_)>()
          , arena, from.list_update_responses_
        }
     {}

FetchThreatListUpdatesResponse::FetchThreatListUpdatesResponse(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FetchThreatListUpdatesResponse& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FetchThreatListUpdatesResponse_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FetchThreatListUpdatesResponse& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.minimum_wait_duration_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.minimum_wait_duration_)
                 : nullptr;

  
}
PROTOBUF_NDEBUG_INLINE FetchThreatListUpdatesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : list_update_responses_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FetchThreatListUpdatesResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FetchThreatListUpdatesResponse, _impl_.list_update_responses_)>()
         }
     {}

inline void FetchThreatListUpdatesResponse::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  _impl_.minimum_wait_duration_ = {};
}
FetchThreatListUpdatesResponse::~FetchThreatListUpdatesResponse() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FetchThreatListUpdatesResponse::SharedDtor(
    MessageLite& self) {
  FetchThreatListUpdatesResponse& this_ = static_cast<FetchThreatListUpdatesResponse&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.minimum_wait_duration_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FetchThreatListUpdatesResponse::GetClassData() const {
  return &FetchThreatListUpdatesResponse_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FetchThreatListUpdatesResponse::Clear(MessageLite& base) {
  FetchThreatListUpdatesResponse& this_ = static_cast<FetchThreatListUpdatesResponse&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.list_update_responses_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.minimum_wait_duration_ != nullptr);
      this_._impl_.minimum_wait_duration_->Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FetchThreatListUpdatesResponse::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesResponse::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FetchThreatListUpdatesResponse& this_ = static_cast<const FetchThreatListUpdatesResponse&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.list_update_responses_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            1, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.minimum_wait_duration_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            2, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE FetchThreatListUpdatesResponse::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FetchThreatListUpdatesResponse::ByteSizeLong(const MessageLite& base) {
  const FetchThreatListUpdatesResponse& this_ = static_cast<const FetchThreatListUpdatesResponse&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_list_update_responses_size();
      for (const auto& msg : this_._internal_list_update_responses()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.minimum_wait_duration_);
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FetchThreatListUpdatesResponse::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FetchThreatListUpdatesResponse::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FetchThreatListUpdatesResponse& this_ = static_cast<FetchThreatListUpdatesResponse&>(to_msg);
  auto& from = static_cast<const FetchThreatListUpdatesResponse&>(from_msg);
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
      this_._internal_mutable_list_update_responses()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_list_update_responses());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.minimum_wait_duration_ != nullptr);
      {
        auto*& sub = this_._impl_.minimum_wait_duration_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.minimum_wait_duration_);
        } else {
          sub->MergeFrom(*from._impl_.minimum_wait_duration_);
        }
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FetchThreatListUpdatesResponse::CopyFrom(const FetchThreatListUpdatesResponse& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FetchThreatListUpdatesResponse::InternalSwap(FetchThreatListUpdatesResponse* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.list_update_responses_.InternalSwap(&other->_impl_.list_update_responses_);
  swap(_impl_.minimum_wait_duration_, other->_impl_.minimum_wait_duration_);
}



FindFullHashesRequest::FindFullHashesRequest(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindFullHashesRequest_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FindFullHashesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FindFullHashesRequest& from_msg)
      : _has_bits_{from._has_bits_},
        client_states_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FindFullHashesRequest,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindFullHashesRequest, _impl_.client_states_)>()
          , arena, from.client_states_
        }
     {}

FindFullHashesRequest::FindFullHashesRequest(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FindFullHashesRequest& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindFullHashesRequest_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FindFullHashesRequest& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.client_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.client_)
                 : nullptr;
  _impl_.threat_info_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.threat_info_)
                 : nullptr;

  
}
PROTOBUF_NDEBUG_INLINE FindFullHashesRequest::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : client_states_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FindFullHashesRequest,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindFullHashesRequest, _impl_.client_states_)>()
         }
     {}

inline void FindFullHashesRequest::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, client_),
           0,
           offsetof(Impl_, threat_info_) -
               offsetof(Impl_, client_) +
               sizeof(Impl_::threat_info_));
}
FindFullHashesRequest::~FindFullHashesRequest() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FindFullHashesRequest::SharedDtor(
    MessageLite& self) {
  FindFullHashesRequest& this_ = static_cast<FindFullHashesRequest&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.client_;
  delete this_._impl_.threat_info_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FindFullHashesRequest::GetClassData() const {
  return &FindFullHashesRequest_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FindFullHashesRequest::Clear(MessageLite& base) {
  FindFullHashesRequest& this_ = static_cast<FindFullHashesRequest&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.client_states_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.client_ != nullptr);
      this_._impl_.client_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.threat_info_ != nullptr);
      this_._impl_.threat_info_->Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FindFullHashesRequest::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FindFullHashesRequest::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FindFullHashesRequest& this_ = static_cast<const FindFullHashesRequest&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.client_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            1, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& s : this_._impl_.client_states_) {
        target = stream->WriteBytes(2, s, target);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.threat_info_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE FindFullHashesRequest::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FindFullHashesRequest::ByteSizeLong(const MessageLite& base) {
  const FindFullHashesRequest& this_ = static_cast<const FindFullHashesRequest&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      if (const ::google::protobuf::RepeatedPtrField<::std::string>& f = this_._impl_.client_states_;
          !f.empty()) {
        total_size += 1 * ::google::protobuf::internal::FromIntSize(f.size());
        for (const auto& v : f) {
          total_size += ::google::protobuf::internal::WireFormatLite::BytesSize(v);
        }
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.client_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.threat_info_);
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FindFullHashesRequest::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FindFullHashesRequest::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FindFullHashesRequest& this_ = static_cast<FindFullHashesRequest&>(to_msg);
  auto& from = static_cast<const FindFullHashesRequest&>(from_msg);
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
      this_._internal_mutable_client_states()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_client_states());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.client_ != nullptr);
      {
        auto*& sub = this_._impl_.client_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.client_);
        } else {
          sub->MergeFrom(*from._impl_.client_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.threat_info_ != nullptr);
      {
        auto*& sub = this_._impl_.threat_info_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.threat_info_);
        } else {
          sub->MergeFrom(*from._impl_.threat_info_);
        }
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FindFullHashesRequest::CopyFrom(const FindFullHashesRequest& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FindFullHashesRequest::InternalSwap(FindFullHashesRequest* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.client_states_.InternalSwap(&other->_impl_.client_states_);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.threat_info_)
      + sizeof(FindFullHashesRequest::_impl_.threat_info_)
      - PROTOBUF_FIELD_OFFSET(FindFullHashesRequest, _impl_.client_)>(
          reinterpret_cast<char*>(&_impl_.client_),
          reinterpret_cast<char*>(&other->_impl_.client_));
}



FindFullHashesResponse::FindFullHashesResponse(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindFullHashesResponse_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE FindFullHashesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::FindFullHashesResponse& from_msg)
      : _has_bits_{from._has_bits_},
        matches_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::FindFullHashesResponse,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindFullHashesResponse, _impl_.matches_)>()
          , arena, from.matches_
        }
     {}

FindFullHashesResponse::FindFullHashesResponse(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const FindFullHashesResponse& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &FindFullHashesResponse_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  FindFullHashesResponse& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.minimum_wait_duration_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.minimum_wait_duration_)
                 : nullptr;
  _impl_.negative_cache_duration_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.negative_cache_duration_)
                 : nullptr;

  
}
PROTOBUF_NDEBUG_INLINE FindFullHashesResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : matches_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::FindFullHashesResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::FindFullHashesResponse, _impl_.matches_)>()
         }
     {}

inline void FindFullHashesResponse::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, minimum_wait_duration_),
           0,
           offsetof(Impl_, negative_cache_duration_) -
               offsetof(Impl_, minimum_wait_duration_) +
               sizeof(Impl_::negative_cache_duration_));
}
FindFullHashesResponse::~FindFullHashesResponse() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void FindFullHashesResponse::SharedDtor(
    MessageLite& self) {
  FindFullHashesResponse& this_ = static_cast<FindFullHashesResponse&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.minimum_wait_duration_;
  delete this_._impl_.negative_cache_duration_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
FindFullHashesResponse::GetClassData() const {
  return &FindFullHashesResponse_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void FindFullHashesResponse::Clear(MessageLite& base) {
  FindFullHashesResponse& this_ = static_cast<FindFullHashesResponse&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.matches_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.minimum_wait_duration_ != nullptr);
      this_._impl_.minimum_wait_duration_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.negative_cache_duration_ != nullptr);
      this_._impl_.negative_cache_duration_->Clear();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void FindFullHashesResponse::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE FindFullHashesResponse::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const FindFullHashesResponse& this_ = static_cast<const FindFullHashesResponse&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.matches_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            1, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.minimum_wait_duration_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            2, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.negative_cache_duration_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE FindFullHashesResponse::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t FindFullHashesResponse::ByteSizeLong(const MessageLite& base) {
  const FindFullHashesResponse& this_ = static_cast<const FindFullHashesResponse&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_matches_size();
      for (const auto& msg : this_._internal_matches()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.minimum_wait_duration_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.negative_cache_duration_);
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t FindFullHashesResponse::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void FindFullHashesResponse::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  FindFullHashesResponse& this_ = static_cast<FindFullHashesResponse&>(to_msg);
  auto& from = static_cast<const FindFullHashesResponse&>(from_msg);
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
      this_._internal_mutable_matches()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_matches());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.minimum_wait_duration_ != nullptr);
      {
        auto*& sub = this_._impl_.minimum_wait_duration_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.minimum_wait_duration_);
        } else {
          sub->MergeFrom(*from._impl_.minimum_wait_duration_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.negative_cache_duration_ != nullptr);
      {
        auto*& sub = this_._impl_.negative_cache_duration_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.negative_cache_duration_);
        } else {
          sub->MergeFrom(*from._impl_.negative_cache_duration_);
        }
      }
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void FindFullHashesResponse::CopyFrom(const FindFullHashesResponse& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void FindFullHashesResponse::InternalSwap(FindFullHashesResponse* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.matches_.InternalSwap(&other->_impl_.matches_);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.negative_cache_duration_)
      + sizeof(FindFullHashesResponse::_impl_.negative_cache_duration_)
      - PROTOBUF_FIELD_OFFSET(FindFullHashesResponse, _impl_.minimum_wait_duration_)>(
          reinterpret_cast<char*>(&_impl_.minimum_wait_duration_),
          reinterpret_cast<char*>(&other->_impl_.minimum_wait_duration_));
}



ThreatHit_ThreatSource::ThreatHit_ThreatSource(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatHit_ThreatSource_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatHit_ThreatSource::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatHit_ThreatSource& from_msg)
      : _has_bits_{from._has_bits_},
        url_(arena, from.url_),
        remote_ip_(arena, from.remote_ip_),
        referrer_(arena, from.referrer_) {}

ThreatHit_ThreatSource::ThreatHit_ThreatSource(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatHit_ThreatSource& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatHit_ThreatSource_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatHit_ThreatSource& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  _impl_.type_ = from._impl_.type_;

  
}
PROTOBUF_NDEBUG_INLINE ThreatHit_ThreatSource::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : url_(arena),
        remote_ip_(arena),
        referrer_(arena) {}

inline void ThreatHit_ThreatSource::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  _impl_.type_ = {};
}
ThreatHit_ThreatSource::~ThreatHit_ThreatSource() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatHit_ThreatSource::SharedDtor(
    MessageLite& self) {
  ThreatHit_ThreatSource& this_ = static_cast<ThreatHit_ThreatSource&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.url_.Destroy();
  this_._impl_.remote_ip_.Destroy();
  this_._impl_.referrer_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatHit_ThreatSource::GetClassData() const {
  return &ThreatHit_ThreatSource_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatHit_ThreatSource::Clear(MessageLite& base) {
  ThreatHit_ThreatSource& this_ = static_cast<ThreatHit_ThreatSource&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x00000007U)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.url_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.remote_ip_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.referrer_.ClearNonDefaultToEmpty();
    }
  }
  this_._impl_.type_ = 0;
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatHit_ThreatSource::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatHit_ThreatSource::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatHit_ThreatSource& this_ = static_cast<const ThreatHit_ThreatSource&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_url();
      target = stream->WriteStringMaybeAliased(1, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          2, this_._internal_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      const ::std::string& _s = this_._internal_remote_ip();
      target = stream->WriteStringMaybeAliased(3, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      const ::std::string& _s = this_._internal_referrer();
      target = stream->WriteStringMaybeAliased(4, _s, target);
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
::uint8_t* PROTOBUF_NULLABLE ThreatHit_ThreatSource::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatHit_ThreatSource::ByteSizeLong(const MessageLite& base) {
  const ThreatHit_ThreatSource& this_ = static_cast<const ThreatHit_ThreatSource&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_url());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_remote_ip());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_referrer());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_type());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatHit_ThreatSource::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatHit_ThreatSource::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatHit_ThreatSource& this_ = static_cast<ThreatHit_ThreatSource&>(to_msg);
  auto& from = static_cast<const ThreatHit_ThreatSource&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_set_url(from._internal_url());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_set_remote_ip(from._internal_remote_ip());
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._internal_set_referrer(from._internal_referrer());
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.type_ = from._impl_.type_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatHit_ThreatSource::CopyFrom(const ThreatHit_ThreatSource& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatHit_ThreatSource::InternalSwap(ThreatHit_ThreatSource* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.url_, &other->_impl_.url_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.remote_ip_, &other->_impl_.remote_ip_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.referrer_, &other->_impl_.referrer_, arena);
  swap(_impl_.type_, other->_impl_.type_);
}



ThreatHit_UserInfo::ThreatHit_UserInfo(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatHit_UserInfo_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatHit_UserInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatHit_UserInfo& from_msg)
      : _has_bits_{from._has_bits_},
        region_code_(arena, from.region_code_),
        user_id_(arena, from.user_id_) {}

ThreatHit_UserInfo::ThreatHit_UserInfo(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatHit_UserInfo& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatHit_UserInfo_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatHit_UserInfo& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE ThreatHit_UserInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : region_code_(arena),
        user_id_(arena) {}

inline void ThreatHit_UserInfo::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
ThreatHit_UserInfo::~ThreatHit_UserInfo() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatHit_UserInfo::SharedDtor(
    MessageLite& self) {
  ThreatHit_UserInfo& this_ = static_cast<ThreatHit_UserInfo&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.region_code_.Destroy();
  this_._impl_.user_id_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatHit_UserInfo::GetClassData() const {
  return &ThreatHit_UserInfo_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatHit_UserInfo::Clear(MessageLite& base) {
  ThreatHit_UserInfo& this_ = static_cast<ThreatHit_UserInfo&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.region_code_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.user_id_.ClearNonDefaultToEmpty();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatHit_UserInfo::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatHit_UserInfo::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatHit_UserInfo& this_ = static_cast<const ThreatHit_UserInfo&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_region_code();
      target = stream->WriteStringMaybeAliased(1, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      const ::std::string& _s = this_._internal_user_id();
      target = stream->WriteBytesMaybeAliased(2, _s, target);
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
::uint8_t* PROTOBUF_NULLABLE ThreatHit_UserInfo::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatHit_UserInfo::ByteSizeLong(const MessageLite& base) {
  const ThreatHit_UserInfo& this_ = static_cast<const ThreatHit_UserInfo&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_region_code());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_user_id());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatHit_UserInfo::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatHit_UserInfo::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatHit_UserInfo& this_ = static_cast<ThreatHit_UserInfo&>(to_msg);
  auto& from = static_cast<const ThreatHit_UserInfo&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_set_region_code(from._internal_region_code());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_set_user_id(from._internal_user_id());
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatHit_UserInfo::CopyFrom(const ThreatHit_UserInfo& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatHit_UserInfo::InternalSwap(ThreatHit_UserInfo* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.region_code_, &other->_impl_.region_code_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.user_id_, &other->_impl_.user_id_, arena);
}



ThreatHit::ThreatHit(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatHit_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatHit::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatHit& from_msg)
      : _has_bits_{from._has_bits_},
        resources_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::ThreatHit,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatHit, _impl_.resources_)>()
          , arena, from.resources_
        }
     {}

ThreatHit::ThreatHit(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatHit& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatHit_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatHit& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.entry_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.entry_)
                 : nullptr;
  _impl_.client_info_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.client_info_)
                 : nullptr;
  _impl_.user_info_ = (CheckHasBit(cached_has_bits, 0x00000008U))
                 ? Super_::CopyConstruct(arena, *from._impl_.user_info_)
                 : nullptr;
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, threat_type_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, threat_type_),
           offsetof(Impl_, platform_type_) -
               offsetof(Impl_, threat_type_) +
               sizeof(Impl_::platform_type_));

  
}
PROTOBUF_NDEBUG_INLINE ThreatHit::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : resources_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatHit,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatHit, _impl_.resources_)>()
         }
     {}

inline void ThreatHit::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, entry_),
           0,
           offsetof(Impl_, platform_type_) -
               offsetof(Impl_, entry_) +
               sizeof(Impl_::platform_type_));
}
ThreatHit::~ThreatHit() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatHit::SharedDtor(
    MessageLite& self) {
  ThreatHit& this_ = static_cast<ThreatHit&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.entry_;
  delete this_._impl_.client_info_;
  delete this_._impl_.user_info_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatHit::GetClassData() const {
  return &ThreatHit_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatHit::Clear(MessageLite& base) {
  ThreatHit& this_ = static_cast<ThreatHit&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x0000000fU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.resources_.Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.entry_ != nullptr);
      this_._impl_.entry_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.client_info_ != nullptr);
      this_._impl_.client_info_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      ABSL_DCHECK(this_._impl_.user_info_ != nullptr);
      this_._impl_.user_info_->Clear();
    }
  }
  if (BatchCheckHasBit(cached_has_bits, 0x00000030U)) {
    ::memset(&this_._impl_.threat_type_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.platform_type_) -
                 reinterpret_cast<char*>(&this_._impl_.threat_type_)) +
                 sizeof(_impl_.platform_type_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatHit::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatHit::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatHit& this_ = static_cast<const ThreatHit&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          1, this_._internal_threat_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          2, this_._internal_platform_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.entry_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      for (const auto& sub : this_._impl_.resources_) {
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            4, sub, sub.GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.client_info_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            5, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      {
        auto* sub = this_._impl_.user_info_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            6, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE ThreatHit::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatHit::ByteSizeLong(const MessageLite& base) {
  const ThreatHit& this_ = static_cast<const ThreatHit&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_resources_size();
      for (const auto& msg : this_._internal_resources()) {
        total_size += ::google::protobuf::internal::WireFormatLite::MessageSize(msg);
      }
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.entry_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.client_info_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.user_info_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_platform_type());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatHit::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatHit::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatHit& this_ = static_cast<ThreatHit&>(to_msg);
  auto& from = static_cast<const ThreatHit&>(from_msg);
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
      this_._internal_mutable_resources()->InternalMergeFromWithArena(
          ::google::protobuf::MessageLite::internal_visibility(), arena,
          from._internal_resources());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.entry_ != nullptr);
      {
        auto*& sub = this_._impl_.entry_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.entry_);
        } else {
          sub->MergeFrom(*from._impl_.entry_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.client_info_ != nullptr);
      {
        auto*& sub = this_._impl_.client_info_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.client_info_);
        } else {
          sub->MergeFrom(*from._impl_.client_info_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      ABSL_DCHECK(from._impl_.user_info_ != nullptr);
      {
        auto*& sub = this_._impl_.user_info_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.user_info_);
        } else {
          sub->MergeFrom(*from._impl_.user_info_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      this_._impl_.threat_type_ = from._impl_.threat_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000020U)) {
      this_._impl_.platform_type_ = from._impl_.platform_type_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatHit::CopyFrom(const ThreatHit& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatHit::InternalSwap(ThreatHit* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.resources_.InternalSwap(&other->_impl_.resources_);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.platform_type_)
      + sizeof(ThreatHit::_impl_.platform_type_)
      - PROTOBUF_FIELD_OFFSET(ThreatHit, _impl_.entry_)>(
          reinterpret_cast<char*>(&_impl_.entry_),
          reinterpret_cast<char*>(&other->_impl_.entry_));
}



ClientInfo::ClientInfo(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ClientInfo_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ClientInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ClientInfo& from_msg)
      : _has_bits_{from._has_bits_},
        client_id_(arena, from.client_id_),
        client_version_(arena, from.client_version_) {}

ClientInfo::ClientInfo(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ClientInfo& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ClientInfo_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ClientInfo& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE ClientInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : client_id_(arena),
        client_version_(arena) {}

inline void ClientInfo::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
ClientInfo::~ClientInfo() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ClientInfo::SharedDtor(
    MessageLite& self) {
  ClientInfo& this_ = static_cast<ClientInfo&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.client_id_.Destroy();
  this_._impl_.client_version_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ClientInfo::GetClassData() const {
  return &ClientInfo_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ClientInfo::Clear(MessageLite& base) {
  ClientInfo& this_ = static_cast<ClientInfo&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.client_id_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.client_version_.ClearNonDefaultToEmpty();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ClientInfo::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ClientInfo::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ClientInfo& this_ = static_cast<const ClientInfo&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_client_id();
      target = stream->WriteStringMaybeAliased(1, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      const ::std::string& _s = this_._internal_client_version();
      target = stream->WriteStringMaybeAliased(2, _s, target);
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
::uint8_t* PROTOBUF_NULLABLE ClientInfo::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ClientInfo::ByteSizeLong(const MessageLite& base) {
  const ClientInfo& this_ = static_cast<const ClientInfo&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_client_id());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_client_version());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ClientInfo::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ClientInfo::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ClientInfo& this_ = static_cast<ClientInfo&>(to_msg);
  auto& from = static_cast<const ClientInfo&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_set_client_id(from._internal_client_id());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_set_client_version(from._internal_client_version());
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ClientInfo::CopyFrom(const ClientInfo& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ClientInfo::InternalSwap(ClientInfo* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.client_id_, &other->_impl_.client_id_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.client_version_, &other->_impl_.client_version_, arena);
}



ChromeClientInfo::ChromeClientInfo(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ChromeClientInfo_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
ChromeClientInfo::ChromeClientInfo(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const ChromeClientInfo& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ChromeClientInfo_globals_.class_data),
#else   
    : Super_(arena),
#endif  
      _impl_(from._impl_) {
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}
PROTOBUF_NDEBUG_INLINE ChromeClientInfo::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
     {}

inline void ChromeClientInfo::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  _impl_.reporting_population_ = {};
}
ChromeClientInfo::~ChromeClientInfo() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ChromeClientInfo::SharedDtor(
    MessageLite& self) {
  ChromeClientInfo& this_ = static_cast<ChromeClientInfo&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ChromeClientInfo::GetClassData() const {
  return &ChromeClientInfo_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ChromeClientInfo::Clear(MessageLite& base) {
  ChromeClientInfo& this_ = static_cast<ChromeClientInfo&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  this_._impl_.reporting_population_ = 0;
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ChromeClientInfo::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ChromeClientInfo::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ChromeClientInfo& this_ = static_cast<const ChromeClientInfo&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    target = stream->EnsureSpace(target);
    target = ::_pbi::WireFormatLite::WriteEnumToArray(
        1, this_._internal_reporting_population(), target);
  }

  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE ChromeClientInfo::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ChromeClientInfo::ByteSizeLong(const MessageLite& base) {
  const ChromeClientInfo& this_ = static_cast<const ChromeClientInfo&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

   {
    
    cached_has_bits = this_._impl_._has_bits_[0];
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_reporting_population());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ChromeClientInfo::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ChromeClientInfo::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ChromeClientInfo& this_ = static_cast<ChromeClientInfo&>(to_msg);
  auto& from = static_cast<const ChromeClientInfo&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.reporting_population_ = from._impl_.reporting_population_;
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ChromeClientInfo::CopyFrom(const ChromeClientInfo& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ChromeClientInfo::InternalSwap(ChromeClientInfo* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  swap(_impl_.reporting_population_, other->_impl_.reporting_population_);
}



Checksum::Checksum(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Checksum_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE Checksum::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::Checksum& from_msg)
      : _has_bits_{from._has_bits_},
        sha256_(arena, from.sha256_) {}

Checksum::Checksum(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const Checksum& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Checksum_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  Checksum& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE Checksum::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : sha256_(arena) {}

inline void Checksum::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
Checksum::~Checksum() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void Checksum::SharedDtor(
    MessageLite& self) {
  Checksum& this_ = static_cast<Checksum&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.sha256_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
Checksum::GetClassData() const {
  return &Checksum_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void Checksum::Clear(MessageLite& base) {
  Checksum& this_ = static_cast<Checksum&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.sha256_.ClearNonDefaultToEmpty();
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void Checksum::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE Checksum::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const Checksum& this_ = static_cast<const Checksum&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    const ::std::string& _s = this_._internal_sha256();
    target = stream->WriteBytesMaybeAliased(1, _s, target);
  }

  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    target = stream->WriteRaw(
        this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).data(),
        static_cast<int>(this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size()), target);
  }
  
  return target;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::uint8_t* PROTOBUF_NULLABLE Checksum::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t Checksum::ByteSizeLong(const MessageLite& base) {
  const Checksum& this_ = static_cast<const Checksum&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

   {
    
    cached_has_bits = this_._impl_._has_bits_[0];
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_sha256());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t Checksum::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void Checksum::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  Checksum& this_ = static_cast<Checksum&>(to_msg);
  auto& from = static_cast<const Checksum&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._internal_set_sha256(from._internal_sha256());
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void Checksum::CopyFrom(const Checksum& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void Checksum::InternalSwap(Checksum* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.sha256_, &other->_impl_.sha256_, arena);
}



ThreatEntry::ThreatEntry(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntry_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatEntry::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatEntry& from_msg)
      : _has_bits_{from._has_bits_},
        hash_(arena, from.hash_),
        url_(arena, from.url_) {}

ThreatEntry::ThreatEntry(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatEntry& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntry_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatEntry& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE ThreatEntry::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : hash_(arena),
        url_(arena) {}

inline void ThreatEntry::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
ThreatEntry::~ThreatEntry() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatEntry::SharedDtor(
    MessageLite& self) {
  ThreatEntry& this_ = static_cast<ThreatEntry&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.hash_.Destroy();
  this_._impl_.url_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatEntry::GetClassData() const {
  return &ThreatEntry_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatEntry::Clear(MessageLite& base) {
  ThreatEntry& this_ = static_cast<ThreatEntry&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.hash_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.url_.ClearNonDefaultToEmpty();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatEntry::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatEntry::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatEntry& this_ = static_cast<const ThreatEntry&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_hash();
      target = stream->WriteBytesMaybeAliased(1, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      const ::std::string& _s = this_._internal_url();
      target = stream->WriteStringMaybeAliased(2, _s, target);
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
::uint8_t* PROTOBUF_NULLABLE ThreatEntry::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatEntry::ByteSizeLong(const MessageLite& base) {
  const ThreatEntry& this_ = static_cast<const ThreatEntry&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_hash());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::StringSize(
                                      this_._internal_url());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatEntry::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatEntry::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatEntry& this_ = static_cast<ThreatEntry&>(to_msg);
  auto& from = static_cast<const ThreatEntry&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_set_hash(from._internal_hash());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_set_url(from._internal_url());
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatEntry::CopyFrom(const ThreatEntry& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatEntry::InternalSwap(ThreatEntry* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.hash_, &other->_impl_.hash_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.url_, &other->_impl_.url_, arena);
}



ThreatEntrySet::ThreatEntrySet(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntrySet_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatEntrySet::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatEntrySet& from_msg)
      : _has_bits_{from._has_bits_} {}

ThreatEntrySet::ThreatEntrySet(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatEntrySet& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntrySet_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatEntrySet& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::uint32_t cached_has_bits = _impl_._has_bits_[0];
  _impl_.raw_hashes_ = (CheckHasBit(cached_has_bits, 0x00000001U))
                 ? Super_::CopyConstruct(arena, *from._impl_.raw_hashes_)
                 : nullptr;
  _impl_.raw_indices_ = (CheckHasBit(cached_has_bits, 0x00000002U))
                 ? Super_::CopyConstruct(arena, *from._impl_.raw_indices_)
                 : nullptr;
  _impl_.rice_hashes_ = (CheckHasBit(cached_has_bits, 0x00000004U))
                 ? Super_::CopyConstruct(arena, *from._impl_.rice_hashes_)
                 : nullptr;
  _impl_.rice_indices_ = (CheckHasBit(cached_has_bits, 0x00000008U))
                 ? Super_::CopyConstruct(arena, *from._impl_.rice_indices_)
                 : nullptr;
  _impl_.compression_type_ = from._impl_.compression_type_;

  
}
PROTOBUF_NDEBUG_INLINE ThreatEntrySet::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
     {}

inline void ThreatEntrySet::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, raw_hashes_),
           0,
           offsetof(Impl_, compression_type_) -
               offsetof(Impl_, raw_hashes_) +
               sizeof(Impl_::compression_type_));
}
ThreatEntrySet::~ThreatEntrySet() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatEntrySet::SharedDtor(
    MessageLite& self) {
  ThreatEntrySet& this_ = static_cast<ThreatEntrySet&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  delete this_._impl_.raw_hashes_;
  delete this_._impl_.raw_indices_;
  delete this_._impl_.rice_hashes_;
  delete this_._impl_.rice_indices_;
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatEntrySet::GetClassData() const {
  return &ThreatEntrySet_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatEntrySet::Clear(MessageLite& base) {
  ThreatEntrySet& this_ = static_cast<ThreatEntrySet&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0x0000000fU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      ABSL_DCHECK(this_._impl_.raw_hashes_ != nullptr);
      this_._impl_.raw_hashes_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(this_._impl_.raw_indices_ != nullptr);
      this_._impl_.raw_indices_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(this_._impl_.rice_hashes_ != nullptr);
      this_._impl_.rice_hashes_->Clear();
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      ABSL_DCHECK(this_._impl_.rice_indices_ != nullptr);
      this_._impl_.rice_indices_->Clear();
    }
  }
  this_._impl_.compression_type_ = 0;
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatEntrySet::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatEntrySet::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatEntrySet& this_ = static_cast<const ThreatEntrySet&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          1, this_._internal_compression_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      {
        auto* sub = this_._impl_.raw_hashes_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            2, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      {
        auto* sub = this_._impl_.raw_indices_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            3, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      {
        auto* sub = this_._impl_.rice_hashes_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            4, *sub, sub->GetCachedSize(), target, stream);
      }
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      {
        auto* sub = this_._impl_.rice_indices_;
        target = ::google::protobuf::internal::WireFormatLite::InternalWriteMessage(
            5, *sub, sub->GetCachedSize(), target, stream);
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
::uint8_t* PROTOBUF_NULLABLE ThreatEntrySet::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatEntrySet::ByteSizeLong(const MessageLite& base) {
  const ThreatEntrySet& this_ = static_cast<const ThreatEntrySet&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.raw_hashes_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.raw_indices_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.rice_hashes_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size +=
          1 + ::google::protobuf::internal::WireFormatLite::MessageSize(*this_._impl_.rice_indices_);
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_compression_type());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatEntrySet::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatEntrySet::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatEntrySet& this_ = static_cast<ThreatEntrySet&>(to_msg);
  auto& from = static_cast<const ThreatEntrySet&>(from_msg);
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
      ABSL_DCHECK(from._impl_.raw_hashes_ != nullptr);
      {
        auto*& sub = this_._impl_.raw_hashes_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.raw_hashes_);
        } else {
          sub->MergeFrom(*from._impl_.raw_hashes_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      ABSL_DCHECK(from._impl_.raw_indices_ != nullptr);
      {
        auto*& sub = this_._impl_.raw_indices_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.raw_indices_);
        } else {
          sub->MergeFrom(*from._impl_.raw_indices_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      ABSL_DCHECK(from._impl_.rice_hashes_ != nullptr);
      {
        auto*& sub = this_._impl_.rice_hashes_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.rice_hashes_);
        } else {
          sub->MergeFrom(*from._impl_.rice_hashes_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      ABSL_DCHECK(from._impl_.rice_indices_ != nullptr);
      {
        auto*& sub = this_._impl_.rice_indices_;
        if (sub == nullptr) {
          sub = Super_::CopyConstruct(arena, *from._impl_.rice_indices_);
        } else {
          sub->MergeFrom(*from._impl_.rice_indices_);
        }
      }
    }
    if (CheckHasBit(cached_has_bits, 0x00000010U)) {
      this_._impl_.compression_type_ = from._impl_.compression_type_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatEntrySet::CopyFrom(const ThreatEntrySet& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatEntrySet::InternalSwap(ThreatEntrySet* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.compression_type_)
      + sizeof(ThreatEntrySet::_impl_.compression_type_)
      - PROTOBUF_FIELD_OFFSET(ThreatEntrySet, _impl_.raw_hashes_)>(
          reinterpret_cast<char*>(&_impl_.raw_hashes_),
          reinterpret_cast<char*>(&other->_impl_.raw_hashes_));
}



RawIndices::RawIndices(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &RawIndices_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE RawIndices::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::RawIndices& from_msg)
      : _has_bits_{from._has_bits_},
        indices_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::RawIndices,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::RawIndices, _impl_.indices_)>()
          , arena, from.indices_
        }
     {}

RawIndices::RawIndices(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const RawIndices& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &RawIndices_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  RawIndices& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE RawIndices::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : indices_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::RawIndices,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::RawIndices, _impl_.indices_)>()
         }
     {}

inline void RawIndices::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
RawIndices::~RawIndices() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void RawIndices::SharedDtor(
    MessageLite& self) {
  RawIndices& this_ = static_cast<RawIndices&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
RawIndices::GetClassData() const {
  return &RawIndices_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void RawIndices::Clear(MessageLite& base) {
  RawIndices& this_ = static_cast<RawIndices&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.indices_.Clear();
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void RawIndices::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE RawIndices::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const RawIndices& this_ = static_cast<const RawIndices&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    for (::int32_t v : this_._impl_.indices_) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteInt32ToArray(1, v,
                                                                  target);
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
::uint8_t* PROTOBUF_NULLABLE RawIndices::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t RawIndices::ByteSizeLong(const MessageLite& base) {
  const RawIndices& this_ = static_cast<const RawIndices&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
   {
    
    cached_has_bits = this_._impl_._has_bits_[0];
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      ::size_t data_size = ::_pbi::WireFormatLite::Int32Size(
          this_._internal_indices());
      ::size_t tag_size = ::size_t{1} *
          ::_pbi::FromIntSize(this_._internal_indices_size());
      total_size += tag_size + data_size;
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t RawIndices::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void RawIndices::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  RawIndices& this_ = static_cast<RawIndices&>(to_msg);
  auto& from = static_cast<const RawIndices&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._internal_mutable_indices()->MergeFrom(from._internal_indices());
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void RawIndices::CopyFrom(const RawIndices& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void RawIndices::InternalSwap(RawIndices* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.indices_.InternalSwap(&other->_impl_.indices_);
}



RawHashes::RawHashes(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &RawHashes_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE RawHashes::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::RawHashes& from_msg)
      : _has_bits_{from._has_bits_},
        raw_hashes_(arena, from.raw_hashes_) {}

RawHashes::RawHashes(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const RawHashes& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &RawHashes_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  RawHashes& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  _impl_.prefix_size_ = from._impl_.prefix_size_;

  
}
PROTOBUF_NDEBUG_INLINE RawHashes::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : raw_hashes_(arena) {}

inline void RawHashes::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  _impl_.prefix_size_ = {};
}
RawHashes::~RawHashes() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void RawHashes::SharedDtor(
    MessageLite& self) {
  RawHashes& this_ = static_cast<RawHashes&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.raw_hashes_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
RawHashes::GetClassData() const {
  return &RawHashes_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void RawHashes::Clear(MessageLite& base) {
  RawHashes& this_ = static_cast<RawHashes&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.raw_hashes_.ClearNonDefaultToEmpty();
  }
  this_._impl_.prefix_size_ = 0;
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void RawHashes::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE RawHashes::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const RawHashes& this_ = static_cast<const RawHashes&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt32ToArrayWithField<1>(
              stream, this_._internal_prefix_size(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_raw_hashes();
      target = stream->WriteBytesMaybeAliased(2, _s, target);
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
::uint8_t* PROTOBUF_NULLABLE RawHashes::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t RawHashes::ByteSizeLong(const MessageLite& base) {
  const RawHashes& this_ = static_cast<const RawHashes&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_raw_hashes());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += ::_pbi::WireFormatLite::Int32SizePlusOne(
          this_._internal_prefix_size());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t RawHashes::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void RawHashes::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  RawHashes& this_ = static_cast<RawHashes&>(to_msg);
  auto& from = static_cast<const RawHashes&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_set_raw_hashes(from._internal_raw_hashes());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.prefix_size_ = from._impl_.prefix_size_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void RawHashes::CopyFrom(const RawHashes& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void RawHashes::InternalSwap(RawHashes* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.raw_hashes_, &other->_impl_.raw_hashes_, arena);
  swap(_impl_.prefix_size_, other->_impl_.prefix_size_);
}



RiceDeltaEncoding::RiceDeltaEncoding(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &RiceDeltaEncoding_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE RiceDeltaEncoding::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::RiceDeltaEncoding& from_msg)
      : _has_bits_{from._has_bits_},
        encoded_data_(arena, from.encoded_data_) {}

RiceDeltaEncoding::RiceDeltaEncoding(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const RiceDeltaEncoding& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &RiceDeltaEncoding_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  RiceDeltaEncoding& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);
  ::memcpy(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, first_value_),
           reinterpret_cast<const char*>(&from._impl_) +
               offsetof(Impl_, first_value_),
           offsetof(Impl_, num_entries_) -
               offsetof(Impl_, first_value_) +
               sizeof(Impl_::num_entries_));

  
}
PROTOBUF_NDEBUG_INLINE RiceDeltaEncoding::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : encoded_data_(arena) {}

inline void RiceDeltaEncoding::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, first_value_),
           0,
           offsetof(Impl_, num_entries_) -
               offsetof(Impl_, first_value_) +
               sizeof(Impl_::num_entries_));
}
RiceDeltaEncoding::~RiceDeltaEncoding() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void RiceDeltaEncoding::SharedDtor(
    MessageLite& self) {
  RiceDeltaEncoding& this_ = static_cast<RiceDeltaEncoding&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.encoded_data_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
RiceDeltaEncoding::GetClassData() const {
  return &RiceDeltaEncoding_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void RiceDeltaEncoding::Clear(MessageLite& base) {
  RiceDeltaEncoding& this_ = static_cast<RiceDeltaEncoding&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.encoded_data_.ClearNonDefaultToEmpty();
  }
  if (BatchCheckHasBit(cached_has_bits, 0x0000000eU)) {
    ::memset(&this_._impl_.first_value_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.num_entries_) -
                 reinterpret_cast<char*>(&this_._impl_.first_value_)) +
                 sizeof(_impl_.num_entries_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void RiceDeltaEncoding::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE RiceDeltaEncoding::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const RiceDeltaEncoding& this_ = static_cast<const RiceDeltaEncoding&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt64ToArrayWithField<1>(
              stream, this_._internal_first_value(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt32ToArrayWithField<2>(
              stream, this_._internal_rice_parameter(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt32ToArrayWithField<3>(
              stream, this_._internal_num_entries(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_encoded_data();
      target = stream->WriteBytesMaybeAliased(4, _s, target);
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
::uint8_t* PROTOBUF_NULLABLE RiceDeltaEncoding::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t RiceDeltaEncoding::ByteSizeLong(const MessageLite& base) {
  const RiceDeltaEncoding& this_ = static_cast<const RiceDeltaEncoding&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_encoded_data());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += ::_pbi::WireFormatLite::Int64SizePlusOne(
          this_._internal_first_value());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += ::_pbi::WireFormatLite::Int32SizePlusOne(
          this_._internal_rice_parameter());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      total_size += ::_pbi::WireFormatLite::Int32SizePlusOne(
          this_._internal_num_entries());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t RiceDeltaEncoding::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void RiceDeltaEncoding::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  RiceDeltaEncoding& this_ = static_cast<RiceDeltaEncoding&>(to_msg);
  auto& from = static_cast<const RiceDeltaEncoding&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_set_encoded_data(from._internal_encoded_data());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.first_value_ = from._impl_.first_value_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.rice_parameter_ = from._impl_.rice_parameter_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000008U)) {
      this_._impl_.num_entries_ = from._impl_.num_entries_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void RiceDeltaEncoding::CopyFrom(const RiceDeltaEncoding& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void RiceDeltaEncoding::InternalSwap(RiceDeltaEncoding* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.encoded_data_, &other->_impl_.encoded_data_, arena);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.num_entries_)
      + sizeof(RiceDeltaEncoding::_impl_.num_entries_)
      - PROTOBUF_FIELD_OFFSET(RiceDeltaEncoding, _impl_.first_value_)>(
          reinterpret_cast<char*>(&_impl_.first_value_),
          reinterpret_cast<char*>(&other->_impl_.first_value_));
}



ThreatEntryMetadata_MetadataEntry::ThreatEntryMetadata_MetadataEntry(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntryMetadata_MetadataEntry_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatEntryMetadata_MetadataEntry::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatEntryMetadata_MetadataEntry& from_msg)
      : _has_bits_{from._has_bits_},
        key_(arena, from.key_),
        value_(arena, from.value_) {}

ThreatEntryMetadata_MetadataEntry::ThreatEntryMetadata_MetadataEntry(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatEntryMetadata_MetadataEntry& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntryMetadata_MetadataEntry_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatEntryMetadata_MetadataEntry& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE ThreatEntryMetadata_MetadataEntry::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : key_(arena),
        value_(arena) {}

inline void ThreatEntryMetadata_MetadataEntry::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
ThreatEntryMetadata_MetadataEntry::~ThreatEntryMetadata_MetadataEntry() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatEntryMetadata_MetadataEntry::SharedDtor(
    MessageLite& self) {
  ThreatEntryMetadata_MetadataEntry& this_ = static_cast<ThreatEntryMetadata_MetadataEntry&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.key_.Destroy();
  this_._impl_.value_.Destroy();
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatEntryMetadata_MetadataEntry::GetClassData() const {
  return &ThreatEntryMetadata_MetadataEntry_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatEntryMetadata_MetadataEntry::Clear(MessageLite& base) {
  ThreatEntryMetadata_MetadataEntry& this_ = static_cast<ThreatEntryMetadata_MetadataEntry&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.key_.ClearNonDefaultToEmpty();
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.value_.ClearNonDefaultToEmpty();
    }
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatEntryMetadata_MetadataEntry::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatEntryMetadata_MetadataEntry::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatEntryMetadata_MetadataEntry& this_ = static_cast<const ThreatEntryMetadata_MetadataEntry&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      const ::std::string& _s = this_._internal_key();
      target = stream->WriteBytesMaybeAliased(1, _s, target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      const ::std::string& _s = this_._internal_value();
      target = stream->WriteBytesMaybeAliased(2, _s, target);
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
::uint8_t* PROTOBUF_NULLABLE ThreatEntryMetadata_MetadataEntry::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatEntryMetadata_MetadataEntry::ByteSizeLong(const MessageLite& base) {
  const ThreatEntryMetadata_MetadataEntry& this_ = static_cast<const ThreatEntryMetadata_MetadataEntry&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_key());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1 + ::google::protobuf::internal::WireFormatLite::BytesSize(
                                      this_._internal_value());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatEntryMetadata_MetadataEntry::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatEntryMetadata_MetadataEntry::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatEntryMetadata_MetadataEntry& this_ = static_cast<ThreatEntryMetadata_MetadataEntry&>(to_msg);
  auto& from = static_cast<const ThreatEntryMetadata_MetadataEntry&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._internal_set_key(from._internal_key());
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._internal_set_value(from._internal_value());
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatEntryMetadata_MetadataEntry::CopyFrom(const ThreatEntryMetadata_MetadataEntry& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatEntryMetadata_MetadataEntry::InternalSwap(ThreatEntryMetadata_MetadataEntry* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  auto* arena = GetArena();
  ABSL_DCHECK_EQ(arena, other->GetArena());
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.key_, &other->_impl_.key_, arena);
  ::_pbi::ArenaStringPtr::InternalSwap(&_impl_.value_, &other->_impl_.value_, arena);
}



ThreatEntryMetadata::ThreatEntryMetadata(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntryMetadata_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ThreatEntryMetadata::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ThreatEntryMetadata& from_msg)
      : _has_bits_{from._has_bits_},
        entries_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::ThreatEntryMetadata,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatEntryMetadata, _impl_.entries_)>()
          , arena, from.entries_
        }
     {}

ThreatEntryMetadata::ThreatEntryMetadata(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ThreatEntryMetadata& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatEntryMetadata_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ThreatEntryMetadata& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE ThreatEntryMetadata::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : entries_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ThreatEntryMetadata,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ThreatEntryMetadata, _impl_.entries_)>()
         }
     {}

inline void ThreatEntryMetadata::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
ThreatEntryMetadata::~ThreatEntryMetadata() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatEntryMetadata::SharedDtor(
    MessageLite& self) {
  ThreatEntryMetadata& this_ = static_cast<ThreatEntryMetadata&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatEntryMetadata::GetClassData() const {
  return &ThreatEntryMetadata_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatEntryMetadata::Clear(MessageLite& base) {
  ThreatEntryMetadata& this_ = static_cast<ThreatEntryMetadata&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.entries_.Clear();
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatEntryMetadata::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatEntryMetadata::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatEntryMetadata& this_ = static_cast<const ThreatEntryMetadata&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    for (const auto& sub : this_._impl_.entries_) {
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
::uint8_t* PROTOBUF_NULLABLE ThreatEntryMetadata::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatEntryMetadata::ByteSizeLong(const MessageLite& base) {
  const ThreatEntryMetadata& this_ = static_cast<const ThreatEntryMetadata&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
   {
    
    cached_has_bits = this_._impl_._has_bits_[0];
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_entries_size();
      for (const auto& msg : this_._internal_entries()) {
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
::size_t ThreatEntryMetadata::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatEntryMetadata::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatEntryMetadata& this_ = static_cast<ThreatEntryMetadata&>(to_msg);
  auto& from = static_cast<const ThreatEntryMetadata&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._internal_mutable_entries()->InternalMergeFromWithArena(
        ::google::protobuf::MessageLite::internal_visibility(), arena,
        from._internal_entries());
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatEntryMetadata::CopyFrom(const ThreatEntryMetadata& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatEntryMetadata::InternalSwap(ThreatEntryMetadata* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.entries_.InternalSwap(&other->_impl_.entries_);
}



ThreatListDescriptor::ThreatListDescriptor(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatListDescriptor_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
ThreatListDescriptor::ThreatListDescriptor(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const ThreatListDescriptor& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ThreatListDescriptor_globals_.class_data),
#else   
    : Super_(arena),
#endif  
      _impl_(from._impl_) {
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}
PROTOBUF_NDEBUG_INLINE ThreatListDescriptor::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
     {}

inline void ThreatListDescriptor::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, threat_type_),
           0,
           offsetof(Impl_, threat_entry_type_) -
               offsetof(Impl_, threat_type_) +
               sizeof(Impl_::threat_entry_type_));
}
ThreatListDescriptor::~ThreatListDescriptor() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ThreatListDescriptor::SharedDtor(
    MessageLite& self) {
  ThreatListDescriptor& this_ = static_cast<ThreatListDescriptor&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ThreatListDescriptor::GetClassData() const {
  return &ThreatListDescriptor_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ThreatListDescriptor::Clear(MessageLite& base) {
  ThreatListDescriptor& this_ = static_cast<ThreatListDescriptor&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    ::memset(&this_._impl_.threat_type_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.threat_entry_type_) -
                 reinterpret_cast<char*>(&this_._impl_.threat_type_)) +
                 sizeof(_impl_.threat_entry_type_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ThreatListDescriptor::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ThreatListDescriptor::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ThreatListDescriptor& this_ = static_cast<const ThreatListDescriptor&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          1, this_._internal_threat_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          2, this_._internal_platform_type(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      target = stream->EnsureSpace(target);
      target = ::_pbi::WireFormatLite::WriteEnumToArray(
          3, this_._internal_threat_entry_type(), target);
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
::uint8_t* PROTOBUF_NULLABLE ThreatListDescriptor::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ThreatListDescriptor::ByteSizeLong(const MessageLite& base) {
  const ThreatListDescriptor& this_ = static_cast<const ThreatListDescriptor&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_platform_type());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      total_size += 1 +
                    ::_pbi::WireFormatLite::EnumSize(this_._internal_threat_entry_type());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t ThreatListDescriptor::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ThreatListDescriptor::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ThreatListDescriptor& this_ = static_cast<ThreatListDescriptor&>(to_msg);
  auto& from = static_cast<const ThreatListDescriptor&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.threat_type_ = from._impl_.threat_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.platform_type_ = from._impl_.platform_type_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000004U)) {
      this_._impl_.threat_entry_type_ = from._impl_.threat_entry_type_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ThreatListDescriptor::CopyFrom(const ThreatListDescriptor& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ThreatListDescriptor::InternalSwap(ThreatListDescriptor* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.threat_entry_type_)
      + sizeof(ThreatListDescriptor::_impl_.threat_entry_type_)
      - PROTOBUF_FIELD_OFFSET(ThreatListDescriptor, _impl_.threat_type_)>(
          reinterpret_cast<char*>(&_impl_.threat_type_),
          reinterpret_cast<char*>(&other->_impl_.threat_type_));
}



ListThreatListsResponse::ListThreatListsResponse(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ListThreatListsResponse_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
PROTOBUF_NDEBUG_INLINE ListThreatListsResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Impl_& from,
    [[maybe_unused]] const ::mozilla::safebrowsing::ListThreatListsResponse& from_msg)
      : _has_bits_{from._has_bits_},
        threat_lists_ {
          visibility, ::_pbi::InternalMetadataOffset::Build<
              ::mozilla::safebrowsing::ListThreatListsResponse,
              PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ListThreatListsResponse, _impl_.threat_lists_)>()
          , arena, from.threat_lists_
        }
     {}

ListThreatListsResponse::ListThreatListsResponse(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena,
    const ListThreatListsResponse& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &ListThreatListsResponse_globals_.class_data) {

#else
    : Super_(arena) {
#endif
  ListThreatListsResponse& this_ [[maybe_unused]] = *this;
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
  new (&_impl_) Impl_(internal_visibility(), arena, from._impl_, from);

  
}
PROTOBUF_NDEBUG_INLINE ListThreatListsResponse::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
      : threat_lists_ { visibility, ::_pbi::InternalMetadataOffset::Build<
            ::mozilla::safebrowsing::ListThreatListsResponse,
            PROTOBUF_FIELD_OFFSET(::mozilla::safebrowsing::ListThreatListsResponse, _impl_.threat_lists_)>()
         }
     {}

inline void ListThreatListsResponse::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
}
ListThreatListsResponse::~ListThreatListsResponse() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void ListThreatListsResponse::SharedDtor(
    MessageLite& self) {
  ListThreatListsResponse& this_ = static_cast<ListThreatListsResponse&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
ListThreatListsResponse::GetClassData() const {
  return &ListThreatListsResponse_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void ListThreatListsResponse::Clear(MessageLite& base) {
  ListThreatListsResponse& this_ = static_cast<ListThreatListsResponse&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._impl_.threat_lists_.Clear();
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void ListThreatListsResponse::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE ListThreatListsResponse::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const ListThreatListsResponse& this_ = static_cast<const ListThreatListsResponse&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    for (const auto& sub : this_._impl_.threat_lists_) {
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
::uint8_t* PROTOBUF_NULLABLE ListThreatListsResponse::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t ListThreatListsResponse::ByteSizeLong(const MessageLite& base) {
  const ListThreatListsResponse& this_ = static_cast<const ListThreatListsResponse&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
   {
    
    cached_has_bits = this_._impl_._has_bits_[0];
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += 1UL * this_._internal_threat_lists_size();
      for (const auto& msg : this_._internal_threat_lists()) {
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
::size_t ListThreatListsResponse::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void ListThreatListsResponse::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  ListThreatListsResponse& this_ = static_cast<ListThreatListsResponse&>(to_msg);
  auto& from = static_cast<const ListThreatListsResponse&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  ::google::protobuf::Arena* arena = this_.GetArena();
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (CheckHasBit(cached_has_bits, 0x00000001U)) {
    this_._internal_mutable_threat_lists()->InternalMergeFromWithArena(
        ::google::protobuf::MessageLite::internal_visibility(), arena,
        from._internal_threat_lists());
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void ListThreatListsResponse::CopyFrom(const ListThreatListsResponse& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void ListThreatListsResponse::InternalSwap(ListThreatListsResponse* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  _impl_.threat_lists_.InternalSwap(&other->_impl_.threat_lists_);
}



Duration::Duration(::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Duration_globals_.class_data) {
#else
    : Super_(arena) {
#endif
  SharedCtor(arena);
  
}
Duration::Duration(
    ::google::protobuf::Arena* PROTOBUF_NULLABLE arena, const Duration& from)
#if defined(PROTOBUF_CUSTOM_VTABLE)
    : Super_(arena, &Duration_globals_.class_data),
#else   
    : Super_(arena),
#endif  
      _impl_(from._impl_) {
  _internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}
PROTOBUF_NDEBUG_INLINE Duration::Impl_::Impl_(
    [[maybe_unused]] ::google::protobuf::internal::InternalVisibility visibility,
    [[maybe_unused]] ::google::protobuf::Arena* PROTOBUF_NULLABLE arena)
     {}

inline void Duration::SharedCtor(::_pb::Arena* PROTOBUF_NULLABLE arena) {
  new (&_impl_) Impl_(internal_visibility(), arena);
  ::memset(reinterpret_cast<char*>(&_impl_) +
               offsetof(Impl_, seconds_),
           0,
           offsetof(Impl_, nanos_) -
               offsetof(Impl_, seconds_) +
               sizeof(Impl_::nanos_));
}
Duration::~Duration() {
  
  SharedDtor(*this);
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE void Duration::SharedDtor(
    MessageLite& self) {
  Duration& this_ = static_cast<Duration&>(self);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  this_._internal_metadata_.Delete<::std::string>();
  ABSL_DCHECK(!::_pbi::HasArena(this_));
  this_._impl_.~Impl_();
}

PROTOBUF_ATTRIBUTE_WEAK const ::google::protobuf::internal::ClassData* PROTOBUF_NONNULL
Duration::GetClassData() const {
  return &Duration_globals_.class_data;
}
PROTOBUF_NO_CUSTOM_VTABLE_INLINE
void Duration::Clear(MessageLite& base) {
  Duration& this_ = static_cast<Duration&>(base);

  
  ::google::protobuf::internal::TSanWrite(&this_._impl_);
  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    ::memset(&this_._impl_.seconds_, 0,
             static_cast<::size_t>(
                 reinterpret_cast<char*>(&this_._impl_.nanos_) -
                 reinterpret_cast<char*>(&this_._impl_.seconds_)) +
                 sizeof(_impl_.nanos_));
  }
  this_._impl_._has_bits_.Clear();
  this_._internal_metadata_.Clear<::std::string>();
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
PROTOBUF_NOINLINE void Duration::Clear() { Clear(*this); }
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::uint8_t* PROTOBUF_NULLABLE Duration::_InternalSerialize(
    const ::google::protobuf::MessageLite& base, ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) {
  const Duration& this_ = static_cast<const Duration&>(base);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    this_.CheckHasBitConsistency();
  }
  
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt64ToArrayWithField<1>(
              stream, this_._internal_seconds(), target);
    }

    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      target =
          ::google::protobuf::internal::WireFormatLite::WriteInt32ToArrayWithField<2>(
              stream, this_._internal_nanos(), target);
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
::uint8_t* PROTOBUF_NULLABLE Duration::_InternalSerialize(
    ::uint8_t* PROTOBUF_NULLABLE target,
    ::google::protobuf::io::EpsCopyOutputStream* PROTOBUF_NONNULL stream) const {
  return _InternalSerialize(*this, target, stream);
}
#endif  

PROTOBUF_NO_CUSTOM_VTABLE_INLINE
::size_t Duration::ByteSizeLong(const MessageLite& base) {
  const Duration& this_ = static_cast<const Duration&>(base);
  
  ::size_t total_size = 0;

  ::uint32_t cached_has_bits [[maybe_unused]] = 0;

  ::_pbi::Prefetch5LinesFrom7Lines(&this_);
  cached_has_bits = this_._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      total_size += ::_pbi::WireFormatLite::Int64SizePlusOne(
          this_._internal_seconds());
    }
    
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      total_size += ::_pbi::WireFormatLite::Int32SizePlusOne(
          this_._internal_nanos());
    }
  }
  if (ABSL_PREDICT_FALSE(this_._internal_metadata_.have_unknown_fields())) {
    total_size += this_._internal_metadata_.unknown_fields<::std::string>(::google::protobuf::internal::GetEmptyString).size();
  }
  this_._impl_._cached_size_.Set(::_pbi::ToCachedSize(total_size));
  return total_size;
}
#if !defined(PROTOBUF_CUSTOM_VTABLE)
::size_t Duration::ByteSizeLong() const { return ByteSizeLong(*this); }
#endif  

void Duration::MergeImpl(::google::protobuf::MessageLite& to_msg,
                      const ::google::protobuf::MessageLite& from_msg) {
  Duration& this_ = static_cast<Duration&>(to_msg);
  auto& from = static_cast<const Duration&>(from_msg);
  if constexpr (::_pbi::DebugHardenCheckHasBitConsistency()) {
    from.CheckHasBitConsistency();
  }
  
  ABSL_DCHECK_NE(&from, &this_);
  ::uint32_t cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = from._impl_._has_bits_[0];
  if (BatchCheckHasBit(cached_has_bits, 0xffffffffU)) {
    if (CheckHasBit(cached_has_bits, 0x00000001U)) {
      this_._impl_.seconds_ = from._impl_.seconds_;
    }
    if (CheckHasBit(cached_has_bits, 0x00000002U)) {
      this_._impl_.nanos_ = from._impl_.nanos_;
    }
  }
  this_._impl_._has_bits_[0] |= cached_has_bits;
  this_._internal_metadata_.MergeFrom<::std::string>(
      from._internal_metadata_);
}

void Duration::CopyFrom(const Duration& from) {
  
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}


void Duration::InternalSwap(Duration* PROTOBUF_RESTRICT PROTOBUF_NONNULL other) {
  using ::std::swap;
  _internal_metadata_.InternalSwap(&other->_internal_metadata_);
  swap(_impl_._has_bits_[0], other->_impl_._has_bits_[0]);
  ::google::protobuf::internal::memswap<
      PROTOBUF_FIELD_OFFSET(Duration, _impl_.nanos_)
      + sizeof(Duration::_impl_.nanos_)
      - PROTOBUF_FIELD_OFFSET(Duration, _impl_.seconds_)>(
          reinterpret_cast<char*>(&_impl_.seconds_),
          reinterpret_cast<char*>(&other->_impl_.seconds_));
}


}  
}  
namespace google {
namespace protobuf {
}  
}  

#include "google/protobuf/port_undef.inc"

