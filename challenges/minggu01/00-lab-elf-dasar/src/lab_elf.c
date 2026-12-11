#include <stdio.h>
#include <stdint.h>

const char ro_banner[] = "LAB_RODATA_ELF_INSPECTION";
const uint32_t endian_marker = 0x11223344U;
int rw_counter = 0x2026;

void show_summary(void) {
    printf("Banner  : %s\n", ro_banner);
    printf("Marker  : 0x%08x\n", endian_marker);
    printf("Counter : 0x%x\n", rw_counter);
}

int main(void) {
    show_summary();
    return 0;
}
