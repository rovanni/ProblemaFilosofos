/******************************************************************************
 * Problema dos Filósofos - C++ (com menu interativo e limite de rodadas)
 *
 * Este programa simula o clássico problema da concorrência conhecido como
 * "Problema dos Filósofos", utilizando três estratégias distintas de
 * sincronização para evitar deadlocks e starvation:
 *   1. std::lock
 *   2. std::scoped_lock
 *   3. Semáforo (counting_semaphore)
 *
 * O usuário pode escolher qual solução aplicar através de um menu interativo.
 * Cada filósofo irá "comer" um número limitado de vezes, definido por
 * MAX_REFEICOES, e as threads encerram após atingir esse limite.
 *
 * Desenvolvido para fins educacionais e demonstração de técnicas de
 * sincronização de threads em C++ moderno (C++20).
 *
 * Autor: Luciano Rovanni
 * Data: 04/10/2025
 ******************************************************************************/
/*
    ========================
    == BIBLIOTECAS UTILIZADAS
    ========================
    <iostream>: Para imprimir mensagens no console.
    <string>: Para manipulação de textos.
    <thread>: Para criação e gerenciamento das threads (filósofos).
    <chrono>: Para simular o tempo de comer e pensar.
    <mutex>: Para criar os garfos exclusivos com lock.
    <random>: Para gerar tempos aleatórios e evitar starvation.
    <semaphore>: Usado na terceira solução para limitar acesso simultâneo.
*/
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <mutex>
#include <random>
#include <semaphore>

using namespace std;
using namespace chrono;
using namespace this_thread;

// ========================
// == VARIÁVEIS GLOBAIS
// ========================

// Número de filósofos (e garfos)
const auto n = 4;

// Cada mutex representa um garfo
mutex garfos[n];

// Mutex para organizar as mensagens de saída
mutex monitor;

// Semáforo para limitar filósofos tentando comer (usado na solução 3)
std::counting_semaphore<2> sem(2);

// Número máximo de vezes que cada filósofo poderá comer
const int MAX_REFEICOES = 5;

// ==========================
// == SOLUÇÃO 1: std::lock
// ==========================
void filosofo(int id) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(100, 500);

    // Cada filósofo vai comer MAX_REFEICOES vezes
    for (int refeicao = 0; refeicao < MAX_REFEICOES; ++refeicao) {
        auto& garfo_esquerdo = garfos[id];
        auto& garfo_direito = garfos[(id + 1) % n];

        // Bloqueia os dois garfos de forma segura
        lock(garfo_esquerdo, garfo_direito);

        // Seção crítica: filósofo comendo
        monitor.lock();
        cout << "Filosofo " << (id + 1) << " comendo (" << refeicao + 1 << "/" << MAX_REFEICOES << ")" << endl;
        monitor.unlock();
        sleep_for(seconds(1)); // Simula o tempo comendo

        // Libera os garfos
        garfo_direito.unlock();
        garfo_esquerdo.unlock();

        // Tempo aleatório pensando
        sleep_for(milliseconds(dis(gen)));
    }
}

// ================================
// == SOLUÇÃO 2: std::scoped_lock
// ================================
void filosofo2(int id) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(100, 500);

    // Cada filósofo vai comer MAX_REFEICOES vezes
    for (int refeicao = 0; refeicao < MAX_REFEICOES; ++refeicao) {
        auto& garfo_esquerdo = garfos[id];
        auto& garfo_direito = garfos[(id + 1) % n];

        // Bloqueia garfos dentro do escopo, desbloqueia automaticamente
        {
            scoped_lock lock(garfo_esquerdo, garfo_direito);
            monitor.lock();
            cout << "Filosofo " << (id + 1) << " comendo (" << refeicao + 1 << "/" << MAX_REFEICOES << ")" << endl;
            monitor.unlock();
            sleep_for(seconds(1));
        }

        sleep_for(milliseconds(dis(gen)));
    }
}

// ==============================
// == SOLUÇÃO 3: Usando Semáforo
// ==============================
void filosofo3(int id) {
    // Cada filósofo vai comer MAX_REFEICOES vezes
    for (int refeicao = 0; refeicao < MAX_REFEICOES; ++refeicao) {
        // Garante que somente N-1 filósofos tentem pegar garfos ao mesmo tempo
        sem.acquire();

        auto& garfo_esquerdo = garfos[id];
        auto& garfo_direito = garfos[(id + 1) % n];

        // Bloqueia garfos dentro do escopo, desbloqueia automaticamente
        {
            scoped_lock lock(garfo_esquerdo, garfo_direito);
            monitor.lock();
            cout << "Filosofo " << (id + 1) << " comendo (" << refeicao + 1 << "/" << MAX_REFEICOES << ")" << endl;
            monitor.unlock();
            sleep_for(seconds(1));
        }

        // Libera o semáforo
        sem.release();
        sleep_for(milliseconds(100)); // Tempo pensando
    }
}

// ===========================
// == FUNÇÃO PRINCIPAL (main)
// ===========================
int main() {
    int escolha = 0;

    // Menu para selecionar a solução
    cout << "Escolha a solucao do problema dos filosofos:\n"
        "1. Usando std::lock\n"
        "2. Usando std::scoped_lock\n"
        "3. Usando semaforo\n"
        "Opcao: ";
    cin >> escolha;

    // Ponteiro para função: recebe a opção do usuário
    void (*funcao_filosofos)(int) = nullptr;
    switch (escolha) {
    case 1:
        funcao_filosofos = filosofo;
        break;
    case 2:
        funcao_filosofos = filosofo2;
        break;
    case 3:
        funcao_filosofos = filosofo3;
        break;
    default:
        cout << "Opcao invalida!" << endl;
        return 1;
    }

    // Cria as threads dos filósofos usando a função escolhida
    thread filosofos[n];
    for (auto i = 0; i < n; ++i) {
        filosofos[i] = thread(funcao_filosofos, i);
    }

    // Aguarda todas as threads terminarem (quando cada filósofo comer MAX_REFEICOES vezes)
    for (auto& f : filosofos) {
        f.join();
    }
    return 0;
}
