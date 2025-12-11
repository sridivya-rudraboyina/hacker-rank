#include <stdio.h>
#include <stdlib.h>

void update(int *a, int *b) {
    int sum = *a + *b;          // calculate sum
    int diff = *a - *b;         // calculate difference
    if (diff < 0) diff = -diff; // absolute value
    
    *a = sum;                   // update *a
    *b = diff;                  // update *b
}

int main() {
    int a, b;
    scanf("%d %d", &a, &b);     // read two integers
    
    update(&a, &b);             // call update with pointers
    
    printf("%d\n%d", a, b);     // print updated values
    return 0;
}

