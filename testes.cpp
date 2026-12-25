// Testes simples com assert — rode com: make test
#include <cassert>
#include <cmath>
#include <iostream>

#include "calculadora.hpp"

using calculadora::calcular;

static bool perto(double a, double b) { return std::fabs(a - b) < 1e-9; }

static bool lancaErro(const std::string& expressao) {
    try {
        calcular(expressao);
        return false;
    } catch (const std::exception&) {
        return true;
    }
}

int main() {
    // Operações básicas e precedência
    assert(perto(calcular("2 + 3"), 5));
    assert(perto(calcular("2 + 3 * 4"), 14));
    assert(perto(calcular("(2 + 3) * 4"), 20));
    assert(perto(calcular("(10 - 4) / 3"), 2));
    assert(perto(calcular("10 % 3"), 1));

    // Potência associativa à direita, unário e porcentagem
    assert(perto(calcular("2 ^ 10"), 1024));
    assert(perto(calcular("2 ^ 3 ^ 2"), 512));
    assert(perto(calcular("-5 + 3"), -2));
    assert(perto(calcular("200 * 10%"), 20));

    // Funções e constantes
    assert(perto(calcular("sqrt(144)"), 12));
    assert(perto(calcular("abs(-7)"), 7));
    assert(perto(calcular("log(1000)"), 3));

    // Erros devem lançar exceção, nunca quebrar
    assert(lancaErro(""));
    assert(lancaErro("2 +"));
    assert(lancaErro("(2 + 3"));
    assert(lancaErro("2 / 0"));
    assert(lancaErro("foo(1)"));
    assert(lancaErro("2 $ 3"));

    std::cout << "Todos os testes passaram.\n";
    return 0;
}
