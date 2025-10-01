#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Uso: " << argv[0] << " n1 m1 n2 m2" << std::endl;
        return 1;
    }

    int n1 = std::atoi(argv[1]);
    int m1 = std::atoi(argv[2]);
    int n2 = std::atoi(argv[3]);
    int m2 = std::atoi(argv[4]);

    if (m1 != n2) {
        std::cerr << "Erro: O numero de colunas da Matriz 1 deve ser igual ao numero de linhas da Matriz 2." << std::endl;
        return 1;
    }

    srand(time(0));

    // Gera e salva Matriz 1
    std::ofstream file1("matriz1.txt");
    file1 << n1 << " " << m1 << std::endl;
    for (int i = 0; i < n1; ++i) {
        for (int j = 0; j < m1; ++j) {
            file1 << (rand() % 100) / 10.0 << (j == m1 - 1 ? "" : " ");
        }
        file1 << std::endl;
    }
    file1.close();
    std::cout << "Matriz 1 (" << n1 << "x" << m1 << ") gerada em matriz1.txt" << std::endl;

    // Gera e salvar Matriz 2
    std::ofstream file2("matriz2.txt");
    file2 << n2 << " " << m2 << std::endl;
    for (int i = 0; i < n2; ++i) {
        for (int j = 0; j < m2; ++j) {
            file2 << (rand() % 100) / 10.0 << (j == m2 - 1 ? "" : " ");
        }
        file2 << std::endl;
    }
    file2.close();
    std::cout << "Matriz 2 (" << n2 << "x" << m2 << ") gerada em matriz2.txt" << std::endl;

    return 0;
}


