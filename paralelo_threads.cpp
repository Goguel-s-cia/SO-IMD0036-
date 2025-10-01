#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <pthread.h>
#include <chrono>
#include <cmath>

using Matrix = std::vector<std::vector<double>>;

// Estrutura para passar dados para as threads
struct ThreadData {
    int start_row;
    int start_col;
    int num_elements;
    int matrix_res_cols;
    const Matrix* m1;
    const Matrix* m2;
    std::string output_filename;
};

// Função executada por cada thread
void* multiply(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    auto start_time = std::chrono::high_resolution_clock::now();

    std::vector<std::pair<std::string, double>> results;
    int count = 0;
    int row = data->start_row;
    int col = data->start_col;

    while (count < data->num_elements && row < data->m1->size()) {
        double sum = 0;
        for (int k = 0; k < data->m1->at(0).size(); ++k) {
            sum += data->m1->at(row)[k] * data->m2->at(k)[col];
        }
        
        std::string pos = "c" + std::to_string(row + 1) + std::to_string(col + 1);
        results.push_back({pos, sum});

        count++;
        col++;
        if (col == data->matrix_res_cols) {
            col = 0;
            row++;
        }
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end_time - start_time;

    // Salva o resultado parcial em um arquivo
    std::ofstream outFile(data->output_filename);
    outFile << data->m1->size() << " " << data->matrix_res_cols << std::endl;
    for(const auto& p : results) {
        outFile << p.first << " " << p.second << std::endl;
    }
    outFile << duration.count() << std::endl;
    outFile.close();

    delete data;
    pthread_exit(NULL);
}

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
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " arquivo_matriz1 arquivo_matriz2 P" << std::endl;
        return 1;
    }

    Matrix m1 = readMatrix(argv[1]);
    Matrix m2 = readMatrix(argv[2]);
    int P = std::atoi(argv[3]);

    int n1 = m1.size();
    int m2_cols = m2[0].size();
    int total_elements = n1 * m2_cols;
    int num_threads = std::ceil((double)total_elements / P);

    std::vector<pthread_t> threads(num_threads);
    int element_index = 0;

    for (int i = 0; i < num_threads; ++i) {
        ThreadData* data = new ThreadData();
        data->start_row = element_index / m2_cols;
        data->start_col = element_index % m2_cols;
        data->num_elements = std::min(P, total_elements - element_index);
        data->matrix_res_cols = m2_cols;
        data->m1 = &m1;
        data->m2 = &m2;
        data->output_filename = "resultado_thread_" + std::to_string(i) + ".txt";
        
        pthread_create(&threads[i], NULL, multiply, (void*)data);
        element_index += P;
    }

    for (int i = 0; i < num_threads; ++i) {
        pthread_join(threads[i], NULL);
    }

    std::cout << num_threads << " threads concluiram a execucao." << std::endl;
    return 0;
}