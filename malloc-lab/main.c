#include <stdio.h>
#include "mm.h"
#include "memlib.h"

int main() {
    mem_init();
    mm_init();
    printf("--- Coalesce Test Start ---\n");

    // 1. 4개의 블록을 연속으로 할당
    void *p1 = mm_malloc(16);
    void *p2 = mm_malloc(16);
    void *p3 = mm_malloc(16);
    void *p4 = mm_malloc(16);
    printf("Allocated p1, p2, p3, p4\n");

    // 2. 중간의 p2와 p3을 해제
    mm_free(p2);
    printf("Freed p2. Should be one free block.\n");
    mm_free(p3);
    printf("Freed p3. Coalesce should merge p2 and p3.\n");

    // 3. 다시 할당해서 병합이 잘 되었는지 확인
    void *p5 = mm_malloc(32); // p2와 p3이 합쳐진 공간(16+16=32)에 할당되어야 함
    printf("Malloc(32) returned: %p\n", p5);

    if (p5 == p2) {
        printf("SUCCESS: Coalesce seems to be working!\n");
    } else {
        printf("ERROR: Malloc did not return the expected address. Coalesce might be broken.\n");
    }

    return 0;
}