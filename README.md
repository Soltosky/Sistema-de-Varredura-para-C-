
## 📝 Arquivo: `README.md` 

````markdown
# Sistema de Varredura para Linguagem C-

## 🧠 Descricao

Este programa implementa um **Analisador Lexico (Scanner)** para a linguagem **C-**. O analisador tem a funcao de ler um arquivo contendo codigo-fonte em C-, identificar e extrair os tokens (marcas) validos e ignorar elementos como espacos em branco e comentarios.

### Tokens Reconhecidos

* **Palavras Reservadas:** `if`, `else`, `while`, `return`, `int`, `void`
* **Identificadores:** (Variaveis, funcoes, etc., que comecam com letra e podem conter letras, numeros e `_`)
* **Numeros:** Inteiros
* **Simbolos Especiais e Operadores:** `+`, `-`, `*`, `/`, `<`, `<=`, `>`, `>=`, `==`, `!=`, `=`, `;`, `,`, `(`, `)`, `[`, `]`, `{`, `}`
* **Ignorados:** Espacos em branco, quebras de linha e comentarios de bloco (`/* ... */`).

## 👥 Integrantes

* Mateus Soltosky Dallamico

## 🚀 Como Compilar e Executar

O sistema de varredura utiliza o arquivo `scanner.c`.

### 1. Compilacao

Para compilar o codigo utilizando o compilador GCC (GNU Compiler Collection), execute o seguinte comando no terminal:

```bash
gcc scanner.c -o scanner
````

Isso ira gerar um arquivo executavel chamado `scanner`.

### 2\. Execucao

O programa espera que o **caminho para o arquivo-fonte em C-** seja passado como um **argumento de linha de comando**.

```bash
./scanner <arquivo-fonte.c->
```

**Exemplo:**

Assumindo que voce tem um arquivo chamado `exemplo.c-`:

```bash
./scanner exemplo.c-
```

### 3\. Saida

O programa exibira no console uma lista de todos os tokens encontrados, formatados em duas colunas:

1.  **Tipo do Token** (Ex: `IDENTIFICADOR`, `IF`, `SEMI(;)`)
2.  **Lexema** (A cadeia de caracteres exata que representa o token)

**Formato da Saida:**

```
--- Varredura Lexica: Iniciada ---
Token: IDENTIFICADOR   | Lexema: 'x'
Token: ASSIGN(=)       | Lexema: '='
Token: NUMERO          | Lexema: '10'
Token: SEMI(;)         | Lexema: ';'
...
Token: EOF             | Lexema: 'EOF'
--- Varredura Lexica: Concluida ---
```
