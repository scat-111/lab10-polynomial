import ctypes
import sys

# Загружаем DLL из текущей папки
lib = ctypes.CDLL('./libpolynomial.dll')

class polynomial_t(ctypes.Structure):
    _fields_ = [
        ("coeff", ctypes.POINTER(ctypes.c_double)),
        ("deg", ctypes.c_int)
    ]

# Настройка типов для всех функций
lib.polynomial_create.argtypes = [ctypes.c_int, 
                                  ctypes.POINTER(polynomial_t)]
lib.polynomial_create.restype = ctypes.c_int

lib.polynomial_set_coeff.argtypes = [ctypes.POINTER(polynomial_t), 
                                     ctypes.c_int, 
                                     ctypes.c_double]
lib.polynomial_set_coeff.restype = ctypes.c_int

lib.polynomial_get_coeff.argtypes = [ctypes.POINTER(polynomial_t), 
                                     ctypes.c_int, 
                                     ctypes.POINTER(ctypes.c_double)]
lib.polynomial_get_coeff.restype = ctypes.c_int

lib.polynomial_eval.argtypes = [ctypes.POINTER(polynomial_t), 
                                ctypes.c_double, 
                                ctypes.POINTER(ctypes.c_double)]
lib.polynomial_eval.restype = ctypes.c_int

lib.polynomial_add.argtypes = [ctypes.POINTER(polynomial_t), 
                               ctypes.POINTER(polynomial_t), 
                               ctypes.POINTER(polynomial_t)]
lib.polynomial_add.restype = ctypes.c_int

lib.polynomial_mul_scalar.argtypes = [ctypes.POINTER(polynomial_t), 
                                      ctypes.c_double, 
                                      ctypes.POINTER(polynomial_t)]
lib.polynomial_mul_scalar.restype = ctypes.c_int

lib.polynomial_derivative.argtypes = [ctypes.POINTER(polynomial_t), 
                                      ctypes.POINTER(polynomial_t)]
lib.polynomial_derivative.restype = ctypes.c_int

lib.polynomial_destroy.argtypes = [ctypes.POINTER(polynomial_t)]
lib.polynomial_destroy.restype = None

def create_polynomial(deg, coeffs):
    p = polynomial_t()
    status = lib.polynomial_create(deg, ctypes.byref(p))
    if status != 0:
        raise RuntimeError(f"oшибка создания: {status}")
    for i, val in enumerate(coeffs):
        lib.polynomial_set_coeff(ctypes.byref(p), i, val)
    return p

def test_create():
    print("ТЕСТ 1: Создание многочлена")
    p = create_polynomial(2, [3.0, 2.0, 1.0])
    val = ctypes.c_double()
    lib.polynomial_get_coeff(ctypes.byref(p), 1, ctypes.byref(val))
    assert abs(val.value - 2.0) < 1e-9
    print("Пройден")
    lib.polynomial_destroy(ctypes.byref(p))

def test_eval():
    print("ТЕСТ 2: Вычисление значения")
    p = create_polynomial(2, [1.0, 2.0, 3.0])
    result = ctypes.c_double()
    lib.polynomial_eval(ctypes.byref(p), 2.0, ctypes.byref(result))
    assert abs(result.value - 17.0) < 1e-9
    print("Пройден")
    lib.polynomial_destroy(ctypes.byref(p))

def test_add():
    print("ТЕСТ 3: Сложение")
    a = create_polynomial(2, [1.0, 2.0, 3.0])
    b = create_polynomial(1, [5.0, 1.0])
    result = polynomial_t()
    lib.polynomial_add(ctypes.byref(a), 
                       ctypes.byref(b), 
                       ctypes.byref(result))
    val = ctypes.c_double()
    lib.polynomial_get_coeff(ctypes.byref(result), 0, ctypes.byref(val))
    assert abs(val.value - 6.0) < 1e-9
    print("Пройден")
    lib.polynomial_destroy(ctypes.byref(a))
    lib.polynomial_destroy(ctypes.byref(b))
    lib.polynomial_destroy(ctypes.byref(result))

def test_mul_scalar():
    print("ТЕСТ 4: Умножение на скаляр")
    p = create_polynomial(2, [1.0, 2.0, 3.0])
    result = polynomial_t()
    lib.polynomial_mul_scalar(ctypes.byref(p), 2.0, ctypes.byref(result))
    val = ctypes.c_double()
    lib.polynomial_get_coeff(ctypes.byref(result), 2, ctypes.byref(val))
    assert abs(val.value - 6.0) < 1e-9
    print("Пройден")
    lib.polynomial_destroy(ctypes.byref(p))
    lib.polynomial_destroy(ctypes.byref(result))

def test_derivative():
    print("ТЕСТ 5: Производная")
    p = create_polynomial(3, [5.0, 4.0, 3.0, 2.0])
    result = polynomial_t()
    lib.polynomial_derivative(ctypes.byref(p), 
                              ctypes.byref(result))
    val = ctypes.c_double()
    lib.polynomial_get_coeff(ctypes.byref(result), 0, ctypes.byref(val))
    assert abs(val.value - 4.0) < 1e-9
    lib.polynomial_get_coeff(ctypes.byref(result), 2, ctypes.byref(val))
    assert abs(val.value - 6.0) < 1e-9
    print("Пройден")
    lib.polynomial_destroy(ctypes.byref(p))
    lib.polynomial_destroy(ctypes.byref(result))

if __name__ == "__main__":
    try:
        test_create()
        test_eval()
        test_add()
        test_mul_scalar()
        test_derivative()
        print("\n ВСЕ ТЕСТЫ ПРОЙДЕНЫ")
    except AssertionError:
        print("\n ТЕСТ НЕ ПРОЙДЕН")
        sys.exit(1)
    except Exception as e:
        print(f"\n ОШИБКА: {e}")
        sys.exit(2)