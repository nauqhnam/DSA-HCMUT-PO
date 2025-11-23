#ifndef XMAP_H
#define XMAP_H
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <memory.h>
using namespace std;

#include "list/DLinkedList.h"
#include "hash/IMap.h"

/*
 * xMap<K, V>:
 *  + K: key type
 *  + V: value type
 *  For example:
 *      xMap<string, int>: map from string to int
 */
template <class K, class V>
class xMap : public IMap<K, V>
{
public:
    class Entry; // forward declaration

protected:
    DLinkedList<Entry *> *table; // array of DLinkedList objects
    int capacity;                // size of table
    int count;                   // number of entries stored hash-map
    float loadFactor;            // define max number of entries can be stored (< (loadFactor * capacity))

    int (*hashCode)(K &, int);          // hasCode(K key, int tableSize): tableSize means capacity
    bool (*keyEqual)(K &, K &);         // keyEqual(K& lhs, K& rhs): test if lhs == rhs
    bool (*valueEqual)(V &, V &);       // valueEqual(V& lhs, V& rhs): test if lhs == rhs
    void (*deleteKeys)(xMap<K, V> *);   // deleteKeys(xMap<K,V>* pMap): delete all keys stored in pMap
    void (*deleteValues)(xMap<K, V> *); // deleteValues(xMap<K,V>* pMap): delete all values stored in pMap

public:
    xMap(
        int (*hashCode)(K &, int), // require
        float loadFactor = 0.75f,
        bool (*valueEqual)(V &, V &) = 0,
        void (*deleteValues)(xMap<K, V> *) = 0,
        bool (*keyEqual)(K &, K &) = 0,
        void (*deleteKeys)(xMap<K, V> *) = 0);
        
    xMap(const xMap<K, V> &map);                  // copy constructor
    xMap<K, V> &operator=(const xMap<K, V> &map); // assignment operator
    ~xMap();
    static void deleteKeyWrapper(Entry* entry);
    static void deleteKeyInMap(K key);    
    // Inherit from IMap:BEGIN
    V put(K key, V value);
    V &get(K key) override;
    V remove(K key, void (*deleteKeyInMap)(K) = 0);
    bool remove(K key, V value, void (*deleteKeyInMap)(K) = 0, void (*deleteValueInMap)(V) = 0);
    bool containsKey(K key);
    bool containsValue(V value);
    bool empty();
    int size();
    void clear();
    string toString(string (*key2str)(K &) = 0, string (*value2str)(V &) = 0);
    DLinkedList<K> keys();
    DLinkedList<V> values();
    DLinkedList<int> clashes();
    // Inherit from IMap:END

    // Show map on screen: need to convert key to string (key2str) and value2str
    void println(string (*key2str)(K &) = 0, string (*value2str)(V &) = 0)
    {
        cout << this->toString(key2str, value2str) << endl;
    }
    int getCapacity()
    {
        return capacity;
    }

    ///////////////////////////////////////////////////
    // STATIC METHODS: BEGIN
    //      * Used to create xMap objects
    ///////////////////////////////////////////////////
    /*
     * sample hash function for keys of types integer and string:
     */
    static int simpleHash(K& key, int capacity){
        return key % capacity;
    }
    static int intKeyHash(int &key, int capacity)
    {
        return key % capacity;
    }
    static int stringKeyHash(string &key, int capacity)
    {
        long long int sum = 0;
        for (int idx = 0; idx < key.length(); idx++)
            sum += key[idx];
        return sum % capacity;
    }
/*
 * freeKey(xMap<K,V> *pMap):
 *  Purpose: a typical function for deleting keys stored in map
 *  WHEN to use:
 *      1. K is a pointer type; AND
 *      2. Users need xMap to free keys
 */
static void freeKey(xMap<K, V> *pMap)
{
    for (int idx = 0; idx < pMap->capacity; idx++)
    {
        // Sử dụng tham chiếu thay vì sao chép
        DLinkedList<Entry *> &list = pMap->table[idx];
        
        for (auto pEntry : list)
        {
            // Chỉ xóa nếu key là con trỏ
            if constexpr (std::is_pointer_v<K>) {
                delete pEntry->key;
            }
        }
    }
}

/*
 * freeValue(xMap<K,V> *pMap):
 *  Purpose: a typical function for deleting values stored in map
 *  WHEN to use:
 *      1. V is a pointer type; AND
 *      2. Users need xMap to free values
 */
static void freeValue(xMap<K, V> *pMap)
{
    for (int idx = 0; idx < pMap->capacity; idx++)
    {
        // Sử dụng tham chiếu thay vì sao chép
        DLinkedList<Entry *> &list = pMap->table[idx];
        
        for (auto pEntry : list)
        {
            // Chỉ xóa nếu value là con trỏ
            if constexpr (std::is_pointer_v<V>) {
                delete pEntry->value;
            }
        }
    }
}

    /*
     * deleteEntry(Entry* ptr): a function pointer to delete pointer to Entry
     */
    static void deleteEntry(Entry *ptr)
    {
        delete ptr;
    }
    ///////////////////////////////////////////////////
    // STATIC METHODS: END
    //      * Used to create xMap objects
    ///////////////////////////////////////////////////

protected:
    ////////////////////////////////////////////////////////
    ////////////////////////  UTILITIES ////////////////////
    ////////////////////////////////////////////////////////
    void ensureLoadFactor(int minCapacity);
    // future version:
    //   should add a method to trim table shorter when removing key (and value)
    void rehash(int newCapacity);
    void removeInternalData();
    void copyMapFrom(const xMap<K, V> &map);
    void moveEntries(
        DLinkedList<Entry *> *oldTable, int oldCapacity,
        DLinkedList<Entry *> *newTable, int newCapacity);

    /*
     * keyEQ(K& lhs, K& rhs): verify the equality of two keys
     */
    bool keyEQ(K &lhs, K &rhs)
    {
        if (keyEqual != 0)
            return keyEqual(lhs, rhs);
        else
            return lhs == rhs;
    }
    /*
     *  valueEQ(V& lhs, V& rhs): verify the equality of two values
     */
    bool valueEQ(V &lhs, V &rhs)
    {
        if (valueEqual != 0)
            return valueEqual(lhs, rhs);
        else
            return lhs == rhs;
    }

    //////////////////////////////////////////////////////////////////////
    ////////////////////////  INNER CLASSES DEFNITION ////////////////////
    //////////////////////////////////////////////////////////////////////
public:
    // Entry: BEGIN
    class Entry
    {
    private:
        K key;
        V value;
        friend class xMap<K, V>;

    public:
        Entry(K key, V value)
        {
            this->key = key;
            this->value = value;
        }
    };
    // Entry: END
};

//////////////////////////////////////////////////////////////////////
////////////////////////     METHOD DEFNITION      ///////////////////
//////////////////////////////////////////////////////////////////////
template <class K, class V>
void xMap<K, V>::deleteKeyWrapper(Entry* entry) {
    deleteKeyInMap(entry->key); // Calls the static deleteKeyInMap method
}

template <class K, class V>
void xMap<K, V>::deleteKeyInMap(K key) {
    // Đảm bảo xóa key chỉ khi nó là con trỏ
    if constexpr (std::is_pointer_v<K>) {
        if (key) {
            delete key;
            key = nullptr;
        }
    }
}





template <class K, class V>
xMap<K, V>::xMap(
    int (*hashCode)(K &, int),
    float loadFactor,
    bool (*valueEqual)(V &lhs, V &rhs),
    void (*deleteValues)(xMap<K, V> *),
    bool (*keyEqual)(K &lhs, K &rhs),
    void (*deleteKeys)(xMap<K, V> *pMap))
{
    this->hashCode = hashCode;
    this->loadFactor = loadFactor;
    this->valueEqual = valueEqual;
    this->keyEqual = keyEqual;
    this->deleteKeys = deleteKeys;
    this->deleteValues = deleteValues;

    this->capacity = 10; 
    this->count = 0;
    this->table = new DLinkedList<Entry *>[this->capacity];
}

template <class K, class V>
xMap<K, V>::xMap(const xMap<K, V> &map)
{
    this->capacity = map.capacity;
    this->count = map.count;
    this->hashCode = map.hashCode;
    this->loadFactor = map.loadFactor;
    this->valueEqual = map.valueEqual;
    this->keyEqual = map.keyEqual;
    this->deleteKeys = map.deleteKeys;
    this->deleteValues = map.deleteValues;

    this->table = new DLinkedList<Entry *>[this->capacity];

    for (int i = 0; i < map.capacity; i++) {
        DLinkedList<Entry *> &bucket = map.table[i];
        for (auto entry : bucket) {
            this->put(entry->key, entry->value);
        }
    }
}


template <class K, class V>
xMap<K, V> &xMap<K, V>::operator=(const xMap<K, V> &map)
{
    if (this != &map) {
        // Xóa dữ liệu hiện tại
        this->removeInternalData();

        // Sao chép dữ liệu từ map
        this->capacity = map.capacity;
        this->count = 0;
        this->table = new DLinkedList<Entry *>[this->capacity];
        this->hashCode = map.hashCode;
        this->loadFactor = map.loadFactor;
        this->valueEqual = map.valueEqual;
        this->keyEqual = map.keyEqual;
        this->deleteKeys = map.deleteKeys;
        this->deleteValues = map.deleteValues;

        for (int i = 0; i < map.capacity; i++) {
            DLinkedList<Entry *> &bucket = map.table[i];
            for (auto entry : bucket) {
                this->put(entry->key, entry->value);
            }
        }
    }

    return *this;
}

template <class K, class V>
xMap<K, V>::~xMap()
{
    removeInternalData();
    
}

//////////////////////////////////////////////////////////////////////
//////////////////////// IMPLEMENTATION of IMap    ///////////////////
//////////////////////////////////////////////////////////////////////


template <class K, class V>
V xMap<K, V>::put(K key, V value) {
    int index = this->hashCode(key, capacity);
    DLinkedList<Entry *> &bucket = this->table[index];

    for (auto entry : bucket) {
        if (keyEQ(entry->key, key)) {
            entry->value = value;
            return value;
        }
    }

    Entry *newEntry = new Entry(key, value);
    if (!newEntry) throw bad_alloc();

    bucket.add(newEntry);

    for (int i = 0; i < bucket.size() - 1; i++) {
        for (int j = i + 1; j < bucket.size(); j++) {
            K key1 = bucket.get(i)->key;
            K key2 = bucket.get(j)->key;

            if constexpr (is_pointer_v<K>) {
                if (*key1 > *key2) {
                    swap(bucket.get(i), bucket.get(j)); 
                }
            } else {
                if (key1 > key2) {
                    swap(bucket.get(i), bucket.get(j));
                }
            }
        }
    }

    count++;
    ensureLoadFactor(count);
    return value;
}



template <class K, class V>
V& xMap<K, V>::get(K key) {
    int index = this->hashCode(key, capacity);
    DLinkedList<Entry *> &list = this->table[index];

    for (auto entry : list) {
        if (keyEQ(entry->key, key)) {
            return entry->value; 
        }
    }

    throw runtime_error("Key not found in xMap.");  
}
template <class K, class V>
V xMap<K, V>::remove(K key, void (*deleteKeyInMap)(K)) {
    int index = this->hashCode(key, capacity);
    DLinkedList<Entry *> &bucket = this->table[index];

    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (keyEqual((*it)->key, key)) {
            V value = (*it)->value;
            bucket.removeItem((*it), deleteKeyWrapper);
            count--;
            return value;
        }
    }

    stringstream os;
    os << "key (" << key << ") is not found";
    throw KeyNotFound(os.str());
}


template <class K, class V>
bool xMap<K, V>::remove(K key, V value, void (*deleteKeyInMap)(K), void (*deleteValueInMap)(V)) {
    int index = this->hashCode(key, capacity);
    DLinkedList<Entry*>& bucket = this->table[index];

    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (keyEqual((*it)->key, key) && valueEqual((*it)->value, value)) {
            if (deleteValueInMap) deleteValueInMap((*it)->value);
            if (deleteKeyInMap) deleteKeyInMap((*it)->key);
            bucket.removeItem((*it), deleteKeyWrapper);
            count--;
            return true;
        }
    }

    return false;
}


template <class K, class V>
 bool xMap<K, V>::containsKey(K key)
{
    int index = hashCode(key, capacity);
    DLinkedList<xMap<K, V>::Entry *> &bucket = this->table[index];

    for (auto entry : bucket) {
        if (keyEqual(entry->key, key)) {
            return true;
        }
    }
    return false;
}

template <class K, class V>
 bool xMap<K, V>::containsValue(V value)
{
    for (int i = 0; i < capacity; ++i) {
        DLinkedList<xMap<K, V>::Entry *> &bucket = this->table[i];
        
        for (auto entry : bucket) {
            if (valueEqual(entry->value, value)) {
                return true;
            }
        }
    }
    return false;
}

template <class K, class V>
 bool xMap<K, V>::empty()
{
    return count == 0;
}


template <class K, class V>
 int xMap<K, V>::size()
{
    return count;
}


template <class K, class V>
 void xMap<K, V>::clear()
{
    for (int i = 0; i < capacity; ++i) {
        DLinkedList<xMap<K, V>::Entry *> &bucket = this->table[i];
        for (auto entry : bucket) {
            delete entry;
        }
        bucket.clear();
    }

    count = 0; 
}


template <class K, class V>
DLinkedList<K> xMap<K, V>::keys()
{
    DLinkedList<K> keyList;

    for (int i = 0; i < capacity; ++i) {
        DLinkedList<xMap<K, V>::Entry *> &bucket = this->table[i];
        for (auto entry : bucket) {
            keyList.add(entry->key);
        }
    }

    return keyList;
}


template <class K, class V>
 DLinkedList<V> xMap<K, V>::values()
{
    DLinkedList<V> valueList;

    for (int i = 0; i < capacity; ++i) {
        DLinkedList<xMap<K, V>::Entry *> &bucket = this->table[i];
        for (auto entry : bucket) {
            valueList.add(entry->value);
        }
    }

    return valueList;
}


template <class K, class V>
 DLinkedList<int> xMap<K, V>::clashes()
{
    DLinkedList<int> clashList;

    for (int i = 0; i < capacity; ++i) {
        DLinkedList<xMap<K, V>::Entry *> &bucket = this->table[i];
        clashList.add(bucket.size());
    }

    return clashList;
}


template <class K, class V>
 string xMap<K, V>::toString(string (*key2str)(K &), string (*value2str)(V &))
{
    stringstream os;
    string mark(50, '=');
    os << mark << endl;
    os << setw(12) << left << "capacity: " << capacity << endl;
    os << setw(12) << left << "size: " << count << endl;
    for (int idx = 0; idx < capacity; idx++)
    {
        DLinkedList<Entry *> list = table[idx];

        os << setw(4) << left << idx << ": ";
        stringstream itemos;
        for (auto pEntry : list)
        {
            itemos << " (";

            if (key2str != 0)
                itemos << key2str(pEntry->key);
            else
                itemos << pEntry->key;
            itemos << ",";
            if (value2str != 0)
                itemos << value2str(pEntry->value);
            else
                itemos << pEntry->value;

            itemos << ");";
        }
        string valuestr = itemos.str();
        if (valuestr.length() > 0)
            valuestr = valuestr.substr(0, valuestr.length() - 1);
        os << valuestr << endl;
    }
    os << mark << endl;

    return os.str();
}

////////////////////////////////////////////////////////
//                  UTILITIES
//              Code are provided
////////////////////////////////////////////////////////

/*
 * moveEntries:
 *  Purpose: move all entries in the old hash table (oldTable) to the new table (newTable)
 */
template <class K, class V>
void xMap<K, V>::moveEntries(
    DLinkedList<Entry *> *oldTable, int oldCapacity,
    DLinkedList<Entry *> *newTable, int newCapacity) {
    for (int oldIndex = 0; oldIndex < oldCapacity; ++oldIndex) {
        DLinkedList<Entry *> &oldList = oldTable[oldIndex];
        for (auto oldEntry : oldList) {
            int newIndex = this->hashCode(oldEntry->key, newCapacity);
            DLinkedList<Entry *> &newList = newTable[newIndex];
            newList.add(oldEntry);  
        }
    }
}

/*
 * ensureLoadFactor:
 *  Purpose: ensure the load-factor,
 *      i.e., the maximum number of entries does not exceed "loadFactor*capacity"
 */
template <class K, class V>
void xMap<K, V>::ensureLoadFactor(int current_size)
{
    int maxSize = (capacity * 3) / 4;
    if (current_size >= maxSize) {
        int newCapacity = capacity * 3 / 2;
        rehash(newCapacity);
    }
}

/*
 * rehash(int newCapacity)
 *  Purpose:
 *      1. create a new hash-table with newCapacity, and
 *      2. move all the old table to to new one
 *      3. free the old table.
 */
template <class K, class V>
void xMap<K, V>::rehash(int newCapacity) {
    if (newCapacity > capacity * 2) {
        newCapacity = capacity * 2;
    }
    DLinkedList<Entry *> *oldTable = this->table;
    int oldCapacity = capacity;
    this->table = new DLinkedList<Entry *>[newCapacity];
    if (!this->table) throw bad_alloc();

    this->capacity = newCapacity;
    moveEntries(oldTable, oldCapacity, this->table, newCapacity);
    delete[] oldTable;
}








/*
 * removeInternalData:
 *  Purpose:
 *      1. Remove all keys and values if users require,
 *          i.e., deleteKeys and deleteValues are not nullptr
 *      2. Remove all entry
 *      3. Remove table
 */
template <class K, class V>
void xMap<K, V>::removeInternalData() {
    if (deleteKeys != 0) {
        deleteKeys(this);
    }
    if (deleteValues != 0) {
        deleteValues(this);
    }
    for (int idx = 0; idx < this->capacity; idx++) {
        DLinkedList<Entry *> &list = this->table[idx];
        for (auto pEntry : list) {
            delete pEntry; 
        }
        list.clear();
    }
    delete[] table;
}

/*
 * copyMapFrom(const xMap<K,V>& map):
 *  Purpose:
 *      1. Remove all the entries of the current hash-table
 *      2. Copy (Shallow-copy only) all the entries in the input map
 *          to the current table
 */

template <class K, class V>
 void xMap<K, V>::copyMapFrom(const xMap<K, V> &map)
{
    removeInternalData();

    this->capacity = map.capacity;
    this->count = 0;
    this->table = new DLinkedList<Entry *>[capacity];

    this->hashCode = hashCode;
    this->loadFactor = loadFactor;

    this->valueEqual = valueEqual;
    this->keyEqual = keyEqual;
    for (int idx = 0; idx < map.capacity; idx++)
    {
        DLinkedList<Entry *> &list = map.table[idx];
        for (auto pEntry : list)
        {
            this->put(pEntry->key, pEntry->value);
        }
    }
}
#endif /* XMAP_H */
