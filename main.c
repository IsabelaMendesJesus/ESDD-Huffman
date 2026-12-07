#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "huffman.h"

static void remover_espacos_finais(char *texto){
    size_t tamanho = strlen(texto);

    while (tamanho > 0 && isspace((unsigned char)texto[tamanho - 1]))
        texto[--tamanho] = '\0';
}

static void separar(char *linha, char **comando, char **argumento){
    char *fim;
    *comando = linha + strspn(linha, " \t");
    fim = *comando + strcspn(*comando, " \t\r\n");
    if (*fim != '\0')
        *fim++ = '\0';
    *argumento = fim + strspn(fim, " \t");
    remover_espacos_finais(*argumento);
}

static void adicionar(t_huffman *huffman, const char *argumento){
    char simbolo;
    int frequencia;
    if (sscanf(argumento, "%c %d", &simbolo, &frequencia) != 2|| !huffman_adicionar(huffman, (unsigned char)simbolo, frequencia))
        printf("entrada invalida\n");
}

static void calcular(t_huffman *huffman){
    if (!huffman_calcular(huffman))
        printf("sem caractere informado\n");
}

static void imprimir(const t_huffman *huffman){
    if (!huffman_esta_calculado(huffman))
        printf("exec calc antes\n");
    else
        huffman_imprimir(huffman);
}

static void imprimir_codificacao(const t_huffman *huffman, const char *texto, const char *bits){
    double total_bits = (double)strlen(bits);
    double total_caracteres = (double)strlen(texto);
    double taxa_8_bits = 100.0 * total_bits / (8 * total_caracteres);
    double taxa_minima = 100.0 * total_bits / (huffman_bits_minimos(huffman) * total_caracteres);

    printf("%s %.2f%% %.2f%%\n", bits, taxa_8_bits, taxa_minima);
}

static void codificar(const t_huffman *huffman, const char *texto){
    char *bits;
    if (!huffman_esta_calculado(huffman)) {
        printf("execute calc antes\n");
        return;
    }
    bits = (texto[0] != '\0') ? huffman_codificar(huffman, texto) : NULL;
    if (bits == NULL) {
        printf("texto invalido\n");
        return;
    }
    imprimir_codificacao(huffman, texto, bits);
    free(bits);
}

static void decodificar(const t_huffman *huffman, const char *bits){
    char *texto;

    if (!huffman_esta_calculado(huffman)) {
        printf("execute calc antes\n");
        return;
    }
    texto = huffman_decodificar(huffman, bits);
    if (texto == NULL) {
        printf("bits invalidos\n");
        return;
    }
    printf("%s\n", texto);
    free(texto);
}

static int executar(t_huffman *huffman, const char *comando, const char *argumento){
    if(strcmp(comando, "exit") == 0)
        return 0;
    if(strcmp(comando, "add") == 0)
        adicionar(huffman, argumento);
    else if(strcmp(comando, "calc") == 0)
        calcular(huffman);
    else if(strcmp(comando, "print") == 0)
        imprimir(huffman);
    else if(strcmp(comando, "cod") == 0)
        codificar(huffman, argumento);
    else if(strcmp(comando, "dec") == 0)
        decodificar(huffman, argumento);
    else if(strcmp(comando, "clear") == 0)
        huffman_limpar(huffman);
    else if(comando[0] != '\0')
        printf("comando invalido\n");
    return 1;
}

int main(){
    t_huffman *huffman = huffman_criar();
    char linha[65536]; // tamanho do buffer
    char *comando, *argumento;
    printf("->");
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        separar(linha, &comando, &argumento);
        if (!executar(huffman, comando, argumento))
            break;
        printf("->");
        fflush(stdout);
    }
    huffman_destruir(huffman);
    return 0;
}