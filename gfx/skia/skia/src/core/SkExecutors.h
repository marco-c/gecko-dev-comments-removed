






#ifndef SkExecutors_DEFINED
#define SkExecutors_DEFINED

#include "include/core/SkExecutor.h"
#include "include/core/SkTypes.h"

#include <memory>

template <typename ExecutorType>
class SkExecutors {
public:
    
    static std::unique_ptr<ExecutorType> MakeFIFOThreadPool(int threads = 0,
                                                            bool allowBorrowing = true);
    static std::unique_ptr<ExecutorType> MakeLIFOThreadPool(int threads = 0,
                                                            bool allowBorrowing = true);

    
    
    
    
    
    static std::unique_ptr<ExecutorType> MakeMultiListFIFOThreadPool(int numWorkLists,
                                                                     int threads = 0,
                                                                     bool allowBorrowing = true);
    static std::unique_ptr<ExecutorType> MakeMultiListLIFOThreadPool(int numWorkLists,
                                                                     int threads = 0,
                                                                     bool allowBorrowing = true);

    
    static ExecutorType& GetDefault();
    static void SetDefault(ExecutorType*);  

    
    
    struct Enabler {
        explicit Enabler(int threads = -1);  
        ~Enabler();
        std::unique_ptr<ExecutorType> fThreadPool;
    };

private:
    SkExecutors() = delete;

    static ExecutorType* gDefaultExecutor;
};

using SkFunctionalExecutors = SkExecutors<SkFunctionalExecutor>;
using SkCallbackExecutors = SkExecutors<SkCallbackExecutor>;

#endif 
