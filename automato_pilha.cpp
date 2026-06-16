#include <iostream>
#include <string>

/*
    Implementacao de um Automato de Pilha Deterministico (PDA)
    Linguagem reconhecida:
        L = { a^n b^n | n >= 1 }

    Exemplos aceitos:
        ab, aabb, aaabbb

    Exemplos rejeitados:
        "", a, b, abb, aab, ba, abc

    1. Ponteiro de Fita (Leitura): Utilizamos um ponteiro de caracteres (const char*) 
       para percorrer a string de entrada caractere por caractere de forma explicita.
    2. Ponteiro de Pilha (Stack Pointer): Implementamos nossa propria estrutura de pilha
       dinamica usando nos encadeados (No* topo), onde a insercao (push) e remocao (pop)
       sao feitas manipulando ponteiros diretamente em memoria.
*/

enum class Estado {
    Inicial,
    LendoA,
    LendoB,
    Aceitacao,
    Rejeicao
};

// Estrutura de No para a Pilha Encadeada Dinamica
struct No {
    char valor;
    No* proximo;

    No(char val, No* prox = nullptr) : valor(val), proximo(prox) {}
};

class AutomatoDePilha {
private:
    static constexpr char MARCADOR_FUNDO = 'Z';
    static constexpr char SIMBOLO_A = 'A';

    // Ponteiro de Pilha (Stack Pointer): aponta para o topo da pilha
    No* topo;
    Estado estadoAtual;

    // Inserir elemento (Push) usando ponteiros
    void empilhar(char valor) {
        No* novoNo = new No(valor, topo);
        topo = novoNo; // O ponteiro de topo agora aponta para o novo no
    }

    // Remover elemento (Pop) usando ponteiros
    bool desempilhar() {
        if (topo == nullptr) {
            return false;
        }
        No* noRemovido = topo;    // Guarda o topo atual
        topo = topo->proximo;     // Atualiza o ponteiro do topo para o proximo
        delete noRemovido;        // Libera a memoria desalocada
        return true;
    }

    // Limpar toda a pilha para evitar vazamento de memoria (Memory Leak)
    void limparPilha() {
        while (topo != nullptr) {
            desempilhar();
        }
    }

    bool topoEh(char simbolo) const {
        return topo != nullptr && topo->valor == simbolo;
    }

    bool desempilharSeguro() {
        if (topo == nullptr) {
            estadoAtual = Estado::Rejeicao;
            return false;
        }
        desempilhar();
        return true;
    }

    bool simboloValido(char c) const {
        return c == 'a' || c == 'b';
    }

public:
    AutomatoDePilha() : topo(nullptr), estadoAtual(Estado::Inicial) {
        empilhar(MARCADOR_FUNDO);
    }

    // Destrutor para garantir que a memoria da pilha seja totalmente desalocada
    ~AutomatoDePilha() {
        limparPilha();
    }

    void resetar() {
        limparPilha();
        estadoAtual = Estado::Inicial;
        empilhar(MARCADOR_FUNDO);
    }

    bool processar(const std::string& entrada) {
        resetar();

        // 1. PONTEIRO DA FITA (INDICE DE LEITURA):
        // Usamos um ponteiro de caractere para percorrer a string de entrada de forma explicita.
        const char* ptr = entrada.c_str();

        while (*ptr != '\0') {
            char c = *ptr;

            if (!simboloValido(c)) {
                estadoAtual = Estado::Rejeicao;
                return false;
            }

            const char charTopo = (topo == nullptr) ? '\0' : topo->valor;

            switch (estadoAtual) {
                case Estado::Inicial:
                    if (c == 'a' && charTopo == MARCADOR_FUNDO) {
                        empilhar(SIMBOLO_A);
                        estadoAtual = Estado::LendoA;
                    } else {
                        estadoAtual = Estado::Rejeicao;
                        return false;
                    }
                    break;

                case Estado::LendoA:
                    if (c == 'a' && charTopo == SIMBOLO_A) {
                        empilhar(SIMBOLO_A);
                    } else if (c == 'b' && charTopo == SIMBOLO_A) {
                        if (!desempilharSeguro()) {
                            return false;
                        }
                        estadoAtual = Estado::LendoB;
                    } else {
                        estadoAtual = Estado::Rejeicao;
                        return false;
                    }
                    break;

                case Estado::LendoB:
                    if (c == 'b' && charTopo == SIMBOLO_A) {
                        if (!desempilharSeguro()) {
                            return false;
                        }
                    } else {
                        estadoAtual = Estado::Rejeicao;
                        return false;
                    }
                    break;

                case Estado::Aceitacao:
                case Estado::Rejeicao:
                    return false;
            }

            // Avanca o ponteiro da fita para o proximo caractere
            ptr++;
        }

        if (estadoAtual == Estado::LendoB && topoEh(MARCADOR_FUNDO)) {
            estadoAtual = Estado::Aceitacao;
            return true;
        }

        estadoAtual = Estado::Rejeicao;
        return false;
    }
};

int main() {
    AutomatoDePilha automato;

    const std::string testes[] = {
        "",
        "a",
        "b",
        "ab",
        "aabb",
        "aaabbb",
        "aaaabbbb",
        "abb",
        "aab",
        "ba",
        "abab",
        "abc",
        "aaaaabbbbb"
    };

    std::cout << "Automato de Pilha (com Ponteiros) para L = { a^n b^n | n >= 1 }\n\n";

    for (const std::string& entrada : testes) {
        const bool aceita = automato.processar(entrada);

        std::cout << "Entrada: \"" << entrada << "\" -> "
                  << (aceita ? "ACEITA" : "REJEITA") << '\n';
    }

    return 0;
}