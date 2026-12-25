// Calculadora C++17 — console interativo com histórico.
//
// Uso:
//   ./calculadora               modo interativo
//   ./calculadora "2 + 3 * 4"   calcula e sai
//
// Exemplos: 2+3*4, (10-4)/3, 2^10, sqrt(144), 200*10%, pi*2, -5+3
// Comandos: historico | limpar | ajuda | sair
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "calculadora.hpp"

namespace {

// Inteiro sem casas decimais; senão, até 10 casas significativas.
std::string formatar(double valor) {
    std::ostringstream saida;
    if (valor == static_cast<long long>(valor) && std::abs(valor) < 1e15)
        saida << static_cast<long long>(valor);
    else
        saida << std::setprecision(10) << valor;
    return saida.str();
}

void ajuda() {
    std::cout
        << "Digite uma expressao e aperte Enter. Exemplos: 2+3*4, "
           "(10-4)/3,\n2^10, sqrt(144), 200*10%, pi*2, -5+3.\n"
           "Comandos: historico | limpar | ajuda | sair\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc > 1) {  // expressão direto na linha de comando
        std::string expressao;
        for (int i = 1; i < argc; ++i) {
            if (i > 1) expressao += ' ';
            expressao += argv[i];
        }
        try {
            std::cout << formatar(calculadora::calcular(expressao)) << '\n';
            return 0;
        } catch (const std::exception& e) {
            std::cerr << "Erro: " << e.what() << '\n';
            return 1;
        }
    }

    std::vector<std::pair<std::string, double>> historico;
    std::cout << "Calculadora C++ — digite 'ajuda' ou 'sair'.\n";
    std::string linha;
    while (true) {
        std::cout << ">>> " << std::flush;
        if (!std::getline(std::cin, linha)) {
            std::cout << '\n';
            break;
        }
        if (linha.empty()) continue;
        if (linha == "sair" || linha == "exit" || linha == "quit") break;
        if (linha == "ajuda") {
            ajuda();
            continue;
        }
        if (linha == "historico") {
            if (historico.empty()) std::cout << "(historico vazio)\n";
            for (std::size_t i = 0; i < historico.size(); ++i)
                std::cout << std::setw(3) << (i + 1) << ". "
                          << historico[i].first << " = "
                          << formatar(historico[i].second) << '\n';
            continue;
        }
        if (linha == "limpar") {
            historico.clear();
            std::cout << "Historico limpo.\n";
            continue;
        }
        try {
            const double resultado = calculadora::calcular(linha);
            historico.emplace_back(linha, resultado);
            std::cout << formatar(resultado) << '\n';
        } catch (const std::exception& e) {
            std::cout << "Erro: " << e.what() << '\n';
        }
    }
    return 0;
}
