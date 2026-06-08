#include "polynomial.h"
#include <stdio.h>
#include <locale.h>
#include <math.h>

static int passed = 0;
static int total = 0;

static void check(int cond, const char *msg) {
    total++;
    if (cond) {
        passed++;
        printf("[PASS] %s\n", msg);
    } else {
        printf("[FAIL] %s\n", msg);
    }
}

static void test_create_and_set(void) {
    printf("\n ТЕСТ 1: Создание и установка коэффициентов \n");
    polynomial_t p;
    poly_err_t err;
    
    err = polynomial_create(2, &p);
    check(err == POLY_OK, "Создание многочлена степени 2");
    
    err = polynomial_set_coeff(&p, 0, 3.0);
    err |= polynomial_set_coeff(&p, 1, 2.0);
    err |= polynomial_set_coeff(&p, 2, 1.0);
    check(err == POLY_OK, "Установка коэффициентов [3, 2, 1]");
    
    double val;
    polynomial_get_coeff(&p, 1, &val);
    check(fabs(val - 2.0) < 1e-9, "Коэффициент при x^1 = 2");
    
    printf("Многочлен: ");
    polynomial_print(&p);
    
    polynomial_destroy(&p);
}

static void test_eval(void) {
    printf("\n ТЕСТ 2: Вычисление значения в точке \n");
    polynomial_t p;
    polynomial_create(2, &p);
    polynomial_set_coeff(&p, 0, 1.0);
    polynomial_set_coeff(&p, 1, 2.0);
    polynomial_set_coeff(&p, 2, 3.0);
    
    double result;
    poly_err_t err = polynomial_eval(&p, 2.0, &result);
    check(err == POLY_OK && fabs(result - 17.0) < 1e-9, "P(2) = 1 + 4 + 12 = 17");
    
    polynomial_eval(&p, 0.0, &result);
    check(fabs(result - 1.0) < 1e-9, "P(0) = 1");
    
    polynomial_destroy(&p);
}

static void test_add(void) {
    printf("\n ТЕСТ 3: Сложение многочленов \n");
    polynomial_t a, b, sum;
    
    polynomial_create(2, &a);
    polynomial_set_coeff(&a, 0, 1.0);
    polynomial_set_coeff(&a, 1, 2.0);
    polynomial_set_coeff(&a, 2, 3.0);
    
    polynomial_create(1, &b);
    polynomial_set_coeff(&b, 0, 5.0);
    polynomial_set_coeff(&b, 1, 1.0);
    
    poly_err_t err = polynomial_add(&a, &b, &sum);
    check(err == POLY_OK, "Сложение выполнено");
    
    double coeff;
    polynomial_get_coeff(&sum, 0, &coeff);
    check(fabs(coeff - 6.0) < 1e-9, "Свободный член = 6");
    polynomial_get_coeff(&sum, 1, &coeff);
    check(fabs(coeff - 3.0) < 1e-9, "Коэфф при x = 3");
    polynomial_get_coeff(&sum, 2, &coeff);
    check(fabs(coeff - 3.0) < 1e-9, "Коэфф при x^2 = 3");
    
    printf("Результат сложения: ");
    polynomial_print(&sum);
    
    polynomial_destroy(&a);
    polynomial_destroy(&b);
    polynomial_destroy(&sum);
}

static void test_mul_scalar(void) {
    printf("\n ТЕСТ 4: Умножение на скаляр \n");
    polynomial_t p, result;
    
    polynomial_create(2, &p);
    polynomial_set_coeff(&p, 0, 1.0);
    polynomial_set_coeff(&p, 1, 2.0);
    polynomial_set_coeff(&p, 2, 3.0);
    
    polynomial_mul_scalar(&p, 2.0, &result);
    
    double coeff;
    polynomial_get_coeff(&result, 0, &coeff);
    check(fabs(coeff - 2.0) < 1e-9, "2 * 1 = 2");
    polynomial_get_coeff(&result, 2, &coeff);
    check(fabs(coeff - 6.0) < 1e-9, "2 * 3 = 6");
    
    printf("Результат умножения на 2: ");
    polynomial_print(&result);
    
    polynomial_destroy(&p);
    polynomial_destroy(&result);
}

static void test_derivative(void) {
    printf("\n ТЕСТ 5: Производная \n");
    polynomial_t p, deriv;
    
    polynomial_create(3, &p);
    polynomial_set_coeff(&p, 0, 5.0);
    polynomial_set_coeff(&p, 1, 4.0);
    polynomial_set_coeff(&p, 2, 3.0);
    polynomial_set_coeff(&p, 3, 2.0);
    
    polynomial_derivative(&p, &deriv);
    
    double coeff;
    polynomial_get_coeff(&deriv, 0, &coeff);
    check(fabs(coeff - 4.0) < 1e-9, "Производная: свободный член = 4");
    polynomial_get_coeff(&deriv, 1, &coeff);
    check(fabs(coeff - 6.0) < 1e-9, "Производная: коэфф при x = 6");
    polynomial_get_coeff(&deriv, 2, &coeff);
    check(fabs(coeff - 6.0) < 1e-9, "Производная: коэфф при x^2 = 6");
    
    printf("Производная: ");
    polynomial_print(&deriv);
    
    polynomial_destroy(&p);
    polynomial_destroy(&deriv);
}

static void test_error_handling(void) {
    printf("\n ТЕСТ 6: Обработка ошибок ===\n");
    polynomial_t p;
    double val;
    
    poly_err_t err = polynomial_create(-1, &p);
    check(err == POLY_ERR_INVALID_DEG, "Отрицательная степень → ошибка");
    
    err = polynomial_eval(NULL, 2.0, &val);
    check(err == POLY_ERR_NULL, "NULL-многочлен → ошибка");
}

int main(void) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    
    test_create_and_set();
    test_eval();
    test_add();
    test_mul_scalar();
    test_derivative();
    test_error_handling();
    
    printf("\n ИТОГО: %d/%d тестов пройдено \n", passed, total);
    return (passed == total) ? 0 : 1;
}