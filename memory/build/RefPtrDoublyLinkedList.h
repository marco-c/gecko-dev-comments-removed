



#ifndef REF_PTR_DOUBLY_LINKED_LIST_H
#define REF_PTR_DOUBLY_LINKED_LIST_H

#include "mozilla/DoublyLinkedList.h"
#include "mozilla/RefPtr.h"

namespace mozilla {

template <typename T, typename ElementAccess>
class DoublyLinkedList<RefPtr<T>, ElementAccess>
    : private DoublyLinkedList<T, ElementAccess> {
 public:
  using Iterator = DoublyLinkedList<T, ElementAccess>::Iterator;
  using DoublyLinkedList<T, ElementAccess>::begin;
  using DoublyLinkedList<T, ElementAccess>::cbegin;
  using DoublyLinkedList<T, ElementAccess>::end;
  using DoublyLinkedList<T, ElementAccess>::cend;
  using DoublyLinkedList<T, ElementAccess>::isEmpty;
  using DoublyLinkedList<T, ElementAccess>::ElementProbablyInList;

  
  
  void remove(T* aElm) {
    DoublyLinkedList<T, ElementAccess>::remove(aElm);
    aElm->Release();
  }

  void pushBack(T* aElm) {
    aElm->AddRef();
    DoublyLinkedList<T, ElementAccess>::pushBack(aElm);
  }
  void pushFront(T* aElm) {
    aElm->AddRef();
    DoublyLinkedList<T, ElementAccess>::pushFront(aElm);
  }
};

};  

#endif 
