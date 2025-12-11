#include<stdio.h>
#include<stdlib.h>
int main(){
    int n,i;
    int *arr;
    scanf("%d",&n);
    
    //Allocate memory for 'n' integer
    arr =(int*)malloc(n * sizeof(int));
    
    for(i =0;i < n; i++){
        scanf("%d", arr + i);
    }
    int temp;
    int start = 0;
    int end = n - 1;
    
    while (start < end) {
        temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;
        start++;
        end--;
    }
    for(i = 0; i < n; i++){
        printf("%d ", *(arr + i));
    }
    free(arr);
    return 0;
}

