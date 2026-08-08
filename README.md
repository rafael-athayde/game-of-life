# game-of-life

Implementação do Jogo da Vida do Conway em C++, rodando no terminal.

Fiz esse projeto pra treinar C++ (matrizes, ponteiros, structs, essas coisas) e
porque sempre achei o conceito curioso: é só um monte de célula que nasce, sobrevive
ou morre baseado em quantos vizinhos vivos ela tem, e mesmo assim dá pra gerar
padrão bem complexo disso.

## as regras

- célula viva com menos de 2 vizinhos vivos morre (fica sozinha demais)
- célula viva com 2 ou 3 vizinhos sobrevive
- célula viva com mais de 3 vizinhos morre (lotado demais)
- célula morta com exatamente 3 vizinhos nasce

Isso roda pra grade inteira ao mesmo tempo, gera a próxima "geração", e repete.

## rodando

Precisa de g++ com C++17.

```bash
g++ -std=c++17 -O2 -Iinclude src/main.cpp src/Grid.cpp -o gameoflife
./gameoflife
```

ou com o make:

```bash
make
./gameoflife
```

No Windows dá pra compilar igual pelo PowerShell (só troca o nome do executável
pra `.exe`).

## opções

```
-w <n>        largura do grid (default 35)
-h <n>        altura do grid (default 18)
-d <ms>       delay entre gerações em ms (default 150)
-g <n>        para depois de N gerações (default: roda pra sempre)
-p <arquivo>  carrega um padrão de arquivo em vez de aleatório
-r <0-1>      densidade de célula viva no modo aleatório (default 0.3)
```

exemplos:

```bash
./gameoflife -w 60 -h 30 -d 80
./gameoflife -p patterns/glider.txt -w 20 -h 15
```

`Ctrl+C` pra parar a qualquer momento.

## padrões prontos

Coloquei dois em `patterns/`:

- `glider.txt` — uma "nave" que anda na diagonal pra sempre, nunca morre
- `pulsar.txt` — um oscilador que fica piscando em ciclo

Pra fazer o seu próprio: arquivo de texto, `#` é célula viva, qualquer outro
caractere é célula morta.

## estrutura

```
include/Grid.h    -> interface da classe
src/Grid.cpp      -> a lógica do jogo em si
src/main.cpp      -> lê os argumentos e roda o loop
patterns/         -> padrões iniciais
```

## coisa que dava pra melhorar

- multithread pra grid grande
- borda que fecha em loop (toroidal)
- salvar as gerações como imagem e montar um gif
