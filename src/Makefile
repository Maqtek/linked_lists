# Тут пишем имя своей программы (без расширения), оно же совпадает с именем файла с кодом (.с)
TARGET= double_linked_list
CC=gcc
CFLAGS=-Wall -Wextra -Wstrict-prototypes -Wmissing-declarations -Wdeclaration-after-statement -Werror -Wunused-result -O2 -ggdb3 -fno-omit-frame-pointer -fno-strict-aliasing -Wsign-compare

all: build run

# Установка необходимых утилит
utilities:
	sudo apt install build-essential -y clang-format valgrind

# Запуск программы
run: $(TARGET)
	./$(TARGET)

# Сборка
build: $(TARGET).o
	$(CC) $(TARGET).o -o $(TARGET)

# Компиляция
$(TARGET).o: $(TARGET).c
	$(CC) -o $(TARGET).o -c $(TARGET).c $(CFLAGS)

# Удаление объектных и исполняемого файлов
clean:
	rm ./*.o $(TARGET)

# Форматирование кода
clang: $(TARGET).c
	clang-format -i $(TARGET).c

# Проверка на наличие утечек
memcheck:
	valgrind --tool=memcheck ./$(TARGET)
