#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_TOKEN_LEN 100

// Lista de palavras reservadas
const char *reservedWords[] = {
    "if", "else", "while", "return", "int", "void", NULL
};

// Tipos de token
typedef enum {
    TOKEN_IF, TOKEN_ELSE, TOKEN_WHILE, TOKEN_RETURN, TOKEN_INT, TOKEN_VOID,
    TOKEN_ID, TOKEN_NUM,
    TOKEN_PLUS, TOKEN_MINUS, TOKEN_MUL, TOKEN_DIV,
    TOKEN_LT, TOKEN_LE, TOKEN_GT, TOKEN_GE, TOKEN_EQ, TOKEN_NE,
    TOKEN_ASSIGN, TOKEN_SEMI, TOKEN_COMMA,
    TOKEN_LPAREN, TOKEN_RPAREN, TOKEN_LBRACK, TOKEN_RBRACK, TOKEN_LBRACE, TOKEN_RBRACE,
    TOKEN_EOF, TOKEN_ERROR
} TokenType;

// Estrutura para representar um token
typedef struct {
    TokenType type;
    char lexeme[MAX_TOKEN_LEN];
} Token;

// Prototipacao
Token getNextToken(FILE *source);
int isReservedWord(const char *str);
void printToken(Token token);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uso: %s <arquivo-fonte.c->\n", argv[0]);
        return 1;
    }

    FILE *source = fopen(argv[1], "r");
    if (!source) {
        perror("Erro ao abrir o arquivo");
        return 1;
    }

    printf("--- Varredura Lexica: Iniciada ---\n");
    Token token;
    do {
        token = getNextToken(source);
        printToken(token);
    } while (token.type != TOKEN_EOF);
    printf("--- Varredura Lexica: Concluida ---\n");


    fclose(source);
    return 0;
}

// Funcao principal de varredura
Token getNextToken(FILE *source) {
    Token token;
    int c;
    int i = 0;

    // Ignorar espacos e quebras de linha
    while ((c = fgetc(source)) != EOF && isspace(c));

    if (c == EOF) {
        token.type = TOKEN_EOF;
        strcpy(token.lexeme, "EOF");
        return token;
    }

    // Identificadores ou palavras reservadas
    if (isalpha(c)) {
        token.lexeme[i++] = c;
        // Permite letras, numeros e '_' em identificadores
        while ((c = fgetc(source)) != EOF && (isalnum(c) || c == '_'))
            token.lexeme[i++] = c;
        ungetc(c, source);
        token.lexeme[i] = '\0';

        // Verifica se e uma palavra reservada
        int reserved = isReservedWord(token.lexeme);
        if (reserved >= 0)
            token.type = (TokenType)reserved; // O enum coincide com o indice
        else
            token.type = TOKEN_ID;
        return token;
    }

    // Numeros (apenas inteiros, conforme o escopo C-)
    if (isdigit(c)) {
        token.lexeme[i++] = c;
        while ((c = fgetc(source)) != EOF && isdigit(c))
            token.lexeme[i++] = c;
        ungetc(c, source);
        token.lexeme[i] = '\0';
        token.type = TOKEN_NUM;
        return token;
    }

    // Operadores e simbolos especiais
    switch (c) {
        case '+': token.type = TOKEN_PLUS; strcpy(token.lexeme, "+"); break;
        case '-': token.type = TOKEN_MINUS; strcpy(token.lexeme, "-"); break;
        case '*': token.type = TOKEN_MUL; strcpy(token.lexeme, "*"); break;
        case '/':
            c = fgetc(source);
            if (c == '*') { // Comentario de bloco /* ... */
                int prev = 0;
                while ((c = fgetc(source)) != EOF) {
                    if (prev == '*' && c == '/')
                        break;
                    prev = c;
                }
                if (c == EOF) { // Comentario nao fechado
                    token.type = TOKEN_ERROR;
                    strcpy(token.lexeme, "Comentario nao fechado");
                    return token;
                }
                return getNextToken(source); // Continua a varredura (ignora comentario)
            } else {
                ungetc(c, source);
                token.type = TOKEN_DIV;
                strcpy(token.lexeme, "/");
            }
            break;
        case '<':
            c = fgetc(source);
            if (c == '=') { token.type = TOKEN_LE; strcpy(token.lexeme, "<="); }
            else { ungetc(c, source); token.type = TOKEN_LT; strcpy(token.lexeme, "<"); }
            break;
        case '>':
            c = fgetc(source);
            if (c == '=') { token.type = TOKEN_GE; strcpy(token.lexeme, ">="); }
            else { ungetc(c, source); token.type = TOKEN_GT; strcpy(token.lexeme, ">"); }
            break;
        case '=':
            c = fgetc(source);
            if (c == '=') { token.type = TOKEN_EQ; strcpy(token.lexeme, "=="); }
            else { ungetc(c, source); token.type = TOKEN_ASSIGN; strcpy(token.lexeme, "="); }
            break;
        case '!':
            c = fgetc(source);
            if (c == '=') { token.type = TOKEN_NE; strcpy(token.lexeme, "!="); }
            else { token.type = TOKEN_ERROR; strcpy(token.lexeme, "!"); } // Erro: '!' sozinho nao e um token valido
            break;
        case ';': token.type = TOKEN_SEMI; strcpy(token.lexeme, ";"); break;
        case ',': token.type = TOKEN_COMMA; strcpy(token.lexeme, ","); break;
        case '(': token.type = TOKEN_LPAREN; strcpy(token.lexeme, "("); break;
        case ')': token.type = TOKEN_RPAREN; strcpy(token.lexeme, ")"); break;
        case '[': token.type = TOKEN_LBRACK; strcpy(token.lexeme, "["); break;
        case ']': token.type = TOKEN_RBRACK; strcpy(token.lexeme, "]"); break;
        case '{': token.type = TOKEN_LBRACE; strcpy(token.lexeme, "{"); break;
        case '}': token.type = TOKEN_RBRACE; strcpy(token.lexeme, "}"); break;
        default:
            token.type = TOKEN_ERROR;
            // Captura o caractere desconhecido no lexema
            sprintf(token.lexeme, "%c", c);
    }

    return token;
}

// Verifica se uma string e palavra reservada
int isReservedWord(const char *str) {
    for (int i = 0; reservedWords[i] != NULL; i++) {
        if (strcmp(str, reservedWords[i]) == 0)
            return i; // Retorna o indice correspondente ao enum (coincidencia intencional)
    }
    return -1;
}

// Exibe o token encontrado
void printToken(Token token) {
    const char *tokenNames[] = {
        "IF", "ELSE", "WHILE", "RETURN", "INT", "VOID",
        "IDENTIFICADOR", "NUMERO",
        "PLUS(+)", "MINUS(-)", "MUL(*)", "DIV(/)",
        "LT(<)", "LE(<=)", "GT(>)", "GE(>=)", "EQ(==)", "NE(!=)",
        "ASSIGN(=)", "SEMI(;)", "COMMA(,)",
        "LPAREN(()", "RPAREN())", "LBRACK([)", "RBRACK(])", "LBRACE({)", "RBRACE(})",
        "EOF", "ERRO"
    };

    printf("Token: %-15s | Lexema: '%s'\n", tokenNames[token.type], token.lexeme);
}