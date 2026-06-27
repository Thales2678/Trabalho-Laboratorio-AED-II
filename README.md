 # Sistema de Consulta Eficiente com Tabela Hash e Filtro de Bloom

## Descrição

Este repositóro foi desenvolvido como Trabalho Final da disciplina de "Laboratório de Algoritmos e Estruturas de Dados II".

O sistema implementa duas estruturas de dados desenvolvidas em linguagem C:

* Tabela Hash
* Filtro de Bloom

O objetivo é armazenar e consultar usuários de forma eficiente, comparando o desempenho da busca utilizando apenas a Tabela Hash e utilizando o Filtro de Bloom como estrutura auxiliar.

---

## Estrutura do Projeto

```
Projeto/
│
├── data/
│   ├── teste1000.txt
│   ├── teste10000.txt
│   ├── teste100000.txt   
│   ├── usuarios1000.txt
│   ├── usuarios10000.txt
│   └── usuarios100000.txt
│
├── gerador/
│   └── geradorUsuarios.c
│
├── src/
│   ├── main.c
│   ├── hash.c
│   ├── hash.h
│   ├── bloom.c
│   └── bloom.h
│
├── testes/
│   ├── testeBloom.c
│   └── testeHash.c
│
└── README.md
```

---


## Compilação

Compilar o programa com menu de inserção e consultas de usuários:

```bash
 gcc -o projeto src/main.c src/hash.c src/bloom.c 
```

Compilar os programa de teste:

* Teste de tamanho da Tabela Hash:

```bash
gcc -o teste testes/testeHash.c src/hash.c
```

* Teste do Filtro de Bloom:

```bash
gcc -o teste testes/testeBloom.c src/hash.c src/bloom.c
```

---

## Execução

Para executar o programa de Menu utilize estes argumentos na linha de comando:

```bash
./projeto <usuarios.txt> <tamanho_hash> <numero_hashes_bloom> <tamanho_bloom_bits>
```

Exemplo:

```bash
./projeto usuarios1000.txt 1333 7 9600
```

Onde:
* usuarios1000.txt → nome do aquivo com a lista de usuários
* 1333 → tamanho da Tabela Hash
*  7 → quantidade de funções hash do Bloom
* 9600 → tamanho do vetor de bits do Bloom

##

Para executar o Teste da Hash utilize estes argumentos na linha de comando:

```bash
./teste <teste.txt> <usuarios.txt> <tamanho_hash> 
```

Exemplo:

```bash
./teste teste1000.txt usuarios1000.txt 1333
```

Onde:
* teste1000.txt → nome do aquivo teste com todos os 1000 usuários + 500 que não existem
* usuarios1000.txt → nome do aquivo com a lista de usuários
* 1333 → tamanho da Tabela Hash

 
 ##

Para executar o Programa TesteBloom utilize estes argumentos na linha de comando:

```bash
./teste <teste.txt> <usuarios.txt> <tamanho_hash> <numero_hashes_bloom> <tamanho_bloom_bits>
```

Exemplo:

```bash
./teste teste1000.txt usuarios1000.txt 1333 7 9600
```

Onde:
* teste1000.txt → nome do aquivo teste com todos os 1000 usuários + 500 que não existem
* usuarios1000.txt → nome do aquivo com a lista de usuários
* 1333 → tamanho da Tabela Hash
*  7 → quantidade de funções hash do Bloom
* 9600 → tamanho do vetor de bits do Bloom


---

## Formato dos Arquivos de Entrada


O projeto utiliza arquivos contendo:

* 1000 usuários
* 10000 usuários
* 100000 usuários

Os nomes seguem o padrão:

```
XXXXXXXXNNN
```

onde:

* X = letra
* N = número

Exemplo:

```
abqmbrmg640
xetyvslh471
```

---

## Funcionalidades

### O programa de Menu oferece:

1. Carregamento de usuários a partir de arquivo.
2. Inserção de usuários.
3. Consulta utilizando Filtro de Bloom.
4. Busca na Tabela Hash. 
5. Estatísticas de execução.

---

### Fluxo da Consulta

1. O usuário é pesquisado no Filtro de Bloom.
2. Se o filtro indicar que o elemento não existe, a busca termina.
3. Caso o filtro indique que o elemento pode existir, a pesquisa continua na Tabela Hash.
4. O resultado é apresentado ao usuário.

---

### Exemplo de Execução

```
===========MENU============

1 - Inserir usuário
2 - Consultar usuário
3 - Mostrar Estatísticas
4 - Sair

Opção: 2

CONSULTAR: jutgaloe921

Bloom:
Possivelmente existe

Hash:
Usuário encontrado
```

Exemplo para um usuário inexistente:

```
CONSULTAR: zxqerthg999

Bloom:
Usuário inexistente
```

Existe a chance também de ocorrer um falso positivo 

```
CONSULTAR: algunome123

Bloom:
Possivelmente existe

Hash:
Falso Positivo detectado
```
---

### Métricas Coletadas

O programa apresentá na opção Mostrar Estatísticas:

* Quantidade de usuários armazenados;
* Quantidade de consultas;
* Consultas evitadas pelo Bloom;
* Número de falsos positivos;
* Taxa de falsos positivos;
* Tempo médio das consultas.

---
---
## Teste da Hash 

O Programa de Teste da Hash realiza:

1. Carregamento de usuários a partir de 2 arquivos distintos.
2. Busca na Tabela Hash.
3. Exibição de estatísticas de execução.

---

### Fluxo do Programa

1. Um identificador de usuário é buscado no arquivo de teste;
2. Ele é pesquisado na Tabela Hash.
3. O resultado da busca e armazenado na Metrica.
4. Esse fluxo se repete até terminar de ler todo arquivo de teste.
5. Ao final, o resultado das métricas é apresentado.


### Métricas Coletadas

O programa apresentá:

   * Tamanho da Hash;
   * Quantidade de elementos armazenados;
   * Quantidade de consultas realizadas;
   * Quantidades de consultas sem resultados a Hash;    
   * Tempo Medio de consulta;
   * Tempo Medio de consulta sem resultados;
   * Tempo Medio de consulta Uteis;
   
---
---

## Teste do Bloom 

O Programa de Teste do Bloom realiza:

1. Carregamento de usuários a partir de 2 arquivos distintos.
2. Consulta utilizando Filtro de Bloom.
3. Busca na Tabela Hash.
4. Exibição de estatísticas de execução.

---

### Fluxo do Programa

1. Um identificador de usuário é buscado no arquivo de teste;
2. Ele é pesquisado no Filtro de Bloom, podendo indicar que o elemento existe ou não.
3. Caso o filtro indique que o elemento pode existir, a pesquisa continua na Tabela Hash.
4. Se ele não for encontrado o resultado é armazenado na Metrica como um falso positivo.
5. Esse fluxo se repete até terminar de ler todo arquivo de teste.
6. Ao final, o resultado das métricas é apresentado.

### Métricas Coletadas

O programa apresenta:

   * Tamanho da Hash;
   * Tamanho Bloom;
   * Número de funções;
   * Quantidade de elementos armazenados na Hash;
   * Quantidade de consultas realizadas;
   * Quantidade de consultas na Hash;
   * Consultas evitadas pela Bloom;
   * Número de falsos positivos;  
   * Taxa percentual de falsos positivos;
   * Tempo médio das consulta;

## Autores

* Thales Diógenes dos Santos
* Tasso Diógenes dos Santos

