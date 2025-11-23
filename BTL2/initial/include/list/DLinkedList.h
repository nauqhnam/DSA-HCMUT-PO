/*
 * File:   DLinkedList.h
 */

 #ifndef DLINKEDLIST_H
 #define DLINKEDLIST_H
 
 #include "list/IList.h"
 
 #include <sstream>
 #include <iostream>
 #include <type_traits>
 using namespace std;
 
 template <class T>
 class DLinkedList : public IList<T>
 {
 public:
     class Node;        
     class Iterator;     
     class BWDIterator; 
 
 protected:
     Node *head; 
     Node *tail; 
     int count;
     bool (*itemEqual)(T &lhs, T &rhs);        
     void (*deleteUserData)(DLinkedList<T> *); 
 
 public:
     DLinkedList(
         void (*deleteUserData)(DLinkedList<T> *) = 0,
         bool (*itemEqual)(T &, T &) = 0);
     DLinkedList(const DLinkedList<T> &list);
     DLinkedList<T> &operator=(const DLinkedList<T> &list);
     ~DLinkedList();
 
     // Inherit from IList: BEGIN
     void add(T e);
     void add(int index, T e);
     T removeAt(int index);
     bool removeItem(T item, void (*removeItemData)(T) = 0);
     bool empty();
     int size();
     void clear();
     T &get(int index);
     int indexOf(T item);
     bool contains(T item);
     string toString(string (*item2str)(T &) = 0);
   
 
     void println(string (*item2str)(T &) = 0)
     {
         cout << toString(item2str) << endl;
     }
     void setDeleteUserDataPtr(void (*deleteUserData)(DLinkedList<T> *) = 0)
     {
         this->deleteUserData = deleteUserData;
     }
 
     bool contains(T array[], int size)
     {
         int idx = 0;
         for (DLinkedList<T>::Iterator it = begin(); it != end(); it++)
         {
             if (!equals(*it, array[idx++], this->itemEqual))
                 return false;
         }
         return true;
     }
 
     /*
      * free(DLinkedList<T> *list):
      *  + to remove user's data (type T, must be a pointer type, e.g.: int*, Point*)
      *  + if users want a DLinkedList removing their data,
      *      he/she must pass "free" to constructor of DLinkedList
      *      Example:
      *      DLinkedList<T> list(&DLinkedList<T>::free);
      */
     static void free(DLinkedList<T> *list)
     {
         typename DLinkedList<T>::Iterator it = list->begin();
         while (it != list->end())
         {
             delete *it;
             it++;
         }
     }
 
     /* begin, end and Iterator helps user to traverse a list forwardly
      * Example: assume "list" is object of DLinkedList
 
      DLinkedList<char>::Iterator it;
      for(it = list.begin(); it != list.end(); it++){
             char item = *it;
             std::cout << item; //print the item
      }
      */
     Iterator begin()
     {
         return Iterator(this, true);
     }
     Iterator end()
     {
         return Iterator(this, false);
     }
 
     /* last, beforeFirst and BWDIterator helps user to traverse a list backwardly
      * Example: assume "list" is object of DLinkedList
 
      DLinkedList<char>::BWDIterator it;
      for(it = list.last(); it != list.beforeFirst(); it--){
             char item = *it;
             std::cout << item; //print the item
      }
      */
     BWDIterator bbegin()
     {
         return BWDIterator(this, true);
     }
     BWDIterator bend()
     {
         return BWDIterator(this, false);
     }
 
 protected:
     static bool equals(T &lhs, T &rhs, bool (*itemEqual)(T &, T &))
     {
         if (itemEqual == 0)
             return lhs == rhs;
         else
             return itemEqual(lhs, rhs);
     }
     void copyFrom(const DLinkedList<T> &list);
     void removeInternalData();
     Node *getPreviousNodeOf(int index);
 
     //////////////////////////////////////////////////////////////////////
     ////////////////////////  INNER CLASSES DEFNITION ////////////////////
     //////////////////////////////////////////////////////////////////////
 public:
     class Node
     {
     public:
         T data;
         Node *next;
         Node *prev;
         friend class DLinkedList<T>;
 
     public:
         Node(Node *next = 0, Node *prev = 0)
         {
             this->next = next;
             this->prev = prev;
         }
         Node(T data, Node *next = 0, Node *prev = 0)
         {
             this->data = data;
             this->next = next;
             this->prev = prev;
         }
     };
 
     //////////////////////////////////////////////////////////////////////
     class Iterator
     {
     private:
         DLinkedList<T> *pList;
         Node *pNode;
 
     public:
         Iterator(DLinkedList<T> *pList = 0, bool begin = true)
         {
             if (begin)
             {
                 if (pList != 0)
                     this->pNode = pList->head->next;
                 else
                     pNode = 0;
             }
             else
             {
                 if (pList != 0)
                     this->pNode = pList->tail;
                 else
                     pNode = 0;
             }
             this->pList = pList;
         }
 
         Iterator &operator=(const Iterator &iterator)
         {
             this->pNode = iterator.pNode;
             this->pList = iterator.pList;
             return *this;
         }
         void remove(void (*removeItemData)(T) = 0)
         {
             pNode->prev->next = pNode->next;
             pNode->next->prev = pNode->prev;
             Node *pNext = pNode->prev; 
             if (removeItemData != 0)
                 removeItemData(pNode->data);
             delete pNode;
             pNode = pNext;
             pList->count -= 1;
         }
 
         T &operator*()
         {
             return pNode->data;
         }
         bool operator!=(const Iterator &iterator)
         {
             return pNode != iterator.pNode;
         }
         // Prefix ++ overload
         Iterator &operator++()
         {
             pNode = pNode->next;
             return *this;
         }
         // Postfix ++ overload
         Iterator operator++(int)
         {
             Iterator iterator = *this;
             ++*this;
             return iterator;
         }
     };
 
     // Backward Iterator
     class BWDIterator
     {
     private:
         DLinkedList<T> *pList;
         Node *pNode;
 
     public:
         BWDIterator(DLinkedList<T> *pList = 0, bool last = true)
         {
             if (last)
             {
                 if (pList != 0)
                     this->pNode = pList->tail->prev;
                 else
                     pNode = 0;
             }
             else
             {
                 if (pList != 0)
                     this->pNode = pList->head;
                 else
                     pNode = 0;
             }
             this->pList = pList;
         }
 
         BWDIterator &operator=(const BWDIterator &iterator)
         {
             this->pNode = iterator.pNode;
             this->pList = iterator.pList;
             return *this;
         }
         void remove(void (*removeItemData)(T) = 0)
         {
             pNode->prev->next = pNode->next;
             pNode->next->prev = pNode->prev;
             Node *pNext = pNode->next;
             if (removeItemData != 0)
                 removeItemData(pNode->data);
             delete pNode;
             pNode = pNext;
             pList->count -= 1;
         }
 
         T &operator*()
         {
             return pNode->data;
         }
         bool operator!=(const BWDIterator &iterator)
         {
             return pNode != iterator.pNode;
         }
         // Prefix -- overload
         BWDIterator &operator--()
         {
             pNode = pNode->prev;
             return *this;
         }
         // Postfix -- overload
         BWDIterator operator--(int)
         {
             BWDIterator iterator = *this;
             --*this;
             return iterator;
         }
     };
 };
 //////////////////////////////////////////////////////////////////////
 // Define a shorter name for DLinkedList:
 
 template <class T>
 using List = DLinkedList<T>;
 
 //////////////////////////////////////////////////////////////////////
 ////////////////////////     METHOD DEFNITION      ///////////////////
 //////////////////////////////////////////////////////////////////////
 template <class T>
 DLinkedList<T>::DLinkedList(void (*deleteUserData)(DLinkedList<T> *), bool (*itemEqual)(T &, T &))
 {
     this->head = new Node(); 
     this->tail = new Node();
     this->head->next = this->tail;
     this->tail->prev = this->head;
     this->count = 0;
     this->itemEqual = itemEqual;
     this->deleteUserData = deleteUserData;
 }
 
 template <class T>
 DLinkedList<T>::DLinkedList(const DLinkedList<T> &list)
 {
 
     Node *current = list.head->next;
     while (current != list.tail)
     {
         add(current->data);
         current = current->next;
     }
 }
 
 template <class T>
 DLinkedList<T> &DLinkedList<T>::operator=(const DLinkedList<T> &list)
 {
     if (this == &list) 
         return *this;
     
     clear();
     
     this->itemEqual = list.itemEqual;
     this->deleteUserData = list.deleteUserData;
     
     Node *current = list.head->next;
     while (current != list.tail)
     {
         add(current->data);
         current = current->next;
     }
     
     return *this;
 }
 
 template <class T>
 DLinkedList<T>::~DLinkedList()
 {
     clear();
     delete head;
     delete tail;
 }
 
 template <class T>
 void DLinkedList<T>::add(T e) {
     Node* newNode = new Node(e);
     newNode->prev = tail->prev;
     newNode->next = tail;
 
     tail->prev->next = newNode;
     tail->prev = newNode;      
 
     count++;
 }
 
 
 template <class T>
 void DLinkedList<T>::add(int index, T e) {
     if (index < 0 || index > count) {
         throw std::out_of_range("Index out of range");
     }
 
     Node* newNode = new Node(e);
     Node* temp = (index == count) ? tail : getPreviousNodeOf(index)->next;
 
     newNode->next = temp;
     newNode->prev = temp->prev;
 
     temp->prev->next = newNode;
     temp->prev = newNode;
 
     count++;
 }
 
 template <class T>
 typename DLinkedList<T>::Node* DLinkedList<T>::getPreviousNodeOf(int index) {
     if (index < 0 || index >= count) {
         throw std::out_of_range("Index is out of range!");
     }
 
     Node* currentNode;
     if (index <= count / 2) {
         currentNode = head->next; 
         for (int i = 1; i < index; i++) {
             currentNode = currentNode->next;
         }
     } else {
         currentNode = tail->prev; 
         for (int i = count - 1; i >= index; i--) {
             currentNode = currentNode->prev;
         }
     }
 
     return currentNode;
 }
 
 
 template <class T>
 T DLinkedList<T>::removeAt(int index) {
     if (index < 0 || index >= count) {
         throw std::out_of_range("Index is out of range");
     }
 
     Node* toDelete = (index == count - 1) ? tail->prev : getPreviousNodeOf(index)->next;
 
     if (toDelete->prev) toDelete->prev->next = toDelete->next;
     if (toDelete->next) toDelete->next->prev = toDelete->prev;
 
     T returnData = toDelete->data;
     delete toDelete;
     count--;
     return returnData;
 }
 
 
 
 template <class T>
bool DLinkedList<T>::removeItem(T item, void (*removeItemData)(T)) {
    Node* current = head->next;
    while (current != tail) {
        if (current->data == item) {
            // Call the delete function
            if (removeItemData != nullptr) {
                removeItemData(current->data);
            }

            // Remove the node
            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete current;

            count--;
            return true;
        }
        current = current->next;
    }
    return false;
}

 
 
 template <class T>
 bool DLinkedList<T>::empty()
 {
     return count == 0;
 }
 
 template <class T>
 int DLinkedList<T>::size()
 {
     return count;
 }
 
 template <class T>
 void DLinkedList<T>::clear()
 {
     Node* current = head->next;
     while (current != tail)
     {
         Node* nextNode = current->next;
 
         delete current;  
         current = nextNode;
     }
     head->next = tail;
     tail->prev = head;
     count = 0;
 }
 
 template <class T>
 T& DLinkedList<T>::get(int index) {
     if (index < 0 || index >= count) {
         throw std::out_of_range("Index out of range");
     }
 
     Node* current = head->next; 
     for (int i = 0; i < index; i++) {
         current = current->next;
     }
 
     return current->data; 
 }
 
 template <class T>
 int DLinkedList<T>::indexOf(T item) {
     Node* current = head->next;
     int index = 0;
 
     while (current != tail) {
         if ((itemEqual && itemEqual(current->data, item)) || (!itemEqual && current->data == item)) {
             return index;
         }
         current = current->next;
         index++;
     }
     return -1;
 }
 
 template <class T>
 bool DLinkedList<T>::contains(T item) {
     return indexOf(item) != -1;
 }
 
 
 
 
 template <class T>
 string DLinkedList<T>::toString(string (*item2str)(T &))
 {
     stringstream ss;
     ss << "[";
     
     for (Node *current = head->next; current != tail; current = current->next)
     {
         if (item2str != 0)
             ss << item2str(current->data);
         else
             ss << current->data;
         
         if (current->next != tail)
             ss << ", ";
     }
     
     ss << "]";
     return ss.str();
 }
 
 template <class T>
 void DLinkedList<T>::copyFrom(const DLinkedList<T> &list) {
     clear();
     this->itemEqual = list.itemEqual;
     this->deleteUserData = list.deleteUserData;
     
     Node* current = list.head->next;
     while (current != list.tail) {
         add(current->data);  
         current = current->next;
     }
 }
 
 
 template <class T>
 void DLinkedList<T>::removeInternalData()
 {
     Node *current = head->next;
     while (current != tail)
     {
         Node *nextNode = current->next;
         if (deleteUserData != nullptr)
             deleteUserData(current->data);
         delete current;
         current = nextNode;
     }
     head->next = tail;
     tail->prev = head;
     count = 0;
 }
 
 
 #endif /* DLINKEDLIST_H */
 