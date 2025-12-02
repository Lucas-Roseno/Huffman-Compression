#include <iostream>
#include <vector>
#include <unordered_map>
#include <cstdlib> 
#include <algorithm> 
#include "FileIO.h"
#include "HuffmanStrategy.h"

const std::string INPUT_FILE = "data/input.dat";
const std::string OUTPUT_FILE = "data/output.dat";

int main()
{
    char userChoice;
    std::cout << "\n============================================\n";
    std::cout << "          COMPRESSOR DE HUFFMAN           \n";
    std::cout << "============================================\n";
    std::cout << "Deseja plotar as arvores graficamente? (s/n): ";
    std::cin >> userChoice;

    bool plotGraphs = (userChoice == 's' || userChoice == 'S');

    if (plotGraphs) {
        std::cout << "\n[AVISO] Para gerar os graficos, as bibliotecas Python 'networkx' e 'matplotlib' sao necessarias.\n";
        std::cout << "Se nao estiverem instaladas, execute: pip install networkx matplotlib\n";
        std::cout << "Pressione ENTER para continuar...";
        std::cin.ignore();
        std::cin.get();
        
        system("mkdir -p data/images");
    }

    // FRASES DE TESTE 
    std::vector<std::string> testPhrases = {
        "O computador executa instrucoes em alta velocidade e processa dados com precisao.",
        "A memoria armazena informacoes que sao acessadas rapidamente pela CPU.",
        "Os sistemas operacionais controlam os recursos e coordenam as tarefas do proces-sador."};

    FileIO::writeInputFile(INPUT_FILE, testPhrases);

    
    // Lendo as frases do input.dat
    std::cout << "\nLendo textos de " << INPUT_FILE << "..." << std::endl;
    std::vector<std::string> texts = FileIO::readInputFile(INPUT_FILE);

    if (texts.empty())
    {
        std::cerr << "Nenhum texto encontrado ou erro ao ler " << INPUT_FILE << std::endl;
        return 1;
    }

    std::cout << "Processando " << texts.size() << " textos..." << std::endl;

    // Processa cada frase
    for (size_t i = 0; i < texts.size(); ++i)
    {
        std::string originalText = texts[i];

        // Tokenizar 
        std::vector<std::string> words = FileIO::tokenize(originalText);

        // Frequência
        std::unordered_map<std::string, int> frequencies;
        for (const auto &word : words)
        {
            frequencies[word]++;
        }

        // Algoritimo de Huffman
        HuffmanStrategy huffman;
        huffman.buildTree(frequencies);
        huffman.generateCodes();

        // Obtendo os dados e escrevendo no arquivo
        std::string treeStr = huffman.getTreeStructureString();
        std::map<std::string, std::string> codes = huffman.getCodes();
        std::string compressed = huffman.compressText(words);
        FileIO::writeOutput(OUTPUT_FILE, i + 1, originalText, treeStr, codes, compressed);

        FileIO::printToConsole(i + 1, originalText, treeStr, codes, compressed);
        
        if (plotGraphs) {
            std::string dataFile = "data/tree_data_" + std::to_string(i + 1) + ".txt";
            std::string pngFile = "data/images/tree_" + std::to_string(i + 1) + ".png";

            // Coloca os dados das árvores em .txt para o python
            huffman.exportTreeData(dataFile);

            // Chamando o Python para plotar as árvores
            std::string command = "python3 src/plot_tree.py " + dataFile + " " + pngFile + " \"" + originalText + "\"";
            
            std::cout << "Gerando grafico para texto #" << (i+1) << "..." << std::endl;
            int result = system(command.c_str());

            if (result != 0)
            {
                std::cerr << "Erro ao executar script Python." << std::endl;
            }
        }
    }
    
    std::cout << "\nProcessamento concluido.\n";
    std::cout << "Relatorio de compressao: " << OUTPUT_FILE << "\n";
    if (plotGraphs) {
        std::cout << "Imagens geradas em: data/images/\n";
    }

    return 0;
}