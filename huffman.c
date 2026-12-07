#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

#define TOTAL_SIMBOLOS 256

typedef struct t_no t_no;

struct t_no {
    int frequencia;
    unsigned char simbolo;
    unsigned char menor_simbolo; 
    t_no *esquerda;
    t_no *direita;
};

struct t_huffman {
    int frequencias[TOTAL_SIMBOLOS];
    char codigos[TOTAL_SIMBOLOS][TOTAL_SIMBOLOS];
    t_no *raiz;
    int calculado;
};


static t_no *criar_no(int frequencia, unsigned char simbolo){
    t_no *no = malloc(sizeof(t_no));
    no->frequencia= frequencia;
    no->simbolo= simbolo;
    no->menor_simbolo= simbolo;
    no->esquerda= NULL;
    no->direita= NULL;
    return no;
}

static int e_folha(const t_no *no){
    return no->esquerda== NULL && no->direita == NULL;
}

static void destruir_arvore(t_no *no){
    if (no == NULL)
        return;
    destruir_arvore(no->esquerda);
    destruir_arvore(no->direita);
    free(no);
}

static int menor_que(const t_no *a, const t_no *b){
    if (a->frequencia != b->frequencia)
        return a->frequencia< b->frequencia;
    return a->menor_simbolo < b->menor_simbolo;
}

static t_no *unir_nos(t_no *esquerda, t_no *direita){
    t_no *pai = criar_no(esquerda->frequencia, esquerda->menor_simbolo);
    pai->esquerda =esquerda;
    pai->direita = direita;
    if (direita != NULL) {
        pai->frequencia += direita->frequencia;
        if (direita->menor_simbolo < pai->menor_simbolo)
            pai->menor_simbolo = direita->menor_simbolo;
    }
    return pai;
}

static int criar_folhas(const int *frequencias, t_no **nos){
    int quantidade= 0;
    for (int simbolo = 0; simbolo < TOTAL_SIMBOLOS; simbolo++) {
        if (frequencias[simbolo] > 0)
            nos[quantidade++] = criar_no(frequencias[simbolo], (unsigned char)simbolo);
    }
    return quantidade;
}

static t_no *remover_menor_no(t_no **nos, int *quantidade){
    int indice_menor =0;
    t_no *menor;
    for (int i = 1; i < *quantidade; i++) {
        if (menor_que(nos[i], nos[indice_menor]))
            indice_menor = i;
    }
    menor = nos[indice_menor];
    nos[indice_menor]= nos[--(*quantidade)];
    return menor;
}

static t_no *construir_arvore(const int *frequencias){
    t_no *nos[TOTAL_SIMBOLOS];
    int quantidade = criar_folhas(frequencias, nos);
    if (quantidade == 0)
        return NULL;
    if (quantidade == 1)
        return unir_nos(nos[0], NULL);

    while (quantidade > 1) {
        t_no *esquerda= remover_menor_no(nos, &quantidade);
        t_no *direita = remover_menor_no(nos, &quantidade);
        nos[quantidade++] = unir_nos(esquerda, direita);
    }
    return nos[0];
}

static void gerar_codigos(const t_no *no, char *prefixo, int profundidade, char codigos[][TOTAL_SIMBOLOS]){
    if (e_folha(no)) {
        prefixo[profundidade] = '\0';
        strcpy(codigos[no->simbolo], prefixo);
        return;
    }
    if (no->esquerda != NULL) {
        prefixo[profundidade] = '0';
        gerar_codigos(no->esquerda, prefixo, profundidade + 1, codigos);
    }
    if (no->direita != NULL) {
        prefixo[profundidade] = '1';
        gerar_codigos(no->direita, prefixo, profundidade + 1, codigos);
    }
}

t_huffman *huffman_criar(void){
    return calloc(1, sizeof(t_huffman));
}

static void invalidar_calculo(t_huffman *huffman){
    destruir_arvore(huffman->raiz);
    huffman->raiz= NULL;
    huffman->calculado = 0;
}

void huffman_destruir(t_huffman *huffman){
    if (huffman == NULL)
        return;
    invalidar_calculo(huffman);
    free(huffman);
}

void huffman_limpar(t_huffman *huffman){
    invalidar_calculo(huffman);
    memset(huffman->frequencias, 0, sizeof(huffman->frequencias));
    memset(huffman->codigos, 0, sizeof(huffman->codigos));
}

int huffman_adicionar(t_huffman *huffman, unsigned char simbolo, int frequencia){
    if (frequencia <= 0)
        return 0;
    huffman->frequencias[simbolo] = frequencia;
    invalidar_calculo(huffman); 
    return 1;
}

int huffman_calcular(t_huffman *huffman){
    char prefixo[TOTAL_SIMBOLOS];
    invalidar_calculo(huffman);
    memset(huffman->codigos, 0, sizeof(huffman->codigos));
    huffman->raiz = construir_arvore(huffman->frequencias);
    if (huffman->raiz == NULL)
        return 0;

    gerar_codigos(huffman->raiz, prefixo, 0, huffman->codigos);
    huffman->calculado = 1;
    return 1;
}

int huffman_esta_calculado(const t_huffman *huffman){
    return huffman->calculado;
}

void huffman_imprimir(const t_huffman *huffman){
    for (int simbolo = 0; simbolo < TOTAL_SIMBOLOS; simbolo++) {
        if (huffman->frequencias[simbolo] > 0)
            printf("%c com frequencia %d codificado como %s\n", simbolo,
                   huffman->frequencias[simbolo], huffman->codigos[simbolo]);
    }
}

int huffman_bits_minimos(const t_huffman *huffman){
    int total_simbolos = 0;
    int bits = 1;

    for (int simbolo = 0; simbolo < TOTAL_SIMBOLOS; simbolo++) {
        if (huffman->frequencias[simbolo] > 0)
            total_simbolos++;
    }
    while ((1 << bits) < total_simbolos)
        bits++;
    return bits;
}

static long tamanho_codificado(const t_huffman *huffman, const char *texto){
    long total = 0;
    for (; *texto != '\0'; texto++) {
        const char *codigo = huffman->codigos[(unsigned char)*texto];
        if (codigo[0] == '\0')
            return -1;
        total += (long)strlen(codigo);
    }
    return total;
}

char *huffman_codificar(const t_huffman *huffman, const char *texto){
    long total = huffman->calculado ? tamanho_codificado(huffman, texto) : -1;
    char *saida, *posicao;

    if (total < 0)
        return NULL;
    saida = malloc(total + 1);
    posicao = saida;
    for (; *texto != '\0'; texto++) {
        const char *codigo = huffman->codigos[(unsigned char)*texto];
        size_t tamanho = strlen(codigo);
        memcpy(posicao, codigo, tamanho);
        posicao += tamanho;
    }
    *posicao = '\0';
    return saida;
}

static const t_no *descer(const t_no *no, char bit){
    if (bit == '0')
        return no->esquerda;
    if (bit == '1')
        return no->direita;
    return NULL;
}

char *huffman_decodificar(const t_huffman *huffman, const char *bits){
    char *saida;
    int tamanho = 0;
    const t_no *no = huffman->raiz;

    if (!huffman->calculado)
        return NULL;
    saida = malloc(strlen(bits) + 1);
    for (; *bits != '\0'; bits++) {
        no = descer(no, *bits);
        if (no == NULL) {
            free(saida);
            return NULL;
        }
        if (e_folha(no)) {
            saida[tamanho++] = (char)no->simbolo;
            no = huffman->raiz;
        }
    }
    if (no != huffman->raiz) {
        free(saida);
        return NULL;
    }
    saida[tamanho] = '\0';
    return saida;
}