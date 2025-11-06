/*
 * Arquivo de teste para o Scanner C-.
 * Este arquivo contem palavras reservadas, identificadores, numeros,
 * operadores e comentarios para verificar todas as funcionalidades do scanner.
 */

// Declaracao de funcao
int fatorial(int n);

int main_num = 10;

void principal_funcao(void) 
{
    int i;
    int resultado_fat;
    
    // Teste de operadores compostos e logicos
    if (main_num > 0) 
    {
        i = main_num - 1; 
        
        while (i >= 1) 
        {
            if (i == 5) 
            {
                /* Comentario de bloco
                   com quebras de linha */
                resultado_fat = fatorial(i);
                main_num = resultado_fat; // Atribuicao
            } 
            else 
            {
                // Teste de operadores simples
                i = i - 1;
            }
        }
    } 
    else 
    {
        main_num = 1;
    }
    
    // Outros simbolos
    int vetor[5], a, b;
    a = 10;
    b = 20;
    
    if (a != b) {
        vetor[0] = 999;
    }
    
    return;
}

int fatorial(int n)
{
    if (n <= 1)
    {
        return 1;
    }
    return n * fatorial(n - 1);
}