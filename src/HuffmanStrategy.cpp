#include "HuffmanStrategy.h"
#include <queue>
#include <sstream>
#include <vector>
#include <algorithm>
#include <fstream>

struct CompareNode {
    bool operator()(Node* a, Node* b) {
        return a->frequency > b->frequency;
    }
};

HuffmanStrategy::HuffmanStrategy() : root(nullptr) {}

HuffmanStrategy::~HuffmanStrategy() {
    deleteTree(root);
}

void HuffmanStrategy::deleteTree(Node* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void HuffmanStrategy::buildTree(const std::unordered_map<std::string, int>& frequencies) {
    std::priority_queue<Node*, std::vector<Node*>, CompareNode> pq;

    for (const auto& pair : frequencies) {
        pq.push(new Node(pair.first, pair.second));
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        int sumFreq = left->frequency + right->frequency;
        Node* internal = new Node(sumFreq, left, right);
        pq.push(internal);
    }

    if (!pq.empty()) {
        root = pq.top();
    }
}

void HuffmanStrategy::generateCodes() {
    codes.clear();
    if (root) {
        generateCodesHelper(root, "");
    }
}

void HuffmanStrategy::generateCodesHelper(Node* node, std::string code) {
    if (!node) return;

    if (node->isLeaf()) {
        codes[node->word] = code;
    }

    generateCodesHelper(node->left, code + "0");
    generateCodesHelper(node->right, code + "1");
}

std::map<std::string, std::string> HuffmanStrategy::getCodes() const {
    return codes;
}

std::string HuffmanStrategy::compressText(const std::vector<std::string>& textWords) {
    std::string compressed = "";
    for (const auto& word : textWords) {
        if (codes.find(word) != codes.end()) {
            compressed += codes[word];
        }
    }
    return compressed;
}

void HuffmanStrategy::getTreeStructureHelper(Node* node, std::string prefix, std::string& result, bool ) {
    if (!node) return;

    result += prefix;
    if (prefix.empty()) {
        result += "|__ ";
    } else {
        result += "|__ ";
    }

    if (node->isLeaf()) {
        result += "[" + node->word + " : " + std::to_string(node->frequency) + "]\n";
    } else {
        result += "{Internal : " + std::to_string(node->frequency) + "}\n";
    }

    std::string newPrefix = prefix + "   ";
    
    // Processar filhos
    if (node->left) getTreeStructureHelper(node->left, newPrefix, result, false);
    if (node->right) getTreeStructureHelper(node->right, newPrefix, result, true);
}

std::string HuffmanStrategy::getTreeStructureString() {
    std::string result = "";
    if (root) {
        getTreeStructureHelper(root, "", result, true);
    }
    return result;
}


void HuffmanStrategy::exportTreeDataHelper(Node* node, std::ofstream& file) {
    if (!node) return;

    // Endereço de memória como ID único
    long long id = reinterpret_cast<long long>(node);
    
    // IDs dos filhos (0 se não existir)
    long long leftId = node->left ? reinterpret_cast<long long>(node->left) : 0;
    long long rightId = node->right ? reinterpret_cast<long long>(node->right) : 0;

    std::string label;
    if (node->isLeaf()) {
        label = node->word + "\\n(" + std::to_string(node->frequency) + ")";
    } else {
        label = std::to_string(node->frequency);
    }

    file << id << ";" << label << ";" << leftId << ";" << rightId << "\n";

    exportTreeDataHelper(node->left, file);
    exportTreeDataHelper(node->right, file);
}

void HuffmanStrategy::exportTreeData(const std::string& filename) {
    std::ofstream file(filename);
    if (root) {
        exportTreeDataHelper(root, file);
    }
    file.close();
}