



#ifndef EXTENT_H
#define EXTENT_H

#include "mozjemalloc_types.h"

#include "BaseAlloc.h"
#include "RedBlackTree.h"




struct arena_t;

enum ChunkType {
  UNKNOWN_CHUNK,
  ZEROED_CHUNK,    
  ARENA_CHUNK,     
  HUGE_CHUNK,      
  RECYCLED_CHUNK,  
};


template <typename T>
struct ExtentNodeBase : public BaseAllocClass {
  
  RedBlackTreeNode<T> mLinkByAddr;

  
  void* mAddr;

  
  size_t mSize;
};

template <typename T>
struct ExtentTreeTrait {
  static RedBlackTreeNode<T>& GetTreeNode(T* aThis) {
    return aThis->mLinkByAddr;
  }

  static inline Order Compare(T* aNode, T* aOther) {
    return CompareAddr(aNode->mAddr, aOther->mAddr);
  }

  using SearchKey = void*;

  static inline Order Compare(SearchKey aKey, T* aOther) {
    
    return CompareAddr(aKey, aOther->mAddr);
  }
};

#endif 
