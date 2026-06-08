/**
 * @file polynomial.c
 * @brief Реализация библиотеки для работы с многочленами
 */

#include "polynomial.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

/* Вспомогательная функция: проверка валидности многочлена */
static int is_valid_polynomial(const polynomial_t *p) {
    return (p != NULL && p->coeff != NULL && p->deg >= 0);
}

poly_err_t polynomial_create(int deg, 
                            polynomial_t *out) {
    if (out == NULL) {
        return POLY_ERR_NULL;
    }
    
    if (deg < 0) {
        return POLY_ERR_INVALID_DEG;
    }
    
    out->deg = deg;
    out->coeff = (double*)calloc(deg + 1, sizeof(double));
    
    if (out->coeff == NULL && deg >= 0) {
        return POLY_ERR_ALLOC;
    }
    
    return POLY_OK;
}

poly_err_t polynomial_set_coeff(polynomial_t *p, 
                                int power, 
                                double value) {
    if (p == NULL || p->coeff == NULL) {
        return POLY_ERR_NULL;
    }
    
    if (power < 0 || power > p->deg) {
        return POLY_ERR_INVALID_DEG;
    }
    
    p->coeff[power] = value;
    return POLY_OK;
}

poly_err_t polynomial_get_coeff(const polynomial_t *p, 
                                int power, 
                                double *out) {
    if (p == NULL || p->coeff == NULL || out == NULL) {
        return POLY_ERR_NULL;
    }
    
    if (power < 0 || power > p->deg) {
        return POLY_ERR_INVALID_DEG;
    }
    
    *out = p->coeff[power];
    return POLY_OK;
}

poly_err_t polynomial_eval(const polynomial_t *p, 
                            double x, 
                            double *result) {
    if (!is_valid_polynomial(p) || result == NULL) {
        return POLY_ERR_NULL;
    }
    
    double sum = 0.0;
    double x_power = 1.0;
    
    for (int i = 0; i <= p->deg; i++) {
        sum += p->coeff[i] * x_power;
        x_power *= x;
    }
    
    *result = sum;
    return POLY_OK;
}

poly_err_t polynomial_add(const polynomial_t *a,
                        const polynomial_t *b, 
                        polynomial_t *result) {
    if (!is_valid_polynomial(a) || !is_valid_polynomial(b) || result == NULL) {
        return POLY_ERR_NULL;
    }
    
    int max_deg = (a->deg > b->deg) ? a->deg : b->deg;
    poly_err_t err = polynomial_create(max_deg, result);
    if (err != POLY_OK) {
        return err;
    }
    
    for (int i = 0; i <= a->deg; i++) {
        result->coeff[i] += a->coeff[i];
    }
    
    for (int i = 0; i <= b->deg; i++) {
        result->coeff[i] += b->coeff[i];
    }
    
    /* уменьшаем степень, если старшие коэффициенты нулевые */
    while (result->deg > 0 && fabs(result->coeff[result->deg]) < 1e-12) {
        result->deg--;
    }
    
    return POLY_OK;
}

poly_err_t polynomial_mul_scalar(const polynomial_t *p, 
                                double scalar, 
                                polynomial_t *result) {
    if (!is_valid_polynomial(p) || result == NULL) {
        return POLY_ERR_NULL;
    }
    
    poly_err_t err = polynomial_create(p->deg, result);
    if (err != POLY_OK) {
        return err;
    }
    
    for (int i = 0; i <= p->deg; i++) {
        result->coeff[i] = p->coeff[i] * scalar;
    }
    
    return POLY_OK;
}

poly_err_t polynomial_derivative(const polynomial_t *p, 
                                polynomial_t *result) {
    if (!is_valid_polynomial(p) || result == NULL) {
        return POLY_ERR_NULL;
    }
    
    if (p->deg == 0) {
        /* производная константы — нулевой многочлен степени 0 */
        return polynomial_create(0, result);
    }
    
    poly_err_t err = polynomial_create(p->deg - 1, result);
    if (err != POLY_OK) {
        return err;
    }
    
    for (int i = 1; i <= p->deg; i++) {
        result->coeff[i - 1] = p->coeff[i] * i;
    }
    
    return POLY_OK;
}

void polynomial_destroy(polynomial_t *p) {
    if (p != NULL) {
        free(p->coeff);
        p->coeff = NULL;
        p->deg = 0;
    }
}

void polynomial_print(const polynomial_t *p) {
    if (!is_valid_polynomial(p)) {
        printf("(некорректный многочлен)\n");
        return;
    }
    
    int first = 1;
    for (int i = 0; i <= p->deg; i++) {
        double coeff = p->coeff[i];
        if (fabs(coeff) < 1e-12) {
            continue;
        }
        
        if (!first && coeff > 0) {
            printf(" + ");
        } else if (!first && coeff < 0) {
            printf(" - ");
        } else if (first && coeff < 0) {
            printf("-");
        }
        
        double abs_coeff = fabs(coeff);
        if (i == 0) {
            printf("%.2f", abs_coeff);
        } else if (i == 1) {
            printf("%.2f*x", abs_coeff);
        } else {
            printf("%.2f*x^%d", abs_coeff, i);
        }
        
        first = 0;
    }
    
    if (first) {
        printf("0");
    }
    printf("\n");
}