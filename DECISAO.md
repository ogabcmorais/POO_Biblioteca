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

---

# Unidade III

## 5. Por que a sua classe virou um template?

Porque o acervo ia ser escrito duas vezes. A biblioteca tem o catalogo geral, que guarda
livros, revistas e teses, e passou a ter a estante de circulacao, que so guarda livros,
porque so o livro sai por emprestimo. Sem o template eu teria copiado o `Acervo` inteiro
para uma `Circulacao` trocando `ItemAcervo` por `Livro`: o `+=`, o `operator<<`, a busca
por titulo e o acesso por posicao, todos iguais, mudando so o tipo. E qualquer outra estante
especializada (so de teses, por exemplo) seria a terceira copia. Agora e um
`AcervoDe<T>` so, com `using Acervo = AcervoDe<ItemAcervo>` e
`using Circulacao = AcervoDe<Livro>`. O que muda de um para o outro (saber quantos
estao emprestados) ficou num `if constexpr`, e nao numa segunda classe. E na
circulacao o tipo garante que uma revista nao entra: `balcao += make_unique<Revista>(...)`
nao compila.

## 6. Qual a razao de dominio de cada restricao?

- **`std::has_virtual_destructor_v<T>`**: o acervo e dono dos itens e os destroi
  pelo tipo `T`, quando ele proprio morre. Se `T` nao tivesse destrutor virtual, descartar
  uma tese guardada como `T` destruiria so a parte `T`: o nome do autor e do orientador
  vazariam e o contador `Tese::vivos` nunca desceria, ou seja, a biblioteca "perderia"
  o item sem dar baixa. Hoje toda derivada de `ItemAcervo` ja satisfaz isso, mas a
  restricao e sobre a posse, e continua valendo se a base mudar.
- **`std::is_base_of_v<ItemAcervo, T>`**: so entra no acervo o que a biblioteca
  cataloga. A busca (`posicao_de`) compara o titulo, e o `operator<<` imprime a ficha;
  as duas vem de `ItemAcervo`. Um `AcervoDe<Emprestavel>` seria uma "estante" de coisas
  que podem ser emprestadas mas nao tem titulo nem ano, isto e, nao se pode procurar
  nem listar nada nela. E a quebra 1 abaixo: `Emprestavel` passa na primeira restricao
  (tem destrutor virtual) e e barrada pela segunda.

## 7. Por que cada operacao de erro tem a forma que tem?

- **`std::optional` em `posicao_de(titulo)`**: quem pergunta se um titulo esta no acervo
  pode seguir sem a resposta: se nao esta, o bibliotecario diz "nao temos" e pronto. A
  ausencia e uma resposta normal da busca, nao uma falha, e o motivo e um so (nao esta
  la). Quem chama so precisa testar se veio algo.
- **`std::variant<unique_ptr<ItemAcervo>, MotivoRecusa>` em `interpretar_registro`**:
  quem importa registros de catalogacao precisa do motivo para escolher o caminho: um
  `ano_no_futuro` ou um `titulo_vazio` volta para quem digitou corrigir; um
  `tipo_desconhecido` (um mapa, por exemplo) vai para outro setor, que nao e o acervo.
  O `enum class` faz o compilador cobrar quando um motivo novo aparece (quebra 3).
- **Excecao em `exigir_registro` e em `exigir(posicao)`**: estas funcoes prometem devolver
  um item. Se o registro nao serve, ou a posicao da estante nao existe, nao ha item nenhum
  para devolver e nao ha caminho a escolher no ponto da chamada: quem chamou contava com
  o item. Entao a pilha desenrola ate quem sabe tratar. As duas folhas separam o porque:
  `RegistroInvalido` e de conteudo (o registro existe e nao serve; guarda o `motivo()`),
  `ItemInacessivel` e de acesso (nao deu para chegar no item; guarda `posicao()` e
  `total()`). Nenhuma das duas tem `std::string` como membro: a mensagem vai para o
  `std::runtime_error`, e copiar a excecao nao lanca (isso esta no `contrato.hpp`).

A mesma entrada ruim, `"revista;Ciencia em Pauta;2025;0"`, da `edicao invalida` em
`interpretar_registro` e lanca `RegistroInvalido` em `exigir_registro`, e isso nao e
incoerencia: a primeira promete responder se o registro serve, e responde que nao; a
segunda promete devolver uma revista, e nao tem o que devolver. A forma do erro segue a
promessa da assinatura. `exigir_registro` nao valida de novo: chama
`interpretar_registro` e so converte a recusa em excecao.

## 8. Por que a base do CRTP nao e virtual, e por que o construtor e protegido?

`contador_de_instancias<T>` nao e um "tipo de item" da biblioteca: ninguem guarda um
`contador_de_instancias<Livro>*`, ninguem chama nada nele por ponteiro, e ninguem destroi
um livro atraves dele. Quem destroi o livro e o `unique_ptr<ItemAcervo>` do acervo, pelo
destrutor virtual de `ItemAcervo`. Como nao ha polimorfismo, um destrutor virtual so
acrescentaria um ponteiro de vtable a mais em cada item, sem servir para nada. O construtor
e o destrutor sao protegidos porque um contador sozinho nao faz sentido: so existe como
parte de um `Livro`, de uma `Revista` ou de uma `Tese`. Isso impede criar um contador
avulso (que contaria um objeto que nao e item) e impede destruir um item pelo ponteiro
do contador (que, sem destrutor virtual, seria destruicao parcial). O destrutor protegido
e o que torna seguro ele nao ser virtual. O argumento do template e o proprio tipo
(`contador_de_instancias<Livro>`, `<Revista>`, `<Tese>`), e o `contrato.hpp` afirma isso
para cada concreta: se alguem escrever `contador_de_instancias<ItemAcervo>`, o projeto
nao compila, em vez de os contadores passarem a mentir juntos.

## O que o compilador disse

As tres quebras foram feitas de proposito, compiladas com `make` (g++ 13.3, portao com
`-Werror`) e desfeitas. Nenhuma esta no codigo da v2.0.

### Quebra 1 - instanciar o template com um `T` proibido

Acrescentei em `secaoTemplates()`, no `main.cpp`:
`AcervoDe<Emprestavel> proibido("Fila de Devolucao");`

Disparou o **segundo** `static_assert` de `AcervoDe<T>` (`is_base_of_v<ItemAcervo, T>`).
O primeiro passou, porque `Emprestavel` tem destrutor virtual.

```
In file included from src/main.cpp:8:
include/biblioteca/acervo.hpp: In instantiation of 'class AcervoDe<Emprestavel>':
src/main.cpp:85:35:   required from here
include/biblioteca/acervo.hpp:33:24: error: static assertion failed: AcervoDe<T>: so se guarda no acervo o que a biblioteca cataloga; T precisa derivar de ItemAcervo (titulo, ano e ficha), pois e por eles que o acervo busca e imprime os itens
   33 |     static_assert(std::is_base_of_v<ItemAcervo, T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~
include/biblioteca/acervo.hpp:33:24: note: 'std::is_base_of_v<ItemAcervo, Emprestavel>' evaluates to false
gmake[2]: *** [CMakeFiles/biblioteca_demo.dir/build.make:76: CMakeFiles/biblioteca_demo.dir/src/main.cpp.o] Error 1
gmake[1]: *** [CMakeFiles/Makefile2:111: CMakeFiles/biblioteca_demo.dir/all] Error 2
gmake: *** [Makefile:91: all] Error 2
```

### Quebra 2 - trocar `if constexpr` por `if` em `AcervoDe<T>::situacao()`

Troquei `if constexpr (std::is_base_of_v<Emprestavel, T>)` por
`if (std::is_base_of_v<Emprestavel, T>)`.

O ramo do `Emprestavel` deixou de valer para `T = ItemAcervo` (o `Acervo` geral): com `if`
comum os dois ramos sao compilados para todo `T`, e `ItemAcervo` nao tem `estaEmprestado()`.
Para `T = Livro` (a `Circulacao`) os dois ramos continuam valendo, por isso o erro so
aparece na instanciacao com `ItemAcervo`.

```
In file included from src/main.cpp:8:
include/biblioteca/acervo.hpp: In instantiation of 'std::string AcervoDe<T>::situacao() const [with T = ItemAcervo; std::string = std::__cxx11::basic_string<char>]':
src/main.cpp:92:71:   required from here
include/biblioteca/acervo.hpp:88:27: error: 'class ItemAcervo' has no member named 'estaEmprestado'
   88 |                 if (item->estaEmprestado()) {
      |                     ~~~~~~^~~~~~~~~~~~~~
gmake[2]: *** [CMakeFiles/biblioteca_demo.dir/build.make:76: CMakeFiles/biblioteca_demo.dir/src/main.cpp.o] Error 1
gmake[1]: *** [CMakeFiles/Makefile2:111: CMakeFiles/biblioteca_demo.dir/all] Error 2
gmake: *** [Makefile:91: all] Error 2
```

### Quebra 3 - acrescentar um motivo ao `enum class MotivoRecusa` sem trata-lo

Acrescentei `autor_vazio` ao `MotivoRecusa` (em `catalogacao.hpp`) sem um `case` em
`descrever()`. O aviso e o `-Wswitch` (do `-Wall`), que o `-Werror` transforma em erro:

```
src/catalogacao.cpp: In function 'std::string_view descrever(MotivoRecusa)':
src/catalogacao.cpp:48:12: error: enumeration value 'autor_vazio' not handled in switch [-Werror=switch]
   48 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
gmake[2]: *** [CMakeFiles/biblioteca.dir/build.make:146: CMakeFiles/biblioteca.dir/src/catalogacao.cpp.o] Error 1
gmake[1]: *** [CMakeFiles/Makefile2:85: CMakeFiles/biblioteca.dir/all] Error 2
gmake: *** [Makefile:91: all] Error 2
```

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

- **Unidade III**: usei o Claude (Anthropic) para implementar o exercicio a partir do
  projeto da Unidade II: o template `AcervoDe<T>`, o contador CRTP, a hierarquia de
  excecoes, a catalogacao com `variant`, as secoes 4 e 5 do `main`, as afirmacoes novas do
  `contrato.hpp` e o rascunho das respostas 5 a 8. As tres quebras foram feitas e
  compiladas de verdade, e as mensagens acima sao a saida do terminal. Conferi os tres
  erros que o enunciado aponta: nao ha `concepts` (C++17 puro), o template nao tem `.cpp`,
  e nao ha `std::visit` (o `variant` e tratado com `std::get_if`, que cobre os dois casos).
- **O que errou ou ficou fraco na Unidade III**:
  - A primeira versao do `main` criava uma `Revista` e uma `Tese` cada, e os contadores
    das duas imprimiam os mesmos numeros (`vivos=1 criados=2`). Nao era o erro do
    `contador_de_instancias<base>` (os tipos eram distintos), mas na saida nao dava para
    distinguir. Acrescentei uma segunda tese para os numeros ficarem diferentes, e afirmacoes
    no `contrato.hpp` que provam que cada concreta usa o proprio tipo como argumento.
  - O template so e compilado onde e instanciado (no `main.cpp`), e o portao de avisos
    estava so na biblioteca. Sem estender o portao ao executavel, o `AcervoDe<T>` ficaria
    fora do `-Werror`. O `CMakeLists.txt` agora aplica o portao aos dois alvos.

- **O que nao foi feito**: os dois bonus (heranca virtual e `shared_ptr`/`weak_ptr`) ficaram
  de fora.
