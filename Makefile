all:
	gcc -Wall -o huffman main.c huffman.c

clean:
	rm -f huffman huffman.exe