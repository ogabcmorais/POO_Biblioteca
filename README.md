# Biblioteca - Programacao Orientada a Objetos (UFPB, 2026.2)
## Aluno: Gabriel Costa Morais || Matrícula: 20250114526

Trabalho pratico da Unidade II. Tema herdado da Unidade I: uma **biblioteca** que
guarda um acervo de itens catalogados. Na Unidade I o acervo era um conjunto de
livros com autor, e o sistema contava quantos livros existiam. Aqui o dominio
cresceu para o que uma biblioteca universitaria realmente guarda: livros, revistas
e teses, todos catalogados da mesma forma (titulo, ano, uma ficha), mas cada um com
seus proprios detalhes e sua propria regra de uso.

A diferenca de regra de uso e o que molda a hierarquia: so o livro sai da biblioteca
por emprestimo; revistas e teses sao de consulta local. Por isso "poder ser emprestado"
e um contrato (`Emprestavel`) que apenas o livro cumpre, e nao um rotulo que todo item
carrega. O acervo e dono dos itens que guarda e so aceita novos itens pelo fim, via `+=`.

## Como compilar e rodar

Requisitos: compilador C++17 (g++ ou clang++), CMake 3.16+ e make.

```
make          # configura e compila
make roda     # compila e executa a demonstracao
make verifica # compila do zero sob o portao de avisos (-Werror), roda e confere que a ultima linha e vivos=0
make limpa    # apaga a pasta build/
```

A biblioteca das classes (`biblioteca`) e compilada com o portao de avisos da
Unidade I (`-Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
-Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion -Wformat=2 -Werror`).
Nenhuma classe usa `std::cout`: quem imprime e o `main.cpp` e os `operator<<`.

## As classes

| Classe | Papel | Forma de heranca |
|---|---|---|
| `ItemAcervo` | Base abstrata: o que a biblioteca cataloga (`tipo`, `detalhe`, `condicao` puras; `ficha` nao virtual) | nenhuma (raiz) |
| `Emprestavel` | Interface pura: contrato de quem pode sair por emprestimo (sem dados) | nenhuma (raiz) |
| `Livro` | Concreta final: item do acervo que tambem cumpre o contrato de emprestimo; guarda os contadores `vivos`/`criados` | multipla publica: `ItemAcervo` + `Emprestavel` |
| `Revista` | Concreta final: item de consulta local | publica: `ItemAcervo` |
| `Tese` | Concreta final: item de consulta local, com autor e orientador | publica: `ItemAcervo` |
| `Acervo` | Colecao polimorfica de itens; e dona deles (`unique_ptr`) | **privada**: `std::vector<std::unique_ptr<ItemAcervo>>` |

## Saida de `make roda`

(Trecho produzido pelo programa, depois da compilacao.)

```
=== 1. o acervo polimorfico ===
- Livro | autor: Machado de Assis | disponivel (emprestimo de 14 dias)
- Revista | edicao n. 12 | somente consulta local
- Tese | autor: Ana Souza; orientador: Prof. Carlos Lima | somente consulta local

=== 2. os operadores ===
itens antes do +=: 0
operator<< em um item: [Livro] Vidas Secas (1938) | autor: Graciliano Ramos | emprestado
itens depois do +=: 2

operator<< no acervo:
Acervo Reserva Tecnica (2 itens)
 - [Livro] Vidas Secas (1938) | autor: Graciliano Ramos | emprestado
 - [Livro] O Cortico (1890) | autor: Aluisio Azevedo | disponivel (emprestimo de 14 dias)

=== 3. os contadores ===
dentro do escopo: livros vivos=3 criados=6
depois do escopo: livros vivos=0 criados=6
vivos=0
```
