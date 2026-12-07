huffman: main.c huffman.c
	gcc -Wall -o huffman main.c huffman.c

clean:
	rm -f huffman