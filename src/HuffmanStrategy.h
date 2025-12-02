#ifndef HUFFMAN_STRATEGY_H
#define HUFFMAN_STRATEGY_H

#include "Node.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <map>

class HuffmanStrategy {
private:
    Node* root;
    std::map<std::string, std::string> codes; 

    void deleteTree(Node* node);
    void generateCodesHelper(Node* node, std::string code);
    void getTreeStructureHelper(Node* node, std::string prefix, std::string& result, bool );
    

public:
    HuffmanStrategy();
    ~HuffmanStrategy();


    // Constrói a árvore a partir de um mapa de frequências
    void buildTree(const std::unordered_map<std::string, int>& frequencies);

    // Gera os códigos binários para cada palavra
    void generateCodes();

    // Retorna o mapa de códigos gerados
    std::map<std::string, std::string> getCodes() const;

    // Retorna a string formatada da estrutura da árvore (para o output.dat)
    std::string getTreeStructureString();

    // Comprime o texto original usando os códigos gerados
    std::string compressText(const std::vector<std::string>& textWords);

    void exportTreeData(const std::string& filename);
    void exportTreeDataHelper(Node* node, std::ofstream& file);
};

#endif // HUFFMAN_STRATEGY_H