#include <iostream>
#include <vector>
#include <thread>
#include <numeric>

using namespace std;

// Definindo o tamanho do vetor e o número de threads como constantes
const int X = 10000;
const int Y = 11;

// Variáveis globais para os dados e os resultados
vector<int> global_numbers(X);
vector<long long> global_results(Y);

// Função que cada thread vai executar, acessando os vetores globais diretamente.
void sumPart(int thread_id, int start, int end) {
    long long local_sum = 0;
    for (int i = start; i < end; ++i) {
        local_sum += global_numbers[i];
    }
    // Armazena o resultado na posição correspondente do vetor global de resultados
    global_results[thread_id] = local_sum;
}

int main() {
    // Inicializando o vetor principal com valores de exemplo
    for (int i = 0; i < X; ++i) {
        global_numbers[i] = i + 1;
    }

    vector<thread> threads;

    // Calculando o tamanho de cada setor e o resto
    int part_size = X / Y;
    int remainder = X % Y;

    // Criando e lançando as threads
    int start_index = 0;
    for (int i = 0; i < Y; ++i) {
        int end_index = start_index + part_size;
        
        // O último setor pega o resto
        if (i == Y - 1) {
            end_index += remainder;
        }

        // Cria a thread e a adiciona ao vetor de threads
        // Passamos o ID da thread e os índices de início e fim
        threads.emplace_back(sumPart, i, start_index, end_index);
        
        // Atualiza o índice inicial para a próxima thread
        start_index = end_index;
    }

    // Esperando todas as threads terminarem
    for (auto& thread : threads) {
        thread.join();
    }

    /// Somando os resultados de cada thread para obter o total
    long long total_sum = 0;
    for (const auto& result : global_results) {
        total_sum += result;
    }

    // Calculando a média
    double average = static_cast<double>(total_sum) / X;

    cout << "A soma total do vetor é: " << total_sum << endl;
    cout << "A média do vetor é: " << average << endl;
    
    return 0;
}