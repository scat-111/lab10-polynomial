/**
 * @file polynomial.h
 * @brief Библиотека для работы с многочленами одной переменной
 * 
 * Реализует операции над многочленами с вещественными коэффициентами:
 * - вычисление значения в точке
 * - сложение многочленов
 * - умножение многочлена на скаляр
 * - вычисление производной
 * 
 * @author Валяева Мария Алексеевна КБ251
 * @version 1.0
 * @date 2026
 */

#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <stddef.h>

// Коды ошибок библиотеки//
typedef enum {
    POLY_OK = 0,              //success
    POLY_ERR_NULL = -1,       //передан NULL-указатель 
    POLY_ERR_ALLOC = -2,      // oшибка выделения памяти
    POLY_ERR_INVALID_DEG = -3,
    POLY_ERR_DEG_MISMATCH = -4
} poly_err_t;

// Структура многочлена P(x) = ...
typedef struct {
    double *coeff;   
    int deg;         
} polynomial_t;

// создает много член с заданной
poly_err_t polynomial_create(int deg, polynomial_t *out);

//устанавливает коэффициент при заданной степени
poly_err_t polynomial_set_coeff(polynomial_t *p, int power, double value);

//получает коэффициент при заданной степени
poly_err_t polynomial_get_coeff(const polynomial_t *p, int power, double *out);

//вычисляет значение многочлена в точке x
poly_err_t polynomial_eval(const polynomial_t *p, double x, double *result);

//сложение двух многочленов: result = a + b
poly_err_t polynomial_add(const polynomial_t *a, const polynomial_t *b, polynomial_t *result);

//умножение многочлена на скаляр: result = p * scalar
poly_err_t polynomial_mul_scalar(const polynomial_t *p, double scalar, polynomial_t *result);

//вычисление производной многочлена: result = p'
poly_err_t polynomial_derivative(const polynomial_t *p, polynomial_t *result);

// oсвобождает память, занятую многочленом
void polynomial_destroy(polynomial_t *p);

// печать многочлена (для отладки)
void polynomial_print(const polynomial_t *p);

#endif 