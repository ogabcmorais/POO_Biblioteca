# DECISAO.md

## 1. Por que a base e abstrata?

`ItemAcervo` representa "o que a biblioteca cataloga", e não existe item genérico:
ninguém pega da estante "um item". Por isso `tipo()`, `detalhe()` e `condicao()` não
fazem sentido na base - o detalhe de um livro e o autor, o de uma revista e a edição, o
de uma tese e o orientador, e se pode levar para casa depende de qual deles é. Se a base
tivesse corpo padrão (por exemplo, "sem detalhes" e "disponivel"), uma classe nova que
esquecesse de sobrescrever passaria a imprimir fichas falsas sem nenhum aviso; sendo
pura, o compilador obriga cada derivada a responder. A ficha (`ficha()`) e a moldura
da base, e monta o texto chamando essas três puras.

## 2. Por que cada heranca e da forma que e?

- **Publica** (`Livro`, `Revista`, `Tese` -> `ItemAcervo`): cada um *e* um item do acervo
  e pode ser guardado e tratado como tal, sem que o acervo saiba qual é qual.
- **Multipla** (`Livro` -> `ItemAcervo` + `Emprestavel`): o livro é um item do acervo *e*
  cumpre o contrato de empréstimo. Só o livro cumpre: revista e tese são de consulta
  local, entao não herdam `Emprestavel`. Como a interface não tem dado nenhum, não há
  estado duplicado nem ambiguidade.
- **Privada** (`Acervo` -> `std::vector<std::unique_ptr<ItemAcervo>>`): o acervo é *feito*
  *com um vetor*, mas não é um vetor. Reexpus só `size`, `empty` e os iteradores de
  leitura (`cbegin`/`cend`, e `begin`/`end` const para o `for`). Ficou de fora
  `push_back`, `emplace_back`, `insert`, `erase`, `clear`, `at`, `[]` e os iteradores
  nao-const: ninguém de fora deve inserir no meio do acervo, tirar um item ou trocar o
  ponteiro de um livro (o que o destruiria) sem passar pelas regras do acervo. A única
  porta de entrada é o `+=`, que acrescenta no fim.

## 3. Quem e dono de que?

O `Acervo` e dono de todos os itens que guarda: ele contem `unique_ptr<ItemAcervo>`, e
quando o acervo é destruído, ele destrói cada item. Isso só é seguro porque a base tem
destrutor virtual - sem ele, o `unique_ptr<ItemAcervo>` destruiria só a parte da base.
O item entra no acervo por `operator+=(std::unique_ptr<ItemAcervo>)`, com `std::move`: o
tipo do parâmetro, por valor, diz que a posse está sendo transferida. Quem só percorre
o acervo recebe `const ItemAcervo*`, que apenas observa. O `Livro` e dono do nome do
autor (uma `std::string` por valor, dentro dele). Em relação a Unidade I: lá os
livros viviam fora da biblioteca e ela guardava ponteiros que não eram donos; agora o
acervo e o dono, porque o acervo físico pertence a biblioteca. Livros avulsos (como os
da secao 3 do `main`) existem só no escopo em que foram declarados e morrem com ele.
Não há `new` nem `delete` no código: tudo é criado com `std::make_unique` ou na pilha.

## 4. Por que cada operador e membro ou livre?

- **`operator<<` (livre)**: o lado esquerdo é o `std::ostream`, que não é uma classe
  minha; nao tenho como acrescentar um membro a ele. Por isso é função livre.
- **`operator+=` (membro de `Acervo`)**: o lado esquerdo é o próprio acervo, que é quem
  é alterado, e so um membro enxerga o vetor privado para fazer o `push_back`. Devolve
  `Acervo&`, como o `+=` embutido, então pode ser encadeado entre parênteses.

## Uso de assistente de IA

- **Qual**: Claude (Anthropic), em conversa de chat.

- **Para que**: Ajuda de como estruturar o repositório a partir do tema da Unidade I (
  `CMakeLists.txt`, `Makefile`, cabecalhos e implementacoes das classes, `main.cpp`,
  `contrato.hpp`), rascunho do `README.md` e organização do texto deste arquivo. Também pedi para ele compilar e rodar
  o projeto no ambiente dele (g++ 13, `make verifica` passando, mais ASan/UBSan).

- **O que errou ou ficou fraco**:
  - A primeira versao do contrato tinha a afirmacao `!is_copy_constructible_v<ItemAcervo>`
    sozinha. Ela é fraca: para uma classe abstrata ela é sempre verdadeira, mesmo sem
    `= delete`. Isto foi percebido ao testar o contrato de propósito quebrado (retirando
    os `= delete` da base: essa afirmação continuou passando). Foram acrescentadas
    `!is_copy_assignable_v<ItemAcervo>` e `!is_copy_constructible_v<Livro>`, que falham
    quando o `= delete` some.

- **O que nao foi feito**: os dois bonus (heranca virtual e `shared_ptr`/`weak_ptr`) ficaram
  de fora.
