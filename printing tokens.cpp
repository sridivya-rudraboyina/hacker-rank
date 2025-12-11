#include <stdio.h>

int main() {
    char sentence[1000];   // buffer to hold the input sentence

    // Read the entire line (including spaces)
    fgets(sentence, sizeof(sentence), stdin);

    // Print each word on a new line
    for (int i = 0; sentence[i] != '\0'; i++) {
        if (sentence[i] == ' ') {
            printf("\n");   // break line when space is found
        } else {
            printf("%c", sentence[i]);
        }
    }

    return 0;
}

