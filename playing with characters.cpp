#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main() {
    char ch;
    char str[100];
    char sentence[100];

    // Read character
    scanf("%c", &ch);

    // Read string
    scanf("%s", str);

    // Clear newline and read sentence
    scanf("\n");
    scanf("%[^\n]%*c", sentence);

    // Print outputs
    printf("%c\n", ch);
    printf("%s\n", str);
    printf("%s\n", sentence);

    return 0;
}


