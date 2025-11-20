# Agenda de Contatos em C

Este projeto é um sistema simples de agenda de contatos desenvolvido em **linguagem C**, permitindo cadastrar, listar, buscar e remover contatos, com validação de e-mail e telefone.

O programa armazena os contatos em memória usando `struct` e utiliza funções para organizar o código.

---

## Funcionalidades

✔ Cadastrar contato  
✔ Validar telefone (somente números)  
✔ Validar e-mail (deve conter '@' e '.')  
✔ Impedir duplicação por nome, e-mail ou telefone  
✔ Buscar contato pelo nome (case insensitive)  
✔ Remover contato  
✔ Listar todos os contatos

---

## Estrutura do Programa

| Função | Objetivo |
|--------|----------|
| `adicionarContato()` | Cadastra um novo contato |
| `listarContatos()` | Mostra todos os contatos cadastrados |
| `buscarContato()` | Pesquisa contato pelo nome |
| `removerContato()` | Exclui contato existente |
| `duplicado()` | Verifica se já existe contato com mesmo nome, telefone ou e-mail |
| `validarEmail()` | Confere se o e-mail é válido |
| `validarTelefone()` | Confere se o telefone contém apenas números |

---

## Como Compilar e Executar

###  Linux / Mac (gcc)

```bash
gcc agenda.c -o agenda
./agenda
