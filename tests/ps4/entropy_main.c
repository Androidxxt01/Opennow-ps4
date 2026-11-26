#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/random.h>
#include <unistd.h>

/*
 * Assinaturas NÃO VERIFICADAS: o header OpenOrbis declara
 * `void sceRandomGetRandomNumber();` (orbis/Random.h:12), mas samples/docs
 * não foram encontrados no SDK local. Testamos dois protótipos plausíveis
 * como tentativas diagnósticas separadas, sem assumir que funcionam.
 */
typedef int (*sce_random_buf_fn)(void *buf, size_t len);
typedef int (*sce_random_u32_fn)(uint32_t *out);
extern int sceRandomGetRandomNumber(void *, size_t); /* NÃO VERIFICADO */
extern int sceRandomGetRandomNumberU32(uint32_t *);   /* NÃO VERIFICADO - pode nem existir */

static void hex(char *dst, size_t dstsz, const unsigned char *buf, size_t len) {
    size_t j = 0;
    for (size_t i = 0; i < len && j + 2 < dstsz; i++, j += 2) {
        snprintf(dst + j, dstsz - j, "%02x", buf[i]);
    }
    if (j < dstsz) dst[j] = '\0';
}

static void log_both(FILE *out, const char *line) {
    printf("%s\n", line);
    if (out) fprintf(out, "%s\n", line);
}

static void try_getrandom(FILE *out) {
    unsigned char a[32], b[32];
    char ha[80], hb[80], line[256];
    ssize_t r1, r2;
    int e1, e2;
    memset(a, 0, sizeof(a)); memset(b, 0, sizeof(b));
    errno = 0; r1 = getrandom(a, sizeof(a), 0); e1 = errno;
    errno = 0; r2 = getrandom(b, sizeof(b), 0); e2 = errno;
    hex(ha, sizeof(ha), a, sizeof(a)); hex(hb, sizeof(hb), b, sizeof(b));
    snprintf(line, sizeof(line), "getrandom r1=%zd errno1=%d a=%s r2=%zd errno2=%d b=%s same=%s",
             r1, e1, ha, r2, e2, hb, (memcmp(a,b,32)==0) ? "IGUAIS" : "DIFERENTES");
    log_both(out, line);
}

static void try_sce_buf(FILE *out) {
    unsigned char a[32], b[32];
    char ha[80], hb[80], line[320];
    int r1 = -999, r2 = -999, e1 = 0, e2 = 0;
    memset(a, 0, sizeof(a)); memset(b, 0, sizeof(b));
    errno = 0;
    /* Assinatura NÃO VERIFICADA: int sceRandomGetRandomNumber(void*, size_t) */
    r1 = sceRandomGetRandomNumber(a, sizeof(a));
    e1 = errno;
    errno = 0;
    r2 = sceRandomGetRandomNumber(b, sizeof(b));
    e2 = errno;
    hex(ha, sizeof(ha), a, sizeof(a)); hex(hb, sizeof(hb), b, sizeof(b));
    snprintf(line, sizeof(line), "sceRandomGetRandomNumber(buf,32)[ASSINATURA_NAO_VERIFICADA] r1=%d errno1=%d a=%s r2=%d errno2=%d b=%s same=%s",
             r1, e1, ha, r2, e2, hb, (memcmp(a,b,32)==0) ? "IGUAIS" : "DIFERENTES");
    log_both(out, line);
}

static void try_dev_urandom(FILE *out) {
    unsigned char a[32], b[32];
    char ha[80], hb[80], line[256];
    int fd, e1 = 0, e2 = 0;
    ssize_t r1 = -1, r2 = -1;
    memset(a, 0, sizeof(a)); memset(b, 0, sizeof(b));
    errno = 0;
    fd = open("/dev/urandom", O_RDONLY);
    if (fd >= 0) { r1 = read(fd, a, sizeof(a)); e1 = errno; close(fd); }
    else { e1 = errno; }
    errno = 0;
    fd = open("/dev/urandom", O_RDONLY);
    if (fd >= 0) { r2 = read(fd, b, sizeof(b)); e2 = errno; close(fd); }
    else { e2 = errno; }
    hex(ha, sizeof(ha), a, sizeof(a)); hex(hb, sizeof(hb), b, sizeof(b));
    snprintf(line, sizeof(line), "dev_urandom r1=%zd errno1=%d a=%s r2=%zd errno2=%d b=%s same=%s",
             r1, e1, ha, r2, e2, hb, (memcmp(a,b,32)==0) ? "IGUAIS" : "DIFERENTES");
    log_both(out, line);
}

int main(void) {
    FILE *out = fopen("/data/opennow-entropy.txt", "wb");
    log_both(out, "opennow entropy diag (NÃO VERIFICADO em hardware neste ambiente)");
    try_getrandom(out);
    try_sce_buf(out);
    try_dev_urandom(out);
    if (out) fclose(out);
    return 0;
}
