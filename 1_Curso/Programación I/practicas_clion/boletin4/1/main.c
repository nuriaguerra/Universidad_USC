#include <stdio.h>
int gcd(int a, int b)
{
    int resto = 1,D=a,d=b;
    while (resto != 0) {
        resto = D % d;
        if (resto!=0) {
            printf("r: %d\n", resto);
            D = d;
            d = resto;
        }
    }
    return d;

}
int main(void) {

    int a,b;
    scanf("%d %d",&a,&b);
    printf("%d",gcd(a,b));
    return 0;
}
