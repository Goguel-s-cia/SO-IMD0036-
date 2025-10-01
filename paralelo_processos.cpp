#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <windows.h> // Para o CreateProcess

using Matrix = std::vector<std::vector<double>>;

// Função que faz o trabalho do processo filho
void child_process_work(int start_row, int start_col, int num_elements, int m2_cols, 
                        const std::string& file1, const std::string& file2, const std::string& outfile) {

    auto start_time = std::chrono::high_resolution_clock::now();

    // Re-lê as matrizes no processo filho
    std::ifstream f1(file1);
    int r1, c1;
    f1 >> r1 >> c1;
    Matrix m1(r1, std::vector<double>(c1));
    for (int i = 0; i < r1; ++i) for (int j = 0; j < c1; ++j) f1 >> m1[i][j];
    f1.close();

    std::ifstream f2(file2);
    int r2, c2;
    f2 >> r2 >> c2;
    Matrix m2(r2, std::vector<double>(c2));
    for (int i = 0; i < r2; ++i) for (int j = 0; j < c2; ++j) f2 >> m2[i][j];
    f2.close();

    // Calcula os elementos
    std::vector<std::pair<std::string, double>> results;
    int count = 0;
    int row = start_row;
    int col = start_col;

    while (count < num_elements && row < r1) {
        double sum = 0;
        for (int k = 0; k < c1; ++k) {
            sum += m1[row][k] * m2[k][col];
        }
        std::string pos = "c" + std::to_string(row + 1) + std::to_string(col + 1);
        results.push_back({pos, sum});

        count++;
        col++;
        if (col == m2_cols) {
            col = 0;
            row++;
        }
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end_time - start_time;

    // Salva o resultado
    std::ofstream outFileStream(outfile);
    outFileStream << r1 << " " << m2_cols << std::endl;
    for(const auto& p : results) {
        outFileStream << p.first << " " << p.second << std::endl;
    }
    outFileStream << duration.count() << std::endl;
    outFileStream.close();
}


int main(int argc, char* argv[]) {
    // Modo chamado com argumentos extras para fazer o cálculo. Modo filho
    if (argc == 9 && std::string(argv[1]) == "--child") {
        child_process_work(
            std::atoi(argv[2]), // start_row
            std::atoi(argv[3]), // start_col
            std::atoi(argv[4]), // num_elements
            std::atoi(argv[5]), // m2_cols
            std::string(argv[6]), // file1
            std::string(argv[7]), // file2
            std::string(argv[8])  // outfile
        );
        return 0;
    }

    // Modo orquestrador que cria os processos filhos. Modo pai
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " arquivo_matriz1 arquivo_matriz2 P" << std::endl;
        return 1;
    }

    std::string file1_name = argv[1];
    std::string file2_name = argv[2];
    int P = std::atoi(argv[3]);

    // Lê as dimensões para calcular a distribuição
    std::ifstream f1(file1_name);
    int n1, m1_cols;
    f1 >> n1 >> m1_cols;
    f1.close();

    std::ifstream f2(file2_name);
    int n2, m2_cols;
    f2 >> n2 >> m2_cols;
    f2.close();

    int total_elements = n1 * m2_cols;
    int num_processes = std::ceil((double)total_elements / P);

    std::vector<PROCESS_INFORMATION> pi_vector;
    
    int element_index = 0;
    for (int i = 0; i < num_processes; ++i) {
        int start_row = element_index / m2_cols;
        int start_col = element_index % m2_cols;
        int num_elements = std::min(P, total_elements - element_index);
        std::string outfile = "resultado_processo_" + std::to_string(i) + ".txt";

        std::string command = std::string(argv[0]) + " --child " +
                              std::to_string(start_row) + " " +
                              std::to_string(start_col) + " " +
                              std::to_string(num_elements) + " " +
                              std::to_string(m2_cols) + " " +
                              file1_name + " " + file2_name + " " +
                              outfile;

        STARTUPINFO si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));

        if (!CreateProcess(NULL,   
            (char*)command.c_str(), 
            NULL,          
            NULL,           
            FALSE,          
            0,             
            NULL,          
            NULL,         
            &si,            
            &pi)           
        ) {
            std::cerr << "CreateProcess failed (" << GetLastError() << ")." << std::endl;
            return 1;
        }
        pi_vector.push_back(pi);
        element_index += P;
    }

    // Espera todos os processos filhos terminarem
    for (const auto& pi : pi_vector) {
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
    
    std::cout << num_processes << " processos concluiram a execucao." << std::endl;
    return 0;
}