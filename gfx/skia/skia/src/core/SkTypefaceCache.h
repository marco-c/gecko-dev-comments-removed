








#ifndef SkTypefaceCache_DEFINED
#define SkTypefaceCache_DEFINED

#include "include/core/SkRefCnt.h"
#include "include/core/SkTypeface.h"
#include "include/private/SkTArray.h"

#include <atomic>
#include <cstdint>
#include <optional>

class SkTypefaceCache {
public:
    SkTypefaceCache();

    




    typedef bool(*FindProc)(SkTypeface*, void* context);

    



    void add(sk_sp<SkTypeface>);

    




    sk_sp<SkTypeface> findByProcAndRef(FindProc proc, void* ctx) const;

    





    void purgeAll();

    



    static SkTypefaceID NewTypefaceID();

    




    static std::optional<SkTypefaceID> NextTypefaceID(std::atomic<uint64_t>* counter);

    

    static void Add(sk_sp<SkTypeface>);
    static sk_sp<SkTypeface> FindByProcAndRef(FindProc proc, void* ctx);
    static void PurgeAll();

    


    static void Dump();

private:
    static SkTypefaceCache& Get();

    void purge(int count);

    skia_private::TArray<sk_sp<SkTypeface>> fTypefaces;
};

#endif
