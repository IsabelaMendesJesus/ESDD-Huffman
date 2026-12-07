#ifndef HUFFMAN_H
#define HUFFMAN_H

typedef struct t_huffman t_huffman;

t_huffman *huffman_criar(void);
void huffman_destruir(t_huffman *huffman);
void huffman_limpar(t_huffman *huffman);
int huffman_adicionar(t_huffman *huffman, unsigned char simbolo, int frequencia);
int huffman_calcular(t_huffman *huffman);
int huffman_esta_calculado(const t_huffman *huffman);
void huffman_imprimir(const t_huffman *huffman);
int huffman_bits_minimos(const t_huffman *huffman);
char *huffman_codificar(const t_huffman *huffman, const char *texto);
char *huffman_decodificar(const t_huffman *huffman, const char *bits);

#endif