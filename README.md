# Calculadora em C++

![Calculadora em C++17 — terminal com histórico](imagens/capa.jpg)

A mesma calculadora que eu fiz em Python, agora em C++17. Queria ver o que mudava escrevendo o mesmo parser numa linguagem compilada: muda o cuidado com tipo, com memória e com erro — a lógica é a mesma, a disciplina é outra.

Nada de biblioteca externa. Tokenizador e parser descendente recursivo escritos à mão, só com a biblioteca padrão.

## Como compilar e usar

Precisa de `g++` (ou outro compilador C++17) e `make`:

```bash
make
./calculadora               # modo interativo
./calculadora "2 + 3 * 4"   # calcula direto e sai
```

```
>>> 2 ^ 10
1024
>>> sqrt(144) + 10%
12.1
>>> historico
  1. 2 ^ 10 = 1024
  2. sqrt(144) + 10% = 12.1
```

Comandos: `historico`, `limpar`, `ajuda`, `sair`.

## Diferenças pra versão em Python

- Potência é `^` aqui, que é como a gente escreve no caderno (`2 ^ 3 ^ 2` = 512)
- A lógica mora num header só, `calculadora.hpp`, e o `main.cpp` cuida só do terminal — dá pra reaproveitar o parser em outro programa incluindo o arquivo
- Erro vira exceção (`std::runtime_error`) com mensagem, nunca crash

O resto é igual: precedência, parênteses, porcentagem (`200 * 10%`), módulo (`10 % 3`), funções `sqrt/abs/sin/cos/tan/log/ln` e constantes `pi`/`e`.

## Arquivos

| Arquivo | O que é |
|---|---|
| `calculadora.hpp` | tokenizador + parser + `calcular()` |
| `main.cpp` | terminal interativo e histórico |
| `testes.cpp` | testes com `assert` |
| `Makefile` | `make`, `make test`, `make clean` |

## Testes

```bash
make test
```

## Licença

MIT — pode usar, estudar e adaptar.

---

[Walysson Lima](https://github.com/waissow) · Fortaleza/CE · Engenharia de IA & Química
