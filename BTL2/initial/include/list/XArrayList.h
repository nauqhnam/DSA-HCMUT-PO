/*
 * File:   XArrayList.h
 */
#ifndef XARRAYLIST_H
#define XARRAYLIST_H
#include "list/IList.h"
#include <memory.h>
#include <sstream>
#include <iostream>
#include <type_traits>
using namespace std;
 
 template <class T>
 class XArrayList : public IList<T>
 {
 public:
     class Iterator; // forward declaration
     void sort(bool (*comparator)(const T&, const T&));
     T& operator[](int index);
 protected:
     T *data;                                 // dynamic array to store the list's items
     int capacity;                            // size of the dynamic array
     int count;                               // number of items stored in the array
     bool (*itemEqual)(T &lhs, T &rhs);       // function pointer: test if two items (type: T&) are equal or not
     void (*deleteUserData)(XArrayList<T> *); // function pointer: be called to remove items (if they are pointer type)
 
 public:
     XArrayList(
         void (*deleteUserData)(XArrayList<T> *) = 0,
         bool (*itemEqual)(T &, T &) = 0,
         int capacity = 10);
     XArrayList(const XArrayList<T> &list);
     XArrayList<T> &operator=(const XArrayList<T> &list);
     ~XArrayList();
 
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
 
 
 
     // Inherit from IList: BEGIN
 
     void println(string (*item2str)(T &) = 0)
     {
         cout << toString(item2str) << endl;
     }
     void setDeleteUserDataPtr(void (*deleteUserData)(XArrayList<T> *) = 0)
     {
         this->deleteUserData = deleteUserData;
     }
 
     Iterator begin()
     {
         return Iterator(this, 0);
     }
     Iterator end()
     {
         return Iterator(this, count);
     }
 
     /** free:
      * if T is pointer type:
      *     pass THE address of method "free" to XArrayList<T>'s constructor:
      *     to:  remove the user's data (if needed)
      * Example:
      *  XArrayList<Point*> list(&XArrayList<Point*>::free);
      *  => Destructor will call free via function pointer "deleteUserData"
      */
     static void free(XArrayList<T> *list)
     {
         typename XArrayList<T>::Iterator it = list->begin();
         while (it != list->end())
         {
             delete *it;
             it++;
         }
     }
     XArrayList<IList<T>*>* pMatrix;
 protected:
     void checkIndex(int index);
     void ensureCapacity(int index); 
 
     /** equals:
      * if T: primitive type:
      *      indexOf, contains: will use native operator ==
      *      to: compare two items of T type
      * if T: object type:
      *      indexOf, contains: will use native operator ==
      *      to: compare two items of T type
      *      Therefore, class of type T MUST override operator ==
      * if T: pointer type:
      *      indexOf, contains: will use function pointer "itemEqual"
      *      to: compare two items of T type
      *      Therefore:
      *      (1): must pass itemEqual to the constructor of XArrayList
      *      (2): must define a method for comparing
      *           the content pointed by two pointers of type T
      *          See: definition of "equals" of class Point for more detail
      */
     static bool equals(T &lhs, T &rhs, bool (*itemEqual)(T &, T &))
     {
         if (itemEqual == 0)
             return lhs == rhs;
         else
             return itemEqual(lhs, rhs);
     }
 
     void copyFrom(const XArrayList<T> &list);
 
     void removeInternalData();
 
     //////////////////////////////////////////////////////////////////////
     ////////////////////////  INNER CLASSES DEFNITION ////////////////////
     //////////////////////////////////////////////////////////////////////
 public:
     // Iterator: BEGIN
     class Iterator
     {
     private:
         int cursor;
         XArrayList<T> *pList;
 
     public:
         Iterator(XArrayList<T> *pList = 0, int index = 0)
         {
             this->pList = pList;
             this->cursor = index;
         }
         Iterator &operator=(const Iterator &iterator)
         {
             cursor = iterator.cursor;
             pList = iterator.pList;
             return *this;
         }
         void remove(void (*removeItemData)(T) = 0)
         {
             T item = pList->removeAt(cursor);
             if (removeItemData != 0)
                 removeItemData(item);
             cursor -= 1; 
         }
 
         T &operator*()
         {
             return pList->data[cursor];
         }
         bool operator!=(const Iterator &iterator)
         {
             return cursor != iterator.cursor;
         }
         // Prefix ++ overload
         Iterator &operator++()
         {
             this->cursor++;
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
     // Iterator: END
 };
 
 //////////////////////////////////////////////////////////////////////
 ////////////////////////     METHOD DEFNITION      ///////////////////
 //////////////////////////////////////////////////////////////////////
 
 template <class T>
 XArrayList<T>::XArrayList(
     void (*deleteUserData)(XArrayList<T> *),
     bool (*itemEqual)(T &, T &),
     int capacity)
 {
     this->deleteUserData = deleteUserData;
     this->itemEqual = itemEqual;
     this->capacity = capacity;
     count = 0;
     this->data = new T[capacity];
 }
 
 template <class T>
 void XArrayList<T>::copyFrom(const XArrayList<T> &list)
 {
    
    this->capacity = list.capacity;
    this->count = list.count;
    this->itemEqual = list.itemEqual;
    this->deleteUserData = list.deleteUserData;
 
    this->data = new T[this->capacity];
 
     for (int i = 0; i < count; ++i)
     {
         data[i] = list.data[i];
     }
 }
 
 
 template <class T>
 void XArrayList<T>::removeInternalData() 
 {
     if (deleteUserData != nullptr) {
         deleteUserData(this);  
     }
     if (data != nullptr) {
         delete[] data;
         data = nullptr;
     }
     count = 0;
     capacity = 0;
 }
 
 template <class T>
 XArrayList<T>::XArrayList(const XArrayList<T> &list) 
 {
     capacity = list.capacity;
     count = list.count;
     data = new T[capacity];
     for (int i = 0; i < count; i++) {
         data[i] = list.data[i];
     }
 }
 
 template <class T>
 XArrayList<T> &XArrayList<T>::operator=(const XArrayList<T> &list) 
 {
     if (this != &list) { 
         delete[] data;  
         capacity = list.capacity;
         count = list.count;
         data = new T[capacity];
         for (int i = 0; i < count; i++) {
             data[i] = list.data[i];
         }
     }
     return *this;
 }
 
 
 template <class T>
 XArrayList<T>::~XArrayList()
 {
     delete[] data;
 }
 
 template <class T>
 void XArrayList<T>::add(T e) {
     ensureCapacity(count + 1);
     data[count++] = e;
 }
 
 template<class T>
 void XArrayList<T>::add(int index, T e) {
    
      if (index < 0 || index > count) {
         throw std::out_of_range("the input index is out of range!");
     }
     ensureCapacity(count + 1);
     for (int i = count; i > index; i--) {
         data[i] = data[i - 1];
     }
     data[index] = e;
     count++;
 }
 
 template<class T>
 T XArrayList<T>::removeAt(int index) 
 {
     if (index < 0 || index >= count)
         throw std::out_of_range("index is out of range");
     
     T tmp = data[index];
     for (int i = index; i < count - 1; i++) {
         data[i] = data[i + 1];        
     }
     --count;
     return tmp;
 }
 
 
 template <class T>
 bool XArrayList<T>::removeItem(T item, void (*removeItemData)(T))
 {
     int index_I = -1;
     for (int i = 0; i < count; i++) {
         if (data[i] == item) {
             index_I = i;
             break;
         }
     }
 
     if (index_I != -1) {
         removeItemData(data[index_I]);
         removeAt(index_I);
         return true;
     } else {
         return false;
     }
 }
 
 template <class T>
 bool XArrayList<T>::empty()
 {
     return count == 0;
 }
 
 template <class T>
 int XArrayList<T>::size()
 {
     return count;
 }
 
 template<class T>
 void XArrayList<T>::clear() 
 {
     if (data != nullptr) {
         delete[] data;
     }
     data = nullptr;
     count = 0;
     capacity = 5;
     data = new T[capacity];
 }
 
 template <class T>
 T &XArrayList<T>::get(int index) 
 {
     if (count < 0 || count <= index) {
         throw std::out_of_range("Index is out of range");
     }
     return data[index];
 }
 
 template <class T>
 int XArrayList<T>::indexOf(T item) {
     for (int i = 0; i < count; i++) {
         if (equals(data[i], item, itemEqual)) {
             return i;
         }
     }
     return -1;
 }
 
 template <class T>
 bool XArrayList<T>::contains(T item) {
     return indexOf(item) != -1;
 }
 
 
 template <class T>
string XArrayList<T>::toString(string (*item2str)(T &)) {
    string result = "[";
    for (int i = 0; i < size(); ++i) { 
        if (item2str != nullptr) {
            result += item2str(data[i]); // Use the custom function if provided
        } else {
            stringstream ss;
            // Special handling for std::pair
            if constexpr (std::is_same<T, std::pair<char, int>>::value) {
                ss << "(" << data[i].first << ", " << data[i].second << ")";
            } else {
                ss << data[i]; // Default behavior for other types
            }
            result += ss.str();
        }
        if (i < size() - 1) { 
            result += ", ";
        }
    }
    result += "]";
    return result;
}

 
 
 
 
 //////////////////////////////////////////////////////////////////////
 //////////////////////// (private) METHOD DEFNITION //////////////////
 //////////////////////////////////////////////////////////////////////
 template <class T>
 void XArrayList<T>::checkIndex(int index) 
 {
     if (index < 0 || index >= count) {
         throw std::out_of_range("Index is out of range");
     }
 }
 
 
 template<class T>
 void XArrayList<T>::ensureCapacity(int cap){
     if(cap>capacity){
         int new_capacity = static_cast<int>(capacity * 1.5);
         T* new_data = new T[new_capacity];
         for(int i=0; i<count; i++){
             new_data[i]=data[i];
         }
         delete[] data;
         data = new_data;
         capacity = new_capacity;
     }
 }

 template <typename T>
 void XArrayList<T>::sort(bool (*comparator)(const T&, const T&)) {
     for (int i = 0; i < count - 1; ++i) {
         for (int j = 0; j < count - i - 1; ++j) {
             if (comparator(data[j + 1], data[j])) {
                 T temp = data[j];
                 data[j] = data[j + 1];
                 data[j + 1] = temp; // No std::swap, pure manual swapping
             }
         }
     }
 }
 
 
 template <typename T>
 T& XArrayList<T>::operator[](int index)
 {
     // Kiểm tra chỉ số có hợp lệ không
     if (index < 0 || index >= count) {
         throw std::out_of_range("Index out of range");
     }
     return data[index];  // Trả về phần tử tại chỉ số index
 }
 
 
 #endif /* XARRAYLIST_H */
 