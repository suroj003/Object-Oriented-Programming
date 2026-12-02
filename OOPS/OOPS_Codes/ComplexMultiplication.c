#include<stdio.h>

struct Complex{
    double real;
    double img;
};

struct Complex Multiply(struct Complex A,struct Complex B){
    struct Complex Z;
    Z.real=(A.real*B.real)-(A.img*B.img);
    Z.img=(A.real*B.img)+(A.img*B.real);
    return Z;
}

int main(){
    struct Complex A,B;
    printf("Enter real and imaginary part of first complex number : ");
    scanf("%lf %lf",&A.real,&A.img);
    printf("Enter real and imaginary part of second complex number : ");
    scanf("%lf %lf",&B.real,&B.img);
    struct Complex Z;
    Z=Multiply(A,B);
    printf("Result : %.2lf + %.2lfi\n",Z.real,Z.img);
    return 0;
}