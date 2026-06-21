#include <stdio.h>
#include <string.h>
#include <zlib.h>

int main() {
	// Original data
	char original[] = "Hello, Linux! This is zlib compression.";
	unsigned long src_len = strlen(original) + 1;

	// Allocate destination buffer
	unsigned long dest_len = compressBound(src_len);
	unsigned char compressed[dest_len];

	// Compress
	compress(compressed, &dest_len, (unsigned char *)original, src_len);

	printf("Original: %lu bytes\n", src_len);
	printf("Compressed: %lu bytes\n", dest_len);

	// Now decompress back
	unsigned char decompressed[src_len];
	unsigned long decomp_len = src_len;
	uncompress(decompressed, &decomp_len, compressed, dest_len);

	printf("Decompressed: %s\n", decompressed);
	return 0;
}
