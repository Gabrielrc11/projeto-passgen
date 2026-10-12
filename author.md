# Informações sobre o desenvolvimento do projeto

## Identificação Pessoal

- Nome: Gabriel Henrique Rocha de Carvalho / 
- Email: gabrielhenriquerc11@gmail.com / 
- Nome: Jônatas Silva Soares
- Email: jonatassoaresti@gmail.com
- Turma: T01

## Introdução

O projeto consiste em um gerador de senha CLI, onde a partir dos argumentos passados gera uma senha personalizada e diz o quão forte a senha é, e sua entropia.

## Dificuldades encontradas

- Gabriel: Apesar das partes que eu implementei estarem funcionais, não consegui simplificar.
- Jônatas: Dificuldade em trabalhar com classes no pass generator

## Pontuação do projeto

_Preencha os itens que você implementou, indicando qual a nota esperada para cada item._

| Item                                             | Valor máximo | Valor esperado |
| ------------------------------------------------ | :----------: | :------------: |
| Interface de acordo com o especificado           |      20      |       20       |
| Seleciona caracteres dos grupos adequadamente    |      15      |       15       |
| Apresenta a tela de ajuda quando solicitado      |      5       |       5        |
| Trata os erros de entrada corretamente           |      12      |       12       |
| Avalia a qualidade da senha com 5 categorias     |      10      |       10       |
| Implementa os 9 grupos de caracteres solicitados |      18      |       18       |
| Utiliza corretamente a aleatoriedade             |      10      |       10       |

## Divisão de responsabilidades

- Gabriel: Fiquei responsável por implementar a lógica de validação dos argumentos e força da senha.
- Jônatas: Fiquei responsável por implementar o pass generator.

## Compiling and Runnig

Na raiz do projeto:

```bash
cmake -S . -B build
```

Compile o executável `passgen`:

```bash
cmake --build build
```

Execute o programa a partir da raiz do projeto:

```bash
./build/passgen
```

## Utilização de Inteligência Artificial

- Gabriel: Utilizei para tutoria e explicação de conceitos.
- Jônatas: Utilizei para me explicar o funcionamento conceitual de classes. Ajuda com o Doxygen

&copy; DIMAp/UFRN 2026.
