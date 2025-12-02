CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

# Nome do executável final
TARGET = huffman_program

# Lista de fontes com o caminho 'src/'
SRCS = src/main.cpp src/FileIO.cpp src/HuffmanStrategy.cpp

# Gera lista de objetos (.o) correspondentes
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

# Linkagem dos objetos para criar o executável
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Regra de compilação para arquivos em src/
# Gera o .o na mesma pasta do .cpp
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: all
	./$(TARGET)