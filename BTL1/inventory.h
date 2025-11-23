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
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();

    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    string toString() const;

    friend ostream &operator<<(ostream &os, const List1D<T> &list) {
        os << list.toString();
        return os;
    };
};

// -------------------- List2D --------------------
template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();

    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;
    
    friend ostream &operator<<(ostream &os, const List2D<T> &matrix) {
        os << matrix.toString();
        return os;
    };
};

struct InventoryAttribute
{
    string name;
    double value;
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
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
List1D<T>::List1D()
{
    pList = new XArrayList<T>();
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        pList->set(i, T());  // Initialize with default constructor
    }
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    pList = new XArrayList<T>(); 
    for (int i = 0; i < num_elements; i++) {
        pList->add(array[i]); 
    }
}


template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    pList = new XArrayList<T>();
    for (int i = 0; i < other.size(); i++) {
        pList->add(other.get(i));
    }
}

template <typename T>
List1D<T>::~List1D()
{
    delete pList;
}

template <typename T>
int List1D<T>::size() const
{
    return pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    if (index < 0 || index >= pList->size()) {
        throw std::out_of_range("Index is out of range");
    }
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is out of range");
    }

    T& item = pList->get(index);  
        item = value; 
}


template <typename T>
string List1D<T>::toString() const
{
    string result = "[";
    for (int i = 0; i < pList->size(); i++) {
        result += std::to_string(pList->get(i));
        if (i < pList->size() - 1) {
            result += ", ";
        }
    }
    result += "]";
    return result;
}






// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    pMatrix = new XArrayList<IList<T> *>();
}

template <typename T>
List2D<T>::List2D(List1D<T>* array, int num_rows)
{
    pMatrix = new XArrayList<IList<T>*>(); // Make sure this is a list of IList<T> pointers

    for (int i = 0; i < num_rows; i++) {
        // Directly add List1D<T> pointer, which is compatible with IList<T>*
        pMatrix->add(new List1D<T>(*array));
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < other.rows(); i++) {
        pMatrix->set(i, new List1D<T>(*other.getRow(i)));
    }
}

template <typename T>
List2D<T>::~List2D()
{
    for (int i = 0; i < pMatrix->size(); i++) {
        delete pMatrix->get(i);
    }
    delete pMatrix;
}

template <typename T>
int List2D<T>::rows() const
{
    return pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T>& row)
{
    if (rowIndex < 0 || rowIndex >= rows()) {
        throw std::out_of_range("Index is out of range");
    }

    // Ensure the container is compatible with IList<T> pointers
    pMatrix->get(rowIndex) = new List1D<T>(row);  // Assigning new List1D<T> to pMatrix
}



template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    if (rowIndex < 0 || rowIndex >= rows()) {
        throw std::out_of_range("Row index is out of range");
    }
    return pMatrix->get(rowIndex)->get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // Check if the rowIndex is valid
    if (rowIndex < 0 || rowIndex >= rows()) {
        throw std::out_of_range("Index is out of range");
    }

    // Use dynamic_cast to safely cast from IList<T>* to List1D<T>*
    List1D<T>* row = dynamic_cast<List1D<T>*>(pMatrix->get(rowIndex));
    
    // If the cast fails, row will be nullptr. Handle that case.
    if (!row) {
        throw std::bad_cast();  // Throw an exception if the cast failed
    }

    // Return a copy of the row
    return *row;
}

template <typename T>
string List2D<T>::toString() const
{
    string result = "[\n";
    for (int i = 0; i < rows(); i++) {
        result += "  " + pMatrix->get(i)->toString() + "\n";
    }
    result += "]";
    return result;
}

// -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager()
{
    productNames = List1D<string>();
    quantities = List1D<int>();
    attributesMatrix = List2D<InventoryAttribute>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities)
{
    this->attributesMatrix = matrix;
    this->productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    this->attributesMatrix = other.attributesMatrix;
    this->productNames = other.productNames;
    this->quantities = other.quantities;
}

int InventoryManager::size() const
{
    return productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    return productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const
{
    return quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    quantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // Creating temporary lists to hold updated data
    List2D<InventoryAttribute> newAttributesMatrix;
    List1D<string> newProductNames;
    List1D<int> newQuantities;

    // Copying existing elements to new lists
    for (int i = 0; i < size(); i++) {
        newAttributesMatrix.setRow(newAttributesMatrix.rows(), getProductAttributes(i));
        newProductNames.set(newProductNames.size(), getProductName(i));
        newQuantities.set(newQuantities.size(), getProductQuantity(i));
    }

    // Adding the new product
    newAttributesMatrix.setRow(newAttributesMatrix.rows(), attributes);
    newProductNames.set(newProductNames.size(), name);
    newQuantities.set(newQuantities.size(), quantity);

    // Replacing old lists with the new ones
    attributesMatrix = newAttributesMatrix;
    productNames = newProductNames;
    quantities = newQuantities;
}

void InventoryManager::removeProduct(int index)
{
    // Creating temporary lists to hold updated data
    List2D<InventoryAttribute> newAttributesMatrix;
    List1D<string> newProductNames;
    List1D<int> newQuantities;

    // Copying all elements except the one at 'index'
    for (int i = 0; i < size(); i++) {
        if (i != index) {
            newAttributesMatrix.setRow(newAttributesMatrix.rows(), getProductAttributes(i));
            newProductNames.set(newProductNames.size(), getProductName(i));
            newQuantities.set(newQuantities.size(), getProductQuantity(i));
        }
    }

    // Replacing old lists with the new ones
    attributesMatrix = newAttributesMatrix;
    productNames = newProductNames;
    quantities = newQuantities;
}

#endif /* INVENTORY_MANAGER_H */
