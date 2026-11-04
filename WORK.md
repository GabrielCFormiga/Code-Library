# Auditoria de padrão do Code-Library

Leitura de todos os 44 `.cpp`, do `GetLatex` e do `Header.tex`. Cada snippet foi compilado com o cabeçalho do `Extra/Template.cpp` na frente (`g++ -std=c++17 -Wall -Wextra`).

## O padrão que os arquivos mais recentes seguem

Inferido de SegTree, SegTree Lazy, BIT, Sparse Table, Coordinate Compression e do commit `633cc0e remove includes`:

1. A linha 1 é `// Nome`, que vira o título no PDF. A linha 2 é `//`. O `GetLatex` descarta as duas primeiras linhas.
2. Não tem `#include`, `using namespace` nem `#define`, porque tudo isso vem do Template.
3. É um snippet reutilizável (struct ou função), sem `main()` lendo input.
4. Usa `ll`, `INF` e `LINF` do template, sem redefinir.
5. Indenta com 4 espaços.
6. Compila junto com o template.

## 1. Não compila (o mais grave)

| Arquivo | Problema |
|---|---|
| `Math/GCD and LCM.cpp:8` | Erro de digitação: `cd(b, a % b)` em vez de `gcd(...)` |
| `Graph Theory/Kruskal.cpp:16` | `vector<Edge> *edges` é usado com `.begin()`, e falta `return msp` |
| `Miscellaneous/Coordinate Compression.cpp:30` | Duas `struct CoordinateCompression` com o mesmo nome |
| `Miscellaneous/Perfect Square.cpp:58` | Duas `isPerfectSquare(long double)` com a mesma assinatura |
| `Data Structures/Indexed Set.cpp:12-19` | A declaração de `tree` era documentação, mas está como código e conflita com a pb_ds |
| `Graph Theory/Floyd Warshall.cpp:13-15` | Redefine `LINF`, e `long long dist[n][n]` usa um `n` que não é constante |
| `Graph Theory/Dijkstra.cpp:7` | Redefine `INF` |
| `Miscellaneous/Distances.cpp` / `Data Structures/Subarrays.cpp` | 5 e 2 `main()` no mesmo arquivo |
| `Data Structures/Prefix 2D.cpp` | É pseudocódigo (`prefix`, `i`, `j` e `valor` não foram declarados) |
| `Graph Theory/Cycle Detection.cpp` | `vis`, `g`, `ans` e `n` não foram declarados |

## 2. `#include` ou macros próprias (contra a regra do "remove includes")

- Têm `#include <bits/stdc++.h>` e `using namespace std`: Edit Distance, LCS, LIS, Subset Sum, 8 Queens, Gamblers Ruin, Perfect Square, Rectangle Intersection e String Permutation.
- `Miscellaneous/8 Queens Puzzle.cpp:4-6` redefine `_`, `endl` e `pb`.
- `#define INF` redundante em `Graph Theory/BFS.cpp:9`, `Graph Theory/Bellman Ford.cpp:10` e `Dynamic Programming/LIS.cpp:9` (o LIS nem usa).
- O `Data Structures/Indexed Set.cpp:5` é exceção válida, porque o template não inclui a pb_ds.

## 3. `main()` no lugar de uma função ou struct reutilizável

Difference Array, Prefix 2D, Subarrays, Edit Distance, LCS, LIS, Subset Sum, Knapsack, Cycle Detection, BigInt, ModInv, Distances, 8 Queens e String Permutation.

## 4. Cabeçalho quebrado

- `Math/Wheel Factorization.cpp:2`: a linha 2 tem conteúdo ("almost x4 faster..."), e o GetLatex descarta essa linha. Confirmado no `PDF/Library.tex:1237` que ela sumiu do PDF. O link na linha 3 também aponta para a página de status do SPOJ, não para o problema.
- 8 Queens, Gamblers Ruin, Perfect Square e Rectangle Intersection têm a linha 2 em branco em vez de `//`.

## 5. Títulos em português no PDF (o README está em inglês)

O commit `a0e3355` só renomeou os arquivos. O conteúdo continua em português, então o sumário do PDF não bate com o README:

- Mochila, Quantidade de Ciclos, Algoritmo de Euclides, Crivo de Erastotenes (com erro: seria Eratóstenes), Euclides Extendido, Exponenciacao Rapida, Inversa Modular, Método de Horner, Distancias, Intersecao de Retangulos, Invertendo Matrizes 90º, Permutacoes de String, Problema das 8 Damas, Quadrado Perfeito, Ruina do Jogador.
- Também há títulos em inglês que diferem do README: "Difference Arrays", "Prefix 2d", "Big int", "Edit Distance DP", "Bipartite Graph Check".
- Os comentários no corpo misturam os dois idiomas, inclusive no SegTree Lazy recente. Não está claro se o comentário em português é intencional.

## 6. Formatação

- Indentação com tab em `BIT.cpp`, `Knapsack.cpp` e `Difference Array.cpp`.
- Tab e espaço misturados em `BIT with Range Update and Point Query.cpp:15-18`, `Rectangle Intersection.cpp:16-17` e `Difference Array.cpp:8`.
- Nomes em camelCase (`bellmanFord`, `isBipartite`, `floydWarshal`, que ainda tem erro de digitação, e `getMin`), enquanto o código novo usa snake_case.
- `long long` em vez de `ll` em ModInv, Floyd, Distances e Perfect Square.
- Cerca de 20 arquivos não terminam com newline, e vários têm espaço sobrando no fim das linhas.

## 7. Bugs de lógica encontrados na leitura

- **`Graph Theory/Dijkstra.cpp:8` e `:26`:** o comentário diz `{to, weight}`, mas o código desestrutura `[W, v]`, ou seja, `{weight, to}`. O `BFS.cpp` usa `{to, weight}`, então os dois não batem.
- **`Graph Theory/Bellman Ford.cpp:16-18`:** `edges(E)` e `dist(V, INF)` são globais criados quando `V = E = 0`, então os vetores ficam vazios e o acesso sai dos limites. Além disso, `findNegativeCycle` retorna `{-1}`, mas o comentário diz que retorna um vetor vazio.
- **`Math/ModInv.cpp:34`:** `int invArray[1000000007]` na stack dá segfault. O `binpow` da linha 21 não aplica o módulo.
- **Nomes que não batem com o algoritmo:** `Knapsack.cpp` é força bruta por bitmask em 2^n, não DP. `BFS.cpp` é uma BFS 0-1.
- **Variáveis sem uso:** `rm` em `Minimum Queue.cpp:21` e `count` em `Phi Function.cpp:8`.

## Arquivos que já seguem o padrão

BIT, BIT Range Update (tirando a indentação), DSU, Kadane, Minimum Queue, SegTree, SegTree Lazy, Sparse Table, Bipartite Check, Sieve, Wheel (tirando o cabeçalho), Horner, Phi, Binary Exponentiation, Rotate Matrix e Manacher.
