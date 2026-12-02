#include<stdio.h>

struct Complex{
    double real;
    double img;
};

struct Complex Add(struct Complex A,struct Complex B){
    struct Complex Z;
    Z.real=(A.real+B.real);
    Z.img=(A.img+B.img);
    return Z;
}

int main(){
    struct Complex A,B;
    printf("Enter real and imaginary part of first complex number : ");
    scanf("%lf %lf",&A.real,&A.img);
    printf("Enter real and imaginary part of second complex number : ");
    scanf("%lf %lf",&B.real,&B.img);
    struct Complex Z;
    Z=Add(A,B);
    printf("Result : %.2lf + %.2lfi\n",Z.real,Z.img);
    return 0;
}