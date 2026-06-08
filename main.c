#include "polynomial.h"
#include <stdio.h>
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    
    printf(" Демонстрация работы библиотеки многочленов \n\n");
    
    //cоздаём многочлен P(x) = 1 + 2x + 3x^2
    polynomial_t p;
    polynomial_create(2, &p);
    polynomial_set_coeff(&p, 0, 1.0);
    polynomial_set_coeff(&p, 1, 2.0);
    polynomial_set_coeff(&p, 2, 3.0);
    
    printf("Многочлен P(x): ");
    polynomial_print(&p);
    
    // вычисляем значение в точке x=2 
    double value;
    polynomial_eval(&p, 2.0, &value);
    printf("P(2) = %.2f\n\n", value);
    
    // умножение на скаляр 
    polynomial_t scaled;
    polynomial_mul_scalar(&p, 2.0, &scaled);
    printf("2 * P(x): ");
    polynomial_print(&scaled);
    
    // производная 
    polynomial_t deriv;
    polynomial_derivative(&p, &deriv);
    printf("P'(x): ");
    polynomial_print(&deriv);
    
    // сложение двух многочленов
    polynomial_t q;
    polynomial_create(1, &q);
    polynomial_set_coeff(&q, 0, 5.0);
    polynomial_set_coeff(&q, 1, 1.0);
    printf("Q(x): ");
    polynomial_print(&q);
    
    polynomial_t sum;
    polynomial_add(&p, &q, &sum);
    printf("P(x) + Q(x): ");
    polynomial_print(&sum);
    
    // освобождаем память
    polynomial_destroy(&p);
    polynomial_destroy(&scaled);
    polynomial_destroy(&deriv);
    polynomial_destroy(&q);
    polynomial_destroy(&sum);
    
    return 0;
}