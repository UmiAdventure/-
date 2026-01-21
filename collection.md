## 1
![[Pasted image 20250304145011.png]]
```c
#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}
int parseNumber(const char* str) {
    if (strncmp(str, "0b", 2) == 0) {
        return (int)strtol(str + 2, NULL, 2);
    }
    else if (strncmp(str, "0x", 2) == 0) {
        return (int)strtol(str + 2, NULL, 16);
    }
    else if (str[0] == '0') {
        return (int)strtol(str+1, NULL, 8);
    }
    else {
        return (int)strtol(str, NULL, 10);
    }
}

int main() {
    char input[10000];
    fgets(input, sizeof(input), stdin);
    //input[strcspn(input, "\n")] = 0; 
    int numbers[100];
    int count = 0;

    char* token = strtok(input, ",");
    while (token != NULL) {
        numbers[count++] = parseNumber(token);
        token = strtok(NULL, ",");
    }
    qsort(numbers, count, sizeof(int), compare);
    for (int i = 0; i < count; i++) {
        if (i > 0) {
            printf(",");
        }
        printf("%d", numbers[i]);
    }
    printf("\n");
    return 0;
}
```