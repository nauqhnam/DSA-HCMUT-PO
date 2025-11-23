#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D {
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D()=default;

    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    string toString() const;

    friend ostream &operator<<(ostream &os, const List1D<T> &list) {
        os << list.toString();  
        return os;
    }
};

// -------------------- List2D --------------------
template <typename T>
class List2D {
private:
    IList<IList<T> *> *pMatrix;

public:
    
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D()=default;
    void addRow(const List1D<T> &row);
    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;

    friend ostream &operator<<(ostream &os, const List2D<T> &matrix) {
        os << matrix.toString();  
        return os;
    }
};

struct InventoryAttribute {
    string name;
    double value;
    InventoryAttribute() : name(""), value(0.0) {}
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
    bool operator==(const InventoryAttribute &other) const {
        return name == other.name && value == other.value; 
    }
    friend ostream &operator<<(ostream &os, const InventoryAttribute &attr) {
        os << attr.toString(); 
        return os;
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager {
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);

    int size() const;
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
inline List1D<T>::List1D() {
    this->pList = nullptr;
    this->pList = new XArrayList<T>();
}

template <typename T>
inline List1D<T>::List1D(int num_elements) {
    this->pList = nullptr;
    this->pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        this->pList->add(T());
    }
}

template <typename T>
inline List1D<T>::List1D(const T *array, int num_elements) {
    this->pList = nullptr;
    this->pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        this->pList->add(array[i]);
    }
}

template <typename T>
inline List1D<T>::List1D(const List1D<T> &other) {
    this->pList = nullptr;
    this->pList = new XArrayList<T>();
    for (int i = 0; i < other.size(); i++) {
        this->pList->add(other.get(i));
    }
}


template <typename T>
inline int List1D<T>::size() const {
    return this->pList->size();
}

template <typename T>
inline T List1D<T>::get(int index) const {
    return this->pList->get(index);
}

template <typename T>
inline void List1D<T>::set(int index, T value) {
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is out of range");
    }
    IList<T>* tempList = new XArrayList<T>();
    for (int i = 0; i < pList->size(); i++) {
        if (i == index) {
            tempList->add(value);
        } else {
            tempList->add(pList->get(i));
        }
    }
    delete pList;
    pList = tempList;
}


template <typename T>
inline void List1D<T>::add(const T &value) {
    this->pList->add(value);
}

template <typename T>
inline string List1D<T>::toString() const {
    stringstream ss;
    ss << "[";
    for (int i = 0; i < this->pList->size(); i++) {
        ss << this->pList->get(i);
        if (i < this->pList->size() - 1) ss << ", ";
    }
    ss << "]";
    return ss.str();
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
void List2D<T>::addRow(const List1D<T> &row) {
    IList<T>* newRow = new XArrayList<T>();
    for (int i = 0; i < row.size(); i++) {
        newRow->add(row.get(i));
    }
    this->pMatrix->add(newRow);
}

template <typename T>
List2D<T>::List2D() {
    this->pMatrix = nullptr;
    this->pMatrix = new XArrayList<IList<T>*>();
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows) {
    this->pMatrix = nullptr;
    this->pMatrix = new XArrayList<IList<T>*>();
    for (int i = 0; i < num_rows; i++) {
        IList<T>* newRow = new XArrayList<T>();
        for (int j = 0; j < array[i].size(); j++) {
            newRow->add(array[i].get(j));
        }
        this->pMatrix->add(newRow);
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other) {
    this->pMatrix = new XArrayList<IList<T>*>();

    for (int i = 0; i < other.pMatrix->size(); i++) {
        IList<T>* currentRow = other.pMatrix->get(i);
        IList<T>* newRow = new XArrayList<T>();
        for (int j = 0; j < currentRow->size(); j++) {
            newRow->add(currentRow->get(j));
        }

        this->pMatrix->add(newRow); 
    }
}

template <typename T>
int List2D<T>::rows() const {
    return this->pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row) {
    if (rowIndex < 0 || rowIndex >= rows()) {
        throw std::out_of_range("Row index out of range");
    }

    IList<T>* newRow = new XArrayList<T>();
    for (int i = 0; i < row.size(); i++) {
        newRow->add(row.get(i));
    }

    IList<IList<T>*>* tempMatrix = new XArrayList<IList<T>*>();
    for (int i = 0; i < pMatrix->size(); i++) {
        if (i == rowIndex) {
            tempMatrix->add(newRow); 
        } else {
            tempMatrix->add(pMatrix->get(i)); 
        }
    }

    delete pMatrix;
    pMatrix = tempMatrix;
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const {
    return this->pMatrix->get(rowIndex)->get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const {
    IList<T>* row = this->pMatrix->get(rowIndex);
    List1D<T> result;
    for (int i = 0; i < row->size(); i++) {
        result.add(row->get(i));
    }
    return result;
}

template <typename T>
string List2D<T>::toString() const {
    stringstream ss;
    ss << "[";
    for (int i = 0; i < rows(); i++) {
        ss << getRow(i).toString();
        if (i < rows() - 1) ss << ", ";
    }
    ss << "]";
    return ss.str();
}

// -------------------- InventoryManager Method Definitions --------------------
inline InventoryManager::InventoryManager() {}

inline InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                     const List1D<string> &names,
                                     const List1D<int> &quantities)
    : attributesMatrix(matrix), productNames(names), quantities(quantities) {}

    inline InventoryManager::InventoryManager(const InventoryManager &other)
    : attributesMatrix(other.attributesMatrix),
      productNames(other.productNames),
      quantities(other.quantities) {}

      inline int InventoryManager::size() const { return productNames.size(); }

      inline List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const {
    return attributesMatrix.getRow(index);
}

inline string InventoryManager::getProductName(int index) const { return productNames.get(index); }

inline int InventoryManager::getProductQuantity(int index) const { return quantities.get(index); }

inline void InventoryManager::updateQuantity(int index, int newQuantity) {
    quantities.set(index, newQuantity);
}

inline void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes,
                                    const string &name, int quantity) {
    attributesMatrix.addRow(attributes);
    productNames.add(name);
    quantities.add(quantity);
}

inline void InventoryManager::removeProduct(int index) {
    if (index < 0 || index >= size()) {
        throw out_of_range("Index is out of range");
    }

    List2D<InventoryAttribute> updatedMatrix;
    for (int i = 0; i < attributesMatrix.rows(); i++) {
        if (i != index) {
            updatedMatrix.addRow(attributesMatrix.getRow(i));
        }
    }
    attributesMatrix = updatedMatrix;

    List1D<string> updatedProductNames;
    List1D<int> updatedQuantities;
    for (int i = 0; i < productNames.size(); i++) {
        if (i != index) {
            updatedProductNames.add(productNames.get(i));
            updatedQuantities.add(quantities.get(i));
        }
    }
    productNames = updatedProductNames;
    quantities = updatedQuantities;
}

inline List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                         const double &maxValue, int minQuantity,
                                         bool ascending) const {
    List1D<string> results;

    for (int i = 0; i < size(); i++) {
        List1D<InventoryAttribute> attributes = getProductAttributes(i);
        bool matches = false;

        for (int j = 0; j < attributes.size(); j++) {
            InventoryAttribute attr = attributes.get(j);
            if (attr.name == attributeName && attr.value >= minValue &&
                attr.value <= maxValue) {
                matches = true;
                break;
            }
        }

        if (matches && getProductQuantity(i) >= minQuantity) {
            results.add(getProductName(i));
        }
    }

    if (ascending) {
        for (int i = 0; i < results.size() - 1; i++) {
            for (int j = i + 1; j < results.size(); j++) {
                if (results.get(i) > results.get(j)) {
                    string temp = results.get(i);
                    results.set(i, results.get(j));
                    results.set(j, temp);
                }
            }
        }
    }

    return results;
}

inline void InventoryManager::removeDuplicates() {
    for (int i = 0; i < size(); i++) {
        for (int j = i + 1; j < size(); j++) {
            if (getProductName(i) == getProductName(j)) {
                int newQuantity = getProductQuantity(i) + getProductQuantity(j);
                updateQuantity(i, newQuantity);
                removeProduct(j);
                j--;
            }
        }
    }
}

inline InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                           const InventoryManager &inv2) {
    InventoryManager merged;
    merged.attributesMatrix = inv1.attributesMatrix;
    merged.productNames = inv1.productNames;
    merged.quantities = inv1.quantities;

    for (int i = 0; i < inv2.size(); i++) {
        merged.addProduct(inv2.getProductAttributes(i), inv2.getProductName(i),
                         inv2.getProductQuantity(i));
    }

    return merged;
}

inline void InventoryManager::split(InventoryManager &section1,
                             InventoryManager &section2, double ratio) const {
    int splitIdx = size() * ratio;

    for (int i = 0; i < splitIdx; i++) {
        section1.addProduct(getProductAttributes(i), getProductName(i),
                         getProductQuantity(i));
    }

    for (int i = splitIdx; i < size(); i++) {
        section2.addProduct(getProductAttributes(i), getProductName(i),
                         getProductQuantity(i));
    }
}

inline List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const {
    return attributesMatrix;
}

inline List1D<string> InventoryManager::getProductNames() const {
    return productNames;
}

inline List1D<int> InventoryManager::getQuantities() const {
    return quantities;
}


inline string InventoryManager::toString() const {
    stringstream ss;
    ss << "InventoryManager[\n";
    ss << "  AttributesMatrix: " << attributesMatrix.toString() << ",\n";
    ss << "  ProductNames: " << productNames.toString() << ",\n";
    ss << "  Quantities: " << quantities.toString() << "\n";
    ss << "]";
    return ss.str();
}

#endif /* INVENTORY_MANAGER_H */
