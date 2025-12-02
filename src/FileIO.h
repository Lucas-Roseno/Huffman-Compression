#ifndef FILE_IO_H
#define FILE_IO_H

#include <string>
#include <vector>
#include <map>

class FileIO {
public:
    // Escreve as frases de teste no input.dat
    static void writeInputFile(const std::string& filename, const std::vector<std::string>& phrases);

    // Lê o arquivo input.dat
    static std::vector<std::string> readInputFile(const std::string& filename);

    // Escreve o resultado formatado no output.dat
    static void writeOutput(const std::string& filename, 
                            int textIndex,
                            const std::string& originalText,
                            const std::string& treeStructure,
                            const std::map<std::string, std::string>& dictionary,
                            const std::string& compressedText);

    // Imprime o resultado no terminal
    static void printToConsole(int textIndex,
                               const std::string& originalText,
                               const std::string& treeStructure,
                               const std::map<std::string, std::string>& dictionary,
                               const std::string& compressedText);
                            
    // Quebra texto em palavras
    static std::vector<std::string> tokenize(const std::string& text);
};

#endif // FILE_IO_H