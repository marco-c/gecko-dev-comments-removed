



#ifndef EXTENT_H
#define EXTENT_H

#include "mozjemalloc_types.h"

#include "BaseAlloc.h"
#include "RedBlackTree.h"

#include "mozilla/UniquePtr.h"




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

struct RecycleNode : public ExtentNodeBase<RecycleNode> {
  
  RedBlackTreeNode<RecycleNode> mLinkBySize;

  
  ChunkType mChunkType;
};

struct HugeNode : public ExtentNodeBase<HugeNode> {
  
  
  arena_id_t mArenaId;

  
  arena_t* mArena;
};

struct RecycledNodeSizeTrait {
  static RedBlackTreeNode<RecycleNode>& GetTreeNode(RecycleNode* aThis) {
    return aThis->mLinkBySize;
  }

  static inline Order Compare(RecycleNode* aNode, RecycleNode* aOther) {
    Order ret = CompareInt(aNode->mSize, aOther->mSize);
    return (ret != Order::eEqual) ? ret
                                  : CompareAddr(aNode->mAddr, aOther->mAddr);
  }

  using SearchKey = size_t;

  
  
  
  static inline Order Compare(SearchKey aKey, RecycleNode* aOther) {
    Order ret = CompareInt(aKey, aOther->mSize);
    return (ret != Order::eEqual) ? ret : Order::eLess;
  }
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

struct HugeNodeBoundsTrait : public ExtentTreeTrait<HugeNode> {
  static inline Order CompareBounds(void* aKey, HugeNode* aNode) {
    uintptr_t key_addr = reinterpret_cast<uintptr_t>(aKey);
    uintptr_t node_addr = reinterpret_cast<uintptr_t>(aNode->mAddr);
    size_t node_size = aNode->mSize;

    
    if (node_addr <= key_addr && key_addr < node_addr + node_size) {
      return Order::eEqual;
    }

    return CompareAddr(aKey, aNode->mAddr);
  }

  static inline Order Compare(HugeNode* aKey, HugeNode* aNode) {
    return CompareBounds(aKey->mAddr, aNode);
  }
  static inline Order Compare(void* aKey, HugeNode* aNode) {
    return CompareBounds(aKey, aNode);
  }
};

using UniqueBaseNode = mozilla::UniquePtr<RecycleNode>;

#endif 
