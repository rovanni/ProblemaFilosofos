# Problema dos Filósofos — C++ (com menu interativo e limite de rodadas)

> [!IMPORTANT]
> **Aviso sobre treino de IA:** o autor não consente com o uso deste projeto para treinar modelos de IA, pela Anthropic ou por qualquer outra empresa. Declaração completa: [AI_TRAINING_NOTICE.md](AI_TRAINING_NOTICE.md#português).

Este projeto implementa o clássico **Problema dos Filósofos** da computação concorrente, usando diferentes técnicas de sincronização em C++20. O objetivo é demonstrar abordagens modernas para evitar *deadlock* e *starvation*.

## Funcionalidades

- **Menu interativo**: escolha entre três estratégias de sincronização.
- **Limite de refeições**: cada filósofo pode comer apenas um número pré-definido de vezes (`MAX_REFEICOES`).
- **Saída clara**: exibe no console o progresso dos filósofos.

## Estratégias de Sincronização

1. **std::lock**  
   Utiliza locks múltiplos para garantir a aquisição sem deadlock.

2. **std::scoped_lock**  
   Usa `std::scoped_lock` para adquirir múltiplos mutexes simultaneamente de forma segura.

3. **Semáforo (`std::counting_semaphore`)**  
   Limita o número de filósofos que podem tentar pegar os garfos, evitando deadlock.

## Como Funciona

- No início, o usuário seleciona a estratégia desejada através do menu.
- Filósofos e garfos são representados por threads e mutexes/semaphores.
- Cada filósofo alterna entre pensar e comer, respeitando o limite de rodadas.
- O tempo de pensar/comer é aleatório para ilustrar a concorrência real.

## Bibliotecas Utilizadas

- `<iostream>`: Saída de mensagens no console.
- `<string>`: Manipulação de textos.
- `<thread>`: Criação e controle de threads.
- `<chrono>`: Esperas e temporizações.
- `<mutex>`: Exclusão mútua (locks para os garfos).
- `<random>`: Geração de tempos aleatórios.
- `<semaphore>`: Controle de acesso simultâneo (na terceira solução).

## Requisitos

- **C++20** (compilador com suporte a `<semaphore>` e `<scoped_lock>`).

## Compilação e Execução

```bash
g++ -std=c++20 -pthread main.cpp -o filosofos
./filosofos
```

## Exemplo de Execução

```
Escolha a solução para o problema dos filósofos:
1 - Usando std::lock
2 - Usando std::scoped_lock
3 - Usando counting_semaphore
Opção: 1

Filósofo 0 está pensando...
Filósofo 1 está pensando...
...
```

## Autor

- Luciano Rovanni  
- Data: 04/10/2025

---

Esta implementação tem fins **educacionais** e demonstra técnicas seguras de programação concorrente em C++. Sinta-se à vontade para contribuir ou sugerir melhorias!
