// Calculadora em C++17 — avaliador de expressões seguro (sem eval).
//
// Tokenizador + parser descendente recursivo escritos à mão:
// só entram números, operadores e funções conhecidas.
//
// Gramática (da menor para a maior precedência):
//   expressao := termo (("+" | "-") termo)*
//   termo     := fator (("*" | "/" | "%") fator)*
//   fator     := ("-" | "+") fator | potencia
//   potencia  := posfixo ("^" fator)?        // associativa à direita
//   posfixo   := primario "%"*               // 10% = 0.1 ("10 % 3" é módulo)
//   primario  := numero | constante
//              | funcao "(" expressao ")"
//              | "(" expressao ")"
#pragma once

#include <cctype>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace calculadora {

struct Token {
    enum class Tipo { Numero, Nome, Operador } tipo;
    std::string valor;
};

inline std::vector<Token> tokenizar(const std::string& texto) {
    std::vector<Token> tokens;
    std::size_t i = 0;
    while (i < texto.size()) {
        const char c = texto[i];
        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            std::size_t j = i;
            bool ponto = false;
            while (j < texto.size() &&
                   (std::isdigit(static_cast<unsigned char>(texto[j])) ||
                    texto[j] == '.')) {
                if (texto[j] == '.') {
                    if (ponto) break;
                    ponto = true;
                }
                ++j;
            }
            tokens.push_back({Token::Tipo::Numero, texto.substr(i, j - i)});
            i = j;
            continue;
        }
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            std::size_t j = i;
            while (j < texto.size() &&
                   (std::isalnum(static_cast<unsigned char>(texto[j])) ||
                    texto[j] == '_'))
                ++j;
            tokens.push_back({Token::Tipo::Nome, texto.substr(i, j - i)});
            i = j;
            continue;
        }
        if (std::string("+-*/%^()").find(c) != std::string::npos) {
            tokens.push_back({Token::Tipo::Operador, std::string(1, c)});
            ++i;
            continue;
        }
        throw std::runtime_error(std::string("Caractere invalido: ") + c);
    }
    return tokens;
}

class Parser {
  public:
    explicit Parser(std::vector<Token> tokens) : tokens_(std::move(tokens)) {}

    double analisar() {
        if (tokens_.empty()) throw std::runtime_error("Expressao vazia");
        const double valor = expressao();
        if (atual() != nullptr)
            throw std::runtime_error("Sobra na expressao: " + atual()->valor);
        return valor;
    }

  private:
    std::vector<Token> tokens_;
    std::size_t i_ = 0;

    const Token* atual() const {
        return i_ < tokens_.size() ? &tokens_[i_] : nullptr;
    }
    const Token* seguinte() const {
        return i_ + 1 < tokens_.size() ? &tokens_[i_ + 1] : nullptr;
    }
    bool aceitar(const std::string& valor) {
        const Token* tok = atual();
        if (tok != nullptr && tok->tipo == Token::Tipo::Operador &&
            tok->valor == valor) {
            ++i_;
            return true;
        }
        return false;
    }
    void esperar(const std::string& valor) {
        if (!aceitar(valor))
            throw std::runtime_error("Esperado '" + valor + "'");
    }

    double expressao() {
        double valor = termo();
        while (true) {
            if (aceitar("+"))
                valor += termo();
            else if (aceitar("-"))
                valor -= termo();
            else
                return valor;
        }
    }

    double termo() {
        double valor = fator();
        while (true) {
            if (aceitar("*")) {
                valor *= fator();
            } else if (aceitar("/")) {
                const double divisor = fator();
                if (divisor == 0) throw std::runtime_error("Divisao por zero");
                valor /= divisor;
            } else if (aceitar("%")) {
                const double divisor = fator();
                if (divisor == 0) throw std::runtime_error("Divisao por zero");
                valor = std::fmod(valor, divisor);
            } else {
                return valor;
            }
        }
    }

    double fator() {
        if (aceitar("-")) return -fator();
        if (aceitar("+")) return fator();
        return potencia();
    }

    double potencia() {
        const double base = posfixo();
        if (aceitar("^")) {
            const double expoente = fator();  // direita: 2^3^2 = 2^(3^2)
            const double resultado = std::pow(base, expoente);
            if (!std::isfinite(resultado))
                throw std::runtime_error("Potencia invalida");
            return resultado;
        }
        return base;
    }

    double posfixo() {
        double valor = primario();
        while (true) {
            const Token* tok = atual();
            if (tok == nullptr || tok->valor != "%") break;
            // "10 % 3" é módulo; "10%" (sem número depois) é porcentagem.
            const Token* prox = seguinte();
            if (prox != nullptr &&
                (prox->tipo == Token::Tipo::Numero || prox->valor == "("))
                break;
            ++i_;
            valor /= 100.0;
        }
        return valor;
    }

    double primario() {
        const Token* tok = atual();
        if (tok == nullptr) throw std::runtime_error("Expressao incompleta");
        if (tok->tipo == Token::Tipo::Numero) {
            const double valor = std::stod(tok->valor);
            ++i_;
            return valor;
        }
        if (tok->tipo == Token::Tipo::Nome) {
            const std::string nome = tok->valor;
            ++i_;
            if (nome == "pi") return 3.14159265358979323846;
            if (nome == "e") return 2.71828182845904523536;
            esperar("(");
            const double arg = expressao();
            esperar(")");
            double resultado;
            if (nome == "sqrt") resultado = std::sqrt(arg);
            else if (nome == "abs") resultado = std::fabs(arg);
            else if (nome == "sin") resultado = std::sin(arg);
            else if (nome == "cos") resultado = std::cos(arg);
            else if (nome == "tan") resultado = std::tan(arg);
            else if (nome == "log") resultado = std::log10(arg);
            else if (nome == "ln") resultado = std::log(arg);
            else throw std::runtime_error("Nome desconhecido: " + nome);
            if (std::isnan(resultado))
                throw std::runtime_error(nome + ": argumento invalido");
            return resultado;
        }
        if (tok->valor == "(") {
            ++i_;
            const double valor = expressao();
            esperar(")");
            return valor;
        }
        throw std::runtime_error("Token inesperado: " + tok->valor);
    }
};

// Avalia uma expressão matemática com segurança.
inline double calcular(const std::string& expressao) {
    return Parser(tokenizar(expressao)).analisar();
}

}  // namespace calculadora
