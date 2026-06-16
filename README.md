# Autômato de Pilha Determinístico (PDA) em C++

Este projeto apresenta uma implementação didática e performática de um **Autômato de Pilha Determinístico (PDA - Pushdown Automaton)** desenvolvido em C++. 


## O Conceito de um Autômato de Pilha

Um **Autômato de Pilha** é um modelo matemático de computação (uma extensão dos Autômatos Finitos) que utiliza uma memória auxiliar estruturada como **Pilha (LIFO - Last In, First Out)**. 

Essa pilha permite ao autômato reconhecer linguagens livres de contexto, ou seja, linguagens que exigem contagem ou memória de longo termo, o que não é possível fazer com autômatos finitos simples (como os DFAs).

O autômato é composto por:
1. **Fita de Entrada:** Onde a palavra a ser processada está gravada.
2. **Controle Finito (Estados):** Controla o fluxo de estados em que o sistema se encontra baseado no caractere lido e no símbolo que está no topo da pilha.
3. **Pilha:** A memória auxiliar de armazenamento e consulta rápidos.

---

## O que esta Implementação Faz e Demonstra

Este programa reconhece a clássica linguagem livre de contexto:
$$L = \{ a^n b^n \mid n \ge 1 \}$$

Isso significa que o autômato aceita palavras compostas por uma sequência de caracteres `'a'` seguidos por uma quantidade **exatamente igual** de caracteres `'b'` (ex: `ab`, `aabb`, `aaabbb`), e rejeita quaisquer outras combinações (ex: `aab`, `abb`, `ba`, `abc`, etc.).

### Demonstração Prática e Explícita de Ponteiros

Para fins acadêmicos, em vez de usarmos as bibliotecas prontas do C++ (como `std::stack`), esta implementação torna os conceitos lógicos de ponteiros **totalmente explícitos no código**:

1. **Ponteiro da Fita (Índice de Leitura):** 
   Utilizamos um ponteiro de caractere explícito (`const char* ptr`) para apontar diretamente para o endereço de memória atual na string de entrada. Ele avança manualmente (`ptr++`) caractere por caractere até o terminador nulo (`\0`).
   
2. **Ponteiro da Pilha (Stack Pointer):**
   Implementamos nossa própria pilha encadeada dinâmica. Definimos uma estrutura de dados `No` e mantemos um ponteiro de topo (`No* topo`). 
   * As operações de empilhar (`push`) alocam novos nós dinamicamente com `new` e reposicionam o ponteiro de topo.
   * As operações de desempilhar (`pop`) ajustam os ponteiros e liberam a memória antiga explicitamente usando `delete`.

---

## Pré-requisitos

Para compilar e rodar este projeto, você precisará possuir em sua máquina:

1. **Compilador C++ (que suporte C++11 ou superior):**
   * No **Windows**: GCC via [MinGW-w64](https://www.mingw-w64.org/) ou o compilador do [Visual Studio (MSVC)](https://visualstudio.microsoft.com/).
   * No **Linux/macOS**: O compilador padrão `g++` ou `clang`.

Você pode verificar se já possui o `g++` instalado rodando o seguinte comando no seu terminal:
```bash
g++ --version
```

---

## Como Compilar e Rodar

Abra o seu terminal (Prompt de Comando, PowerShell ou Terminal do Linux/macOS) na pasta onde se encontra o arquivo `automato_pilha.cpp` e execute os comandos abaixo:

### 1. Compilação
Use o `g++` para compilar o código-fonte em um executável:

* No **Windows, Linux ou macOS** (comando padrão):
```bash
g++ -O2 -Wall -Wextra automato_pilha.cpp -o automato_pilha
```

### 2. Execução
Após a compilação, execute o arquivo gerado:

* No **Windows** (PowerShell ou Prompt de Comando):
```powershell
.\automato_pilha.exe
```

* No **Linux ou macOS**:
```bash
./automato_pilha
```

---

## Saída Esperada do Programa

O programa roda automaticamente uma bateria de testes pré-definida e imprime se cada palavra de teste foi aceita ou rejeitada. A saída esperada é:

```text
Automato de Pilha (com Ponteiros) para L = { a^n b^n | n >= 1 }

Entrada: "" -> REJEITA
Entrada: "a" -> REJEITA
Entrada: "b" -> REJEITA
Entrada: "ab" -> ACEITA
Entrada: "aabb" -> ACEITA
Entrada: "aaabbb" -> ACEITA
Entrada: "aaaabbbb" -> ACEITA
Entrada: "abb" -> REJEITA
Entrada: "aab" -> REJEITA
Entrada: "ba" -> REJEITA
Entrada: "abab" -> REJEITA
Entrada: "abc" -> REJEITA
Entrada: "aaaaabbbbb" -> ACEITA
```
