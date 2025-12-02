#include "FileIO.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

void FileIO::writeInputFile(const std::string& filename, const std::vector<std::string>& phrases) {
    std::ofstream file(filename); 
    
    if (!file.is_open()) {
        std::cerr << "Erro fatal: Nao foi possivel criar/abrir " << filename << " para escrita." << std::endl;
        return;
    }

    for (size_t i = 0; i < phrases.size(); ++i) {
        file << phrases[i];
        // Adiciona linha em branco entre frases
        if (i < phrases.size() - 1) {
            file << "\n\n"; 
        } else {
            file << "\n";
        }
    }

    file.close();
    std::cout << ">>> Arquivo " << filename << " gerado com " << phrases.size() << " frases de teste." << std::endl;
}

std::vector<std::string> FileIO::readInputFile(const std::string& filename) {
    std::vector<std::string> texts;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Erro ao abrir " << filename << std::endl;
        return texts;
    }

    std::string line;
    std::string currentBlock;
    
    while (std::getline(file, line)) {
        if (line.empty()) {
            if (!currentBlock.empty()) {
                texts.push_back(currentBlock);
                currentBlock = "";
            }
        } else {
            if (!currentBlock.empty()) currentBlock += " ";
            currentBlock += line;
        }
    }
    if (!currentBlock.empty()) {
        texts.push_back(currentBlock);
    }

    file.close();
    return texts;
}

std::vector<std::string> FileIO::tokenize(const std::string& text) {
    std::vector<std::string> words;
    std::stringstream ss(text);
    std::string word;
    while (ss >> word) {
        words.push_back(word);
    }
    return words;
}

void FileIO::writeOutput(const std::string& filename, 
                         int textIndex,
                         const std::string& originalText,
                         const std::string& treeStructure,
                         const std::map<std::string, std::string>& dictionary,
                         const std::string& compressedText) {
    
    std::ofstream file;
    if (textIndex == 1) 
        file.open(filename); 
    else 
        file.open(filename, std::ios::app);

    if (!file.is_open()) return;

    file << "==================================================" << "\n";
    file << " TEXT #" << textIndex << " ANALYSIS" << "\n";
    file << "==================================================" << "\n";
    file << "Original Text: " << originalText << "\n";
    
    file << "--- 1. Huffman Tree Structure ---" << "\n";
    file << treeStructure << "\n";

    file << "--- 2. Dictionary (Codes) ---" << "\n";
    file << std::left << std::setw(20) << "Word" << "Code" << "\n";
    file << "------------------------------" << "\n";
    for (const auto& pair : dictionary) {
        file << std::left << std::setw(20) << pair.first << pair.second << "\n";
    }
    file << "\n";

    file << "--- 3. Compressed Output (Bit String) ---" << "\n";
    file << compressedText << "\n\n";

    long originalBits = originalText.length() * 8; 
    long compressedBits = compressedText.length();
    
    file << "Stats: Original Size ~" << originalBits << " bits | ";
    file << "Compressed Code Length: " << compressedBits << " bits" << "\n\n";

    file.close();
}

void FileIO::printToConsole(int textIndex,
                            const std::string& originalText,
                            const std::string& treeStructure,
                            const std::map<std::string, std::string>& dictionary,
                            const std::string& compressedText) {
    
    std::cout << "\n==================================================" << "\n";
    std::cout << " TERMINAL OUTPUT: TEXT #" << textIndex << "\n";
    std::cout << "==================================================" << "\n";
    std::cout << "Original Text: " << originalText << "\n";
    
    std::cout << "--- 1. Huffman Tree Structure ---" << "\n";
    std::cout << treeStructure << "\n";

    std::cout << "--- 2. Dictionary (Codes) ---" << "\n";
    std::cout << std::left << std::setw(20) << "Word" << "Code" << "\n";
    std::cout << "------------------------------" << "\n";
    for (const auto& pair : dictionary) {
        std::cout << std::left << std::setw(20) << pair.first << pair.second << "\n";
    }
    std::cout << "\n";

    std::cout << "--- 3. Compressed Output (Bit String) ---" << "\n";
    std::cout << compressedText << "\n\n";

    long originalBits = originalText.length() * 8; 
    long compressedBits = compressedText.length();
    
    std::cout << "Stats: Original Size ~" << originalBits << " bits | ";
    std::cout << "Compressed Code Length: " << compressedBits << " bits" << "\n";
    std::cout << "==================================================\n" << std::endl;
}