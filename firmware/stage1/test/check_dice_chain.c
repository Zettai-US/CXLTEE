#include "sb_spdm_cert_chain.h"
#include <stdio.h>
#include <stdlib.h>
static unsigned char *load(const char *path, size_t *n) {
  FILE *f = fopen(path, "rb");
  if (!f)
    exit(90);
  if (fseek(f, 0, SEEK_END))
    exit(91);
  long z = ftell(f);
  if (z <= 0)
    exit(92);
  rewind(f);
  unsigned char *p = malloc((size_t)z);
  if (!p)
    exit(93);
  if (fread(p, 1, (size_t)z, f) != (size_t)z)
    exit(94);
  fclose(f);
  *n = (size_t)z;
  return p;
}
int main(int argc, char **argv) {
  if (argc != 3)
    return 95;
  size_t rn, cn;
  unsigned char *root = load(argv[1], &rn), *chain = load(argv[2], &cn),
                key[97];
  int r = sb_spdm_cert_chain_verify_sdm(chain, cn, root, rn, 739930u, 0u, key);
  unsigned nonzero = 0;
  for (unsigned i = 0; i < sizeof key; i++)
    nonzero |= key[i];
  printf("%d %u\n", r, nonzero);
  free(root);
  free(chain);
  return 0;
}
