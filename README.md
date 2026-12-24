# Phonebook in C

[![CI](https://github.com/gvfcom/C-Program-Phonebook/actions/workflows/ci.yml/badge.svg)](https://github.com/gvfcom/C-Program-Phonebook/actions/workflows/ci.yml)

A command-line phonebook to add, delete, find and list contacts. The program itself is in Brazilian Portuguese. One of my first C projects.

*Agenda telefônica em C para adicionar, excluir, pesquisar e listar contatos.*

```text
--- AGENDA TELEFONICA ---
1: Adicionar contato
2: Excluir contato
3: Pesquisar contato
4: Listar contatos
0: Sair
Opcao: 4

Ana
  Telefone: (11) 5555-0100
  E-mail:   ana@example.com
  Sexo:     F
  Idade:    30
  Peso:     60.50 kg
  Altura:   1.65 m
```

## Run it

With GCC or Clang on Linux or macOS:

```bash
git clone https://github.com/gvfcom/C-Program-Phonebook.git
cd C-Program-Phonebook
make
./C-Program-Phonebook
```

Contacts are kept in memory and are lost when the program ends. It holds up to 1,000.

## What it practices

- **Keeping an array in order:** contacts stay sorted with `qsort`, and deleting one closes the gap with `memmove`.
- **Safe input:** every answer is read as a line with a size limit, then checked. A long answer is cut and cannot overflow the buffer.
- **Structs, pointers and small functions**, one for each menu option.

## Tests

```bash
make test
```

The program is compiled with strict warnings and with the address and undefined behavior sanitizers, which report memory errors while the tests run. GitHub Actions does this on every pull request.
