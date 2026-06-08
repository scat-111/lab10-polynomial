# Компилятор (путь к вашему 64-bit GCC)
CC = C:\mingw64\bin\gcc.exe

# Флаги компиляции (предупреждения)
CFLAGS = -Wall -Wextra -Wpedantic

# Флаги для создания DLL
LDFLAGS = -shared

# Имена файлов
LIB = libpolynomial.dll
TEST = test_C.exe
APP = main.exe

# Цель по умолчанию
all: $(LIB)

# Создание DLL
$(LIB): polynomial.o
	$(CC) $(LDFLAGS) -o $(LIB) polynomial.o

# Компиляция объектного файла
polynomial.o: polynomial.c polynomial.h
	$(CC) $(CFLAGS) -c polynomial.c -o polynomial.o

# Сборка и запуск C-тестов
test: $(TEST)
$(TEST): test_C.c $(LIB)
	$(CC) $(CFLAGS) test_C.c -o $(TEST) -L. -lpolynomial
	./$(TEST)

# Сборка и запуск демо-программы
run: $(APP)
$(APP): main.c $(LIB)
	$(CC) $(CFLAGS) main.c -o $(APP) -L. -lpolynomial
	./$(APP)

# Запуск Python-тестов
py-test:
	python test_python.py

# Очистка (удаление всех собранных файлов)
clean:
	del /Q *.o *.dll *.exe 2>nul

# Очистка всего (включая результаты тестов)
distclean: clean