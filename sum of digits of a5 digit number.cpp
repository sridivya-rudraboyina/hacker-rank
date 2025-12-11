#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);  // Input: five-digit number
    
    int sum = 0;
    
    // Loop to extract digits
    while (n > 0) {
        sum += n % 10;  // Add last digit
        n /= 10;        // Remove last digit
    }
    
    printf("%d\n", sum);  // Output: sum of digits
    return 0;
}

