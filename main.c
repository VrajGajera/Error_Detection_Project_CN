/*
 * Error Detection: VRC, LRC, CRC, Checksum
 * Pure binary input/output, plain terminal
 *
 * gcc error_detection.c -o error_detection
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 256
#define MAX_ROWS 20
#define MAX_COLS 32

void flush() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int valid(const char *s) {
    int i;
    for (i = 0; s[i]; i++)
        if (s[i] != '0' && s[i] != '1') return 0;
    return (i > 0);
}

int ones(const char *s, int len) {
    int c = 0, i;
    for (i = 0; i < len; i++)
        if (s[i] == '1') c++;
    return c;
}

/* ======================== VRC ======================== */
void vrc() {
    char data[MAX_ROWS][MAX_COLS + 1];
    int n, len, i, j, o, p, ptype;

    printf("\n--- VRC ---\n");
    printf("Number of binary words: ");
    scanf("%d", &n);
    flush();

    for (i = 0; i < n; i++) {
        printf("Word %d: ", i + 1);
        scanf("%s", data[i]);
        flush();
        if (!valid(data[i])) { printf("Invalid\n"); return; }
    }

    len = strlen(data[0]);
    for (i = 1; i < n; i++)
        if ((int)strlen(data[i]) != len) { printf("Lengths must match\n"); return; }

    printf("Parity (0=Even 1=Odd): ");
    scanf("%d", &ptype);
    flush();

    printf("\n  Data");
    for (j = 0; j < len - 4; j++) printf(" ");
    printf(" | P\n  ");
    for (j = 0; j < len; j++) printf("-");
    printf("-+--\n");

    for (i = 0; i < n; i++) {
        o = ones(data[i], len);
        if (ptype == 0)
            p = (o % 2 == 0) ? 0 : 1;
        else
            p = (o % 2 == 1) ? 0 : 1;

        printf("  %s | %d   ones=%d\n", data[i], p, o);
    }

    printf("\nTransmitted:\n  ");
    for (i = 0; i < n; i++) {
        o = ones(data[i], len);
        p = (ptype == 0) ? (o % 2 != 0) : (o % 2 == 0);
        printf("%s%d", data[i], p);
        if (i < n - 1) printf(" ");
    }
    printf("\n");
}

/* ======================== LRC ======================== */
void lrc() {
    char data[MAX_ROWS][MAX_COLS + 1];
    int n, len, i, j, o, ptype;
    int vrcb[MAX_ROWS], lrcb[MAX_COLS + 1];

    printf("\n--- LRC (2D Parity) ---\n");
    printf("Number of binary words: ");
    scanf("%d", &n);
    flush();

    for (i = 0; i < n; i++) {
        printf("Word %d: ", i + 1);
        scanf("%s", data[i]);
        flush();
        if (!valid(data[i])) { printf("Invalid\n"); return; }
    }

    len = strlen(data[0]);
    for (i = 1; i < n; i++)
        if ((int)strlen(data[i]) != len) { printf("Lengths must match\n"); return; }

    printf("Parity (0=Even 1=Odd): ");
    scanf("%d", &ptype);
    flush();

    /* VRC per row */
    for (i = 0; i < n; i++) {
        o = ones(data[i], len);
        vrcb[i] = (ptype == 0) ? (o % 2 != 0) : (o % 2 == 0);
    }

    /* LRC per column */
    for (j = 0; j < len; j++) {
        o = 0;
        for (i = 0; i < n; i++)
            if (data[i][j] == '1') o++;
        lrcb[j] = (ptype == 0) ? (o % 2 != 0) : (o % 2 == 0);
    }

    /* corner bit */
    o = 0;
    for (i = 0; i < n; i++)
        if (vrcb[i]) o++;
    lrcb[len] = (ptype == 0) ? (o % 2 != 0) : (o % 2 == 0);

    /* matrix */
    printf("\n     ");
    for (j = 0; j < len; j++) printf(" ");
    printf("  VRC\n");

    for (i = 0; i < n; i++) {
        printf("  ");
        for (j = 0; j < len; j++) printf("%c", data[i][j]);
        printf(" | %d\n", vrcb[i]);
    }

    printf("  ");
    for (j = 0; j < len; j++) printf("-");
    printf("-+--\n");

    printf("  ");
    for (j = 0; j < len; j++) printf("%d", lrcb[j]);
    printf(" | %d  <- LRC\n", lrcb[len]);

    /* column steps */
    printf("\nColumn XOR:\n");
    for (j = 0; j < len; j++) {
        printf("  Col %d: ", j + 1);
        for (i = 0; i < n; i++) {
            if (i > 0) printf(" XOR ");
            printf("%c", data[i][j]);
        }
        printf(" = %d\n", lrcb[j]);
    }
    printf("  VRC col: ");
    for (i = 0; i < n; i++) {
        if (i > 0) printf(" XOR ");
        printf("%d", vrcb[i]);
    }
    printf(" = %d\n", lrcb[len]);

    printf("\nLRC block: ");
    for (j = 0; j <= len; j++) printf("%d", lrcb[j]);
    printf("\n");
}

/* ======================== CRC ======================== */
void crc() {
    char data[MAX + 1], gen[MAX + 1];
    char codeword[MAX * 2 + 1];
    char remainder[MAX + 1];
    int dlen, glen, degree, plen;
    int *div;
    int i, j, step;

    printf("\n--- CRC ---\n");
    printf("Data: ");
    scanf("%s", data);
    flush();
    if (!valid(data)) { printf("Invalid\n"); return; }

    printf("Generator: ");
    scanf("%s", gen);
    flush();
    if (!valid(gen)) { printf("Invalid\n"); return; }

    dlen = strlen(data);
    glen = strlen(gen);
    degree = glen - 1;

    if (glen > dlen) { printf("Generator too long\n"); return; }

    plen = dlen + degree;
    div = (int *)calloc(plen, sizeof(int));
    for (i = 0; i < dlen; i++)
        div[i] = data[i] - '0';

    printf("\nData      : %s\n", data);
    printf("Generator : %s (degree %d)\n", gen, degree);
    printf("Padded    : %s", data);
    for (i = 0; i < degree; i++) printf("0");
    printf("\n\nDivision:\n");

    step = 1;
    for (i = 0; i <= plen - glen; i++) {
        if (div[i] == 1) {
            printf("  %d) ", step);
            for (j = 0; j < glen; j++) printf("%d", div[i + j]);
            printf(" XOR %s = ", gen);

            for (j = 0; j < glen; j++)
                div[i + j] ^= (gen[j] - '0');

            for (j = 0; j < glen; j++) printf("%d", div[i + j]);
            printf("\n");
            step++;
        }
    }

    for (i = 0; i < degree; i++)
        remainder[i] = div[plen - degree + i] + '0';
    remainder[degree] = '\0';

    strcpy(codeword, data);
    strcat(codeword, remainder);

    printf("\nRemainder : %s\n", remainder);
    printf("Codeword  : %s\n", codeword);

    /* verify */
    int cwlen = strlen(codeword);
    int *ver = (int *)calloc(cwlen, sizeof(int));
    for (i = 0; i < cwlen; i++)
        ver[i] = codeword[i] - '0';

    for (i = 0; i <= cwlen - glen; i++)
        if (ver[i] == 1)
            for (j = 0; j < glen; j++)
                ver[i + j] ^= (gen[j] - '0');

    printf("Verify    : ");
    int ok = 1;
    for (i = cwlen - degree; i < cwlen; i++) {
        printf("%d", ver[i]);
        if (ver[i]) ok = 0;
    }
    printf(ok ? " (no error)\n" : " (error)\n");

    free(div);
    free(ver);
}

/* ======================== CHECKSUM ======================== */
void checksum() {
    char seg[MAX_ROWS][MAX_COLS + 1];
    int n, size, i, j;
    char sum[MAX_COLS + 1], tmp[MAX_COLS + 1], chk[MAX_COLS + 1];

    printf("\n--- CHECKSUM ---\n");
    printf("Segment size (bits): ");
    scanf("%d", &size);
    flush();

    printf("Number of segments: ");
    scanf("%d", &n);
    flush();

    for (i = 0; i < n; i++) {
        printf("Segment %d: ", i + 1);
        scanf("%s", seg[i]);
        flush();
        if (!valid(seg[i]) || (int)strlen(seg[i]) != size) {
            printf("Must be %d binary digits\n", size);
            return;
        }
    }

    /* ones complement addition */
    strcpy(sum, seg[0]);
    printf("\n  %s\n", sum);

    for (i = 1; i < n; i++) {
        unsigned long a = 0, b = 0, s;
        for (j = 0; j < size; j++) {
            a = (a << 1) | (sum[j] - '0');
            b = (b << 1) | (seg[i][j] - '0');
        }
        s = a + b;
        int carry = (s >= (1UL << size));

        while (s >= (1UL << size)) {
            unsigned long c = s >> size;
            s = (s & ((1UL << size) - 1)) + c;
        }

        for (j = size - 1; j >= 0; j--) {
            tmp[j] = (s % 2) + '0';
            s /= 2;
        }
        tmp[size] = '\0';

        printf("+ %s = %s", seg[i], tmp);
        if (carry) printf(" (carry wrapped)");
        printf("\n");

        strcpy(sum, tmp);
    }

    /* complement */
    for (i = 0; i < size; i++)
        chk[i] = (sum[i] == '0') ? '1' : '0';
    chk[size] = '\0';

    printf("\nSum       : %s\n", sum);
    printf("Checksum  : %s\n", chk);

    printf("\nTransmitted: ");
    for (i = 0; i < n; i++) printf("%s ", seg[i]);
    printf("%s\n", chk);

    /* verify */
    strcpy(sum, seg[0]);
    for (i = 1; i < n; i++) {
        unsigned long a = 0, b = 0, s;
        for (j = 0; j < size; j++) {
            a = (a << 1) | (sum[j] - '0');
            b = (b << 1) | (seg[i][j] - '0');
        }
        s = a + b;
        while (s >= (1UL << size)) {
            unsigned long c = s >> size;
            s = (s & ((1UL << size) - 1)) + c;
        }
        for (j = size - 1; j >= 0; j--) { sum[j] = (s % 2) + '0'; s /= 2; }
        sum[size] = '\0';
    }
    /* add checksum */
    {
        unsigned long a = 0, b = 0, s;
        for (j = 0; j < size; j++) {
            a = (a << 1) | (sum[j] - '0');
            b = (b << 1) | (chk[j] - '0');
        }
        s = a + b;
        while (s >= (1UL << size)) {
            unsigned long c = s >> size;
            s = (s & ((1UL << size) - 1)) + c;
        }
        for (j = size - 1; j >= 0; j--) { sum[j] = (s % 2) + '0'; s /= 2; }
        sum[size] = '\0';
    }

    /* complement and check */
    for (i = 0; i < size; i++)
        tmp[i] = (sum[i] == '0') ? '1' : '0';
    tmp[size] = '\0';

    int ok = 1;
    for (i = 0; i < size; i++)
        if (tmp[i] != '0') ok = 0;

    printf("Verify    : %s -> complement = %s %s\n",
           sum, tmp, ok ? "(no error)" : "(error)");
}

/* ======================== MAIN ======================== */
int main() {
    int ch;
    while (1) {
        printf("\n1.VRC  2.LRC  3.CRC  4.Checksum  5.Exit\nChoice: ");
        scanf("%d", &ch);
        flush();
        switch (ch) {
            case 1: vrc(); break;
            case 2: lrc(); break;
            case 3: crc(); break;
            case 4: checksum(); break;
            case 5: return 0;
            default: printf("Invalid\n");
        }
    }
}