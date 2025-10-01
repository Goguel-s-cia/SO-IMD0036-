#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>

using Matrix = std::vector<std::vector<double>>;

// Função para ler matriz de um arquivo
Matrix readMatrix(const std::string& filename) {
    std::ifstream file(filename);
    int rows, cols;
    file >> rows >> cols;
    Matrix mat(rows, std::vector<double>(cols));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            file >> mat[i][j];
        }
    }
    file.close();
    return mat;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " arquivo_matriz1 arquivo_matriz2" << std::endl;
        return 1;
    }

    Matrix m1 = readMatrix(argv[1]);
    Matrix m2 = readMatrix(argv[2]);

    int n1 = m1.size();
    int m1_cols = m1[0].size();
    int n2 = m2.size();
    int m2_cols = m2[0].size();

    if (m1_cols != n2) {
        std::cerr << "Erro de dimensao para multiplicacao." << std::endl;
        return 1;
    }

    Matrix result(n1, std::vector<double>(m2_cols, 0.0));

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < n1; ++i) {
        for (int j = 0; j < m2_cols; ++j) {
            for (int k = 0; k < m1_cols; ++k) {
                result[i][j] += m1[i][k] * m2[k][j];
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;

    // Salvar resultado
    std::ofstream outFile("resultado_sequencial.txt");
    outFile << n1 << " " << m2_cols << std::endl;
    for (int i = 0; i < n1; ++i) {
        for (int j = 0; j < m2_cols; ++j) {
            // Formato conforme a Figura 2 que está na descrição do trabalho: c<linha><coluna> <valor>
            outFile << "c" << i + 1 << j + 1 << " " << result[i][j] << std::endl;
        }
    }
    outFile << duration.count() << std::endl;
    outFile.close();

    std::cout << "Multiplicacao sequencial concluida em " << duration.count() << " ms." << std::endl;
    std::cout << "Resultado salvo em resultado_sequencial.txt" << std::endl;

    return 0;
}