#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Stage 1: Read
  FILE *in = fopen(argv[1], "rb");
  fseek(in, 0, SEEK_END);
  long file_size = ftell(in);
  rewind(in);

  unsigned char *original = malloc(file_size);
  fread(original, 1, file_size, in);
  fclose(in);

  // Stage 2: Compress
  unsigned long compressed_size = compressBound(file_size);
  unsigned char *compressed = malloc(compressed_size);

  compress(compressed, &compressed_size, original, file_size);

  // Stage 3: Write
  char out_name[256];
  snprintf(out_name, sizeof(out_name), "%s.zlib", argv[1]);
  FILE *out = fopen(out_name, "wb");
  fwrite(compressed, 1, compressed_size, out);
  fclose(out);

  printf("Original: %ld bytes\n", file_size);
  printf("Compressed: %lu bytes (%.1f%%)\n", compressed_size, 100.0 * compressed_size / file_size);

  // Stage 4: Verify
  FILE *check = fopen(out_name, "rb");
  unsigned char *compressed_back = malloc(compressed_size);
  fread(compressed_back, 1, compressed_size, check);
  fclose(check);

  unsigned char *decompressed = malloc(file_size);
  unsigned long decomp_size = file_size;

  uncompress(decompressed, &decomp_size, compressed_back, compressed_size);

  if (memcmp(original, decompressed, file_size) == 0) {
    printf("✓ Round-trip verified.\n");
  } else {
    printf("✗ Mismatch!\n");
  }

  free(original);
  free(compressed);
  free(compressed_back);
  free(decompressed);
  return 0;
}
