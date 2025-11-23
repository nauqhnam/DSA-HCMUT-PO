#ifndef INVENTORY_COMPRESSOR_H
#define INVENTORY_COMPRESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include "inventory.h"
#include "hash/xMap.h"
#include "heap/Heap.h"
#include "list/XArrayList.h"

template<int treeOrder>
class HuffmanTree {
public:
struct HuffmanNode {
    char symbol;
    int freq;
    XArrayList<HuffmanNode*> children;

    inline HuffmanNode(char s, int f) : symbol(s), freq(f) {}

    inline HuffmanNode(int f, const XArrayList<HuffmanNode*>& childs) : symbol('\0'), freq(f), children(childs) {}
};


    inline HuffmanTree();
    inline ~HuffmanTree();

    inline void build(XArrayList<pair<char, int>>& symbolsFreqs);
    inline void generateCodes(xMap<char, std::string>& table);
    inline string decode(const std::string& huffmanCode);
    inline HuffmanNode* getRoot();

private:
    HuffmanNode* root;
    void deleteTree(HuffmanNode* node);
    void generateCodesRecursive(HuffmanNode* node, const std::string& code, xMap<char, std::string>& table);
    int cmpHuffNode(HuffmanNode *lhs, HuffmanNode *rhs);
    
};



template<int treeOrder>
class InventoryCompressor {
public:
    InventoryCompressor(InventoryManager* manager);
    ~InventoryCompressor();

    void buildHuffman();
    void printHuffmanTable();
    std::string productToString(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string encodeHuffman(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string decodeHuffman(const std::string& huffmanCode, List1D<InventoryAttribute>& attributesOutput, std::string& nameOutput);

private:
    xMap<char, std::string>* huffmanTable;
    InventoryManager* invManager;
    HuffmanTree<treeOrder>* tree;
};

#endif // INVENTORY_COMPRESSOR_H
template <int treeOrder>
inline typename HuffmanTree<treeOrder>::HuffmanNode* HuffmanTree<treeOrder>::getRoot()
{
    return root;
}
template <int treeOrder>
inline HuffmanTree<treeOrder>::HuffmanTree()
{
    root = nullptr;
}

template <int treeOrder>
inline HuffmanTree<treeOrder>::~HuffmanTree()
{
    if (root != nullptr) {
        deleteTree(root);
    }
}

template <int treeOrder>
void HuffmanTree<treeOrder>::deleteTree(HuffmanNode* node)
{
    if (!node) return;

    for (auto child : node->children) {
        deleteTree(child);
    }

    delete node; 
}



template <int treeOrder>
void HuffmanTree<treeOrder>::build(XArrayList<pair<char, int>> &symbolsFreqs)
{
    
    int L = symbolsFreqs.size(), dummyCount = 0;
    if (L < treeOrder)
        dummyCount = treeOrder - L;
    else if ((L - 1) % (treeOrder - 1) != 0)
        dummyCount = (treeOrder - 1) - ((L - 1) % (treeOrder - 1));

    for (int i = 0; i < dummyCount; ++i)
        symbolsFreqs.add(std::make_pair('\0', 0));

    XArrayList<HuffmanNode *> huffNodes;
    for (auto it = symbolsFreqs.begin(); it != symbolsFreqs.end(); ++it)
        huffNodes.add(new HuffmanNode((*it).first, (*it).second));

    for (int i = 0; i < huffNodes.size() - 1; i++)
        for (int j = i + 1; j < huffNodes.size(); j++)
            if (cmpHuffNode(huffNodes.get(j), huffNodes.get(i)) < 0)
                std::swap(huffNodes.get(i), huffNodes.get(j));

    while (huffNodes.size() > 1)
    {
        XArrayList<HuffmanNode *> children;
        int sumFreq = 0;
        for (int i = 0; i < treeOrder && huffNodes.size() > 0; ++i)
        {
            children.add(huffNodes.get(0));
            sumFreq += huffNodes.get(0)->freq;
            huffNodes.removeAt(0);
        }

        HuffmanNode *internalNode = new HuffmanNode(sumFreq, children);
        huffNodes.add(internalNode);

        for (int i = 0; i < huffNodes.size() - 1; i++)
            for (int j = i + 1; j < huffNodes.size(); j++)
                if (cmpHuffNode(huffNodes.get(j), huffNodes.get(i)) < 0)
                    std::swap(huffNodes.get(i), huffNodes.get(j));
    }

    root = (huffNodes.size() > 0) ? huffNodes.get(0) : nullptr;
    
}



template <int treeOrder>
inline void HuffmanTree<treeOrder>::generateCodes(xMap<char, std::string> &table)
{
    generateCodesRecursive(root, "", table);
}
template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodesRecursive(HuffmanNode* node, const std::string& code, xMap<char, std::string>& table)
{
   
    if (node->children.empty()) {  
        table.put(node->symbol, code);  
        return;
    }

    for (int i = 0; i < node->children.size(); i++) {
        generateCodesRecursive(node->children.get(i), code + std::to_string(i), table);
    }
}




template <int treeOrder>
string HuffmanTree<treeOrder>::decode(const std::string& huffmanCode)
{
    std::string decodedStr;
    HuffmanNode* currentNode = root;

    

    for (char digit : huffmanCode) {
        int childIndex = digit - '0'; 

        
        currentNode = currentNode->children.get(childIndex); 

        if (currentNode->children.empty()) { 
            decodedStr += currentNode->symbol;
            currentNode = root;  
        }
    }

    return decodedStr;
}




template <int treeOrder>
InventoryCompressor<treeOrder>::InventoryCompressor(InventoryManager *manager)
{
    

    invManager = manager;
    huffmanTable = new xMap<char, std::string>(&xMap<char, std::string>::simpleHash); 
    tree = new HuffmanTree<treeOrder>();

   
}

template <int treeOrder>
InventoryCompressor<treeOrder>::~InventoryCompressor()
{   
    delete huffmanTable;
    delete tree;
}





template <int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTable()
{
    DLinkedList<char> keys = huffmanTable->keys();
    for (char ch : keys) {
        std::cout << "'" << ch << "' : " << huffmanTable->get(ch) << std::endl;
    }
}


template <int treeOrder>
string InventoryCompressor<treeOrder>::productToString(const List1D<InventoryAttribute>& attributes, const string& name)
{
    std::stringstream ss;
    ss << name << ":";  

    for (int i = 0; i < attributes.size(); i++) {
        ss << "(" << attributes.get(i).toString() << ")";
        if (i < attributes.size() - 1) {
            ss << ", "; 
        }
    }

    return ss.str();
}

template <int treeOrder>
string InventoryCompressor<treeOrder>::encodeHuffman(const List1D<InventoryAttribute>& attributes, const string& name)
{
    string raw = productToString(attributes, name);
    ostringstream encoded;

    for (char ch : raw) {
        string code = huffmanTable->get(ch); 
        encoded << code; 
    }

    return encoded.str();
}


template <int treeOrder>
string InventoryCompressor<treeOrder>::decodeHuffman(const string& huffmanCode, List1D<InventoryAttribute>& attributesOutput, string& nameOutput)
{
    string decoded;
    typename HuffmanTree<treeOrder>::HuffmanNode* currentNode = tree->getRoot();  

    for (char digit : huffmanCode) {
        if (digit == '0') {
            currentNode = currentNode->children.get(0);
        } else if (digit == '1') {
            currentNode = currentNode->children.get(1);
        } else if (digit == '2') {
            currentNode = currentNode->children.get(2);
        }

        if (currentNode->children.empty()) {  
            decoded += currentNode->symbol;  
            currentNode = tree->getRoot(); 
        }
    }

    return decoded;
}


template <int treeOrder>
inline void InventoryCompressor<treeOrder>::buildHuffman()
{
    unordered_map<char, int> freqMap;

    for (int i = 0; i < invManager->size(); i++) {
        string text = productToString(
            invManager->getProductAttributes(i),
            invManager->getProductName(i)
        );

        for (char ch : text) {
            freqMap[ch]++;
        }
    }

    XArrayList<pair<char, int>> freqList;
    for (const auto& entry : freqMap) {
        freqList.add({entry.first, entry.second});
    }

    tree->build(freqList);
    tree->generateCodes(*huffmanTable);
}

template <int treeOrder>
int HuffmanTree<treeOrder>::cmpHuffNode(HuffmanNode *lhs, HuffmanNode *rhs)
{
    if (lhs->freq != rhs->freq)
        return lhs->freq - rhs->freq;
    if (lhs->symbol != '\0' && rhs->symbol != '\0')
        return lhs->symbol - rhs->symbol;
    return (lhs->symbol == '\0') ? 1 : -1;
}


