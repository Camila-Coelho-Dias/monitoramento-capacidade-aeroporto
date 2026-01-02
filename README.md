![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white) ![License](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)

# Análise de Lotação Máxima - Aeroporto

Este projeto apresenta uma solução em linguagem C para o desafio de monitoramento de capacidade de salas de espera, com foco em performance, robustez e boas práticas de Engenharia de Software.

### Explicação Funcional

**O Problema:** É necessário dimensionar o tamanho da sala de espera para que nenhum passageiro fique sem assento, mas sem desperdiçar espaço.

## 1. Explicação Funcional (Para Consultores/Negócios)

**A Solução:**
Desenvolvemos um "simulador de fluxo" cronológico. Imagine que o sistema organiza todos os horários de voos em uma linha do tempo. Ele percorre o dia minuto a minuto:
1. Quando um passageiro chega, o sistema conta **+1** ocupação.
2. Quando um passageiro sai, o sistema conta **-1** ocupação.

**Precisão do Cálculo:**
O sistema foi configurado com uma regra de "troca eficiente": se um passageiro sai da sala no exato momento em que outro entra, o sistema libera o lugar antes de ocupá-lo novamente. Isso garante que não contaremos uma superlotação falsa, entregando o número real e econômico de assentos necessários.

---

## 2. Explicação Técnica (Para Desenvolvedores)

A solução foi implementada utilizando a linguagem **C**, priorizando baixo consumo de memória e alta performance.

### Arquitetura e Decisões de Design
* **Modularização:** A lógica de negócio (`calcular_lotacao_maxima`) foi completamente desacoplada da interface de entrada/saída (`main`). Isso facilita a criação de testes unitários e reutilização do código.
* **Clean Code:** Utilização de constantes (`#define`) para evitar "números soltos" e manter a facilidade de manutenção caso as regras de limites (N=100) mudem.
* **Desenvolvimento Defensivo:** Implementação de validações rigorosas para garantir que `N` e os horários de tempo `t` estejam dentro dos limites do enunciado, prevenindo comportamentos indefinidos.

### Algoritmo: Two Pointers (Sweep Line)
Em vez de simular cada minuto (o que seria lento), utilizamos a abordagem de **Dois Ponteiros** após a ordenação dos vetores.
1.  Os vetores de entrada e saída são ordenados independentemente ($O(N \log N)$).
2.  Percorremos ambas as listas simultaneamente com ponteiros `i` e `j`.
3.  **Complexidade:**
    * **Tempo:** $O(N \log N)$ dominado pela ordenação (`qsort`). A varredura é linear $O(N)$.
    * **Espaço:** $O(N)$ para armazenamento dos vetores.

### Regra de Desempate
Para atender ao requisito de que "saída simultânea à entrada não gera lotação extra", o algoritmo prioriza o processamento da saída:
```c
if (entradas[i] < saidas[j]) {
    // Processa entrada
} else {
    // Processa saída (cobre o caso > e o caso ==)
}

###

## Pré-requisitos

Para testar este código, você precisará de:
- Compilador C: GCC (recomendado via MSYS2 no Windows ou nativo no Linux/macOS).
- Terminal: Bash, PowerShell ou o terminal integrado do VS Code.

## Estrutura de Arquivos

- `main.c`: Código-fonte com a lógica de Linha de Varredura.
- `main.exe`: Executável (gerado após a compilação).
- `.vscode/`: Pasta contendo `tasks.json` e `launch.json` para automação no VS Code.

## Como Testar (Passo a Passo)

1.  **Preparação**
    Certifique-se de que você está na pasta do projeto. No terminal do VS Code, utilize:
    ```bash
    cd "/c/Caminho/Para/Sua/Pasta/TesteAero"
    ```

2.  **Execução**
    Execute o programa no terminal:
    ```bash
    ./main.exe
    ```

3.  **Entrada de Dados (Exemplo para teste)**
    O programa aguarda as informações linha por linha. Você pode copiar e colar o bloco abaixo no terminal após iniciar o programa:

    **Exemplo 1 (Cenário de pico):**
    ```plaintext
    3
    1 5 7
    9 13 12
    ```
    Resultado esperado: 3

    **Exemplo 2 (Cenário de rotatividade rápida):**
    ```plaintext
    4
    1 4 8 10
    3 8 10 17
    ```
    Resultado esperado: 1
