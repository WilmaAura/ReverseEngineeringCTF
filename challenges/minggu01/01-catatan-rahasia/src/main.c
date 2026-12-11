#include <stdio.h>
#include <string.h>

static const char expected_note[] = "CTF{<conceptual_placeholder>}";

static int verify_note(const char *input) {
    return strcmp(input, expected_note) == 0;
}

int main(void) {
    char buf[128];

    printf("=== Catatan Rahasia ===\n");
    printf("Masukkan catatan: ");
    if (!fgets(buf, sizeof(buf), stdin)) {
        return 1;
    }

    buf[strcspn(buf, "\r\n")] = '\0';

    if (verify_note(buf)) {
        printf("Akses diterima.\n");
        return 0;
    }

    printf("Catatan tidak cocok.\n");
    return 1;
}
