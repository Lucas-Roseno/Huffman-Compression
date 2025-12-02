# Implementação do Algoritmo de Huffman para Compressão de Texto

**Autor:** Lucas Roseno  
**Instituição:** Centro Federal de Educação Tecnológica de Minas Gerais (CEFET-MG)  

## 1. Introdução

Este projeto tem como objetivo a implementação prática do algoritmo de Huffman para a compressão de dados, consolidando conhecimentos sobre estruturas de dados em árvore e métodos de codificação estatística.

O algoritmo de Huffman é uma técnica de compressão sem perdas (*lossless*) que utiliza a frequência de ocorrência de símbolos (neste caso, palavras) para construir códigos binários de tamanho variável. Símbolos mais frequentes recebem códigos menores, enquanto os menos frequentes recebem códigos maiores, resultando na redução do tamanho total da mensagem.

## 2. Pré-requisitos para Execução

Para compilar e executar este projeto corretamente, o ambiente deve atender aos seguintes requisitos:

* **Sistema Operacional:** Linux (Recomendado/Testado em Ubuntu).
* **Compilador C++:** `g++` com suporte ao padrão C++11 ou superior.
* **Ferramenta de Build:** `make`.
* **Python 3:** Necessário para a execução do script de visualização das árvores.
* **Bibliotecas Python:**
    * `networkx`
    * `matplotlib`

Caso não possua as bibliotecas Python instaladas, utilize o comando:
```bash
pip install networkx matplotlib
```

## 3. Metodologia

O software foi desenvolvido em C++ (para a lógica de compressão) e Python (para visualização gráfica das árvores), seguindo a estrutura modularizada abaixo:

### 3.1. Fluxo de Execução

1. **Leitura:** O programa lê o arquivo `input.dat`, identificando textos separados por linhas em branco.
2. **Processamento:**
    * O texto é tokenizado em palavras.
    * Calcula-se a frequência de cada palavra.
    * Constrói-se uma Árvore de Huffman utilizando uma fila de prioridade (Heap), onde os nós com menores frequências são combinados iterativamente.
3. **Codificação:** A árvore é percorrida (esquerda=0, direita=1) para gerar o código binário único de cada palavra.
4. **Compressão:** O texto original é reescrito substituindo cada palavra pelo seu código binário correspondente.
5. **Saída:** Os resultados (estrutura da árvore, dicionário e texto comprimido) são salvos em `output.dat` e impressos no terminal. Gráficos das árvores são gerados na pasta `data/images/`.

### 3.2 Pseudocódigo
Abaixo é apresentado o pseudocódigo que descreve a estratégia gulosa (greedy) utilizada para a construção da árvore ótima de prefixos:
```bash
HUFFMAN(C):
    // C é o conjunto de n palavras únicas com suas frequências
    Q ← Fila de Prioridade vazia (Min-Heap)

    // 1. Cria um nó folha para cada palavra e insere na fila
    PARA CADA palavra w EM C:
        z ← NOVO_NO()
        z.palavra ← w
        z.frequencia ← Frequencia(w)
        ENFILEIRAR(Q, z)

    // 2. Combina os nós até restar apenas a raiz
    ENQUANTO Tamanho(Q) > 1:
        x ← EXTRAIR_MIN(Q)  // Remove o nó com menor frequência
        y ← EXTRAIR_MIN(Q)  // Remove o segundo menor

        z ← NOVO_NO()
        z.palavra ← NULL    // Nó interno não contém palavra
        z.frequencia ← x.frequencia + y.frequencia
        z.esquerda ← x
        z.direita ← y

        ENFILEIRAR(Q, z)    // Insere o novo nó combinado na fila

    RETORNAR EXTRAIR_MIN(Q) // Retorna a raiz da árvore
```
### 3.3. Estrutura de Arquivos

* `src/`: Contém os códigos fonte C++ (`main.cpp`, `HuffmanStrategy.cpp`, `FileIO.cpp`) e o script Python (`plot_tree.py`).
* `data/`: Armazena os arquivos de entrada (`input.dat`), saída (`output.dat`) e as imagens geradas.

## 4. Resultados e Discussões

Abaixo são apresentados os resultados obtidos para os três textos de teste processados, conforme saída do terminal e arquivo `output.dat`.

### Texto #1

**Original:** "O computador executa instrucoes em alta velocidade e processa dados com precisao."

* **Tabela de Códigos Gerada:**

| Palavra | Código |
| :--- | :--- |
| O | 1111 |
| alta | 000 |
| com | 1001 |
| computador | 001 |
| dados | 1010 |
| e | 1101 |
| em | 010 |
| executa | 1000 |
| instrucoes | 1110 |
| precisao. | 1100 |
| processa | 1011 |
| velocidade | 011 |

* **Saída Comprimida:** `11110011000111001000001111011011101010011100`  
* **Estatísticas:** Tamanho Original ~648 bits | Tamanho Comprimido: 44 bits.

**Visualização da Árvore:**
![tree_1.png](data/images/tree_1.png)
-----

### Texto #2

**Original:** "A memoria armazena informacoes que sao acessadas rapidamente pela CPU."

* **Tabela de Códigos Gerada:**

| Palavra | Código |
| :--- | :--- |
| A | 1101 |
| CPU. | 011 |
| acessadas | 100 |
| armazena | 1100 |
| informacoes | 101 |
| memoria | 1110 |
| pela | 010 |
| que | 000 |
| rapidamente | 1111 |
| sao | 001 |

* **Saída Comprimida:** `1101111011001010000011001111010011`  
* **Estatísticas:** Tamanho Original ~560 bits | Tamanho Comprimido: 34 bits.

**Visualização da Árvore:**
![tree_1.png](data/images/tree_2.png)

-----

### Texto #3

**Original:** "Os sistemas operacionais controlam os recursos e coordenam as tarefas do proces-sador."

* **Tabela de Códigos Gerada:**

| Palavra | Código |
| :--- | :--- |
| Os | 1111 |
| as | 1010 |
| controlam | 1000 |
| coordenam | 010 |
| do | 1100 |
| e | 1101 |
| operacionais | 011 |
| os | 1001 |
| proces-sador. | 000 |
| recursos | 1110 |
| sistemas | 001 |
| tarefas | 1011 |

* **Saída Comprimida:** `11110010111000100111101101010101010111100000`  
* **Estatísticas:** Tamanho Original ~688 bits | Tamanho Comprimido: 44 bits.

**Visualização da Árvore:**
![tree_1.png](data/images/tree_3.png)

-----

## 5. Conclusão

Os resultados demonstram a eficácia do algoritmo de Huffman na redução do espaço de armazenamento. Observou-se que a codificação baseada em palavras é altamente eficiente para frases onde a repetição de termos é baixa ou nula, atribuindo códigos de tamanho similar, mas ainda assim garantindo uma representação compacta em comparação ao armazenamento ASCII padrão (8 bits por caractere). A visualização gráfica gerada pelo script Python auxiliar permitiu validar a estrutura hierárquica das árvores, confirmando que os nós foram agrupados corretamente conforme suas frequências, atendendo aos objetivos propostos.

## 6. Referências

1. CORMEN, Thomas H. et al. *Introduction to Algorithms*. 3. ed. Cambridge: MIT Press, 2009. (Capítulo 16: Greedy Algorithms - Huffman Codes).
2. HUFFMAN, David A. "A Method for the Construction of Minimum-Redundancy Codes". *Proceedings of the IRE*, v. 40, n. 9, p. 1098–1101, 1952.
3. SEDGEWICK, Robert; WAYNE, Kevin. *Algorithms*. 4. ed. Upper Saddle River: Addison-Wesley Professional, 2011.
4. ZIVIANI, Nivio. *Projeto de Algoritmos: com implementações em Pascal e C*. 3. ed. São Paulo: Cengage Learning, 2010.
