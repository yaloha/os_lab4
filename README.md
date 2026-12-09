# ОС — лабораторная работа №4: отображаемые в память файлы (вариант 21)

## Сборка

```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug -j
```

Бинарники появятся в `cmake-build-debug/`: `parent` и `child`.

## Запуск

Запускать **из каталога сборки**
```bash
cd cmake-build-debug
```

### Режим 1 — данные из файла

```bash
./parent <файл-нечётных> <файл-чётных> <входной-файл>
# пример:
./parent ../files/odd.txt ../files/even.txt ../files/input.txt
```

### Режим 2 — интерактивный

```bash
./parent
```

Первые две строки — имена выходных файлов, далее строки данных. Конец ввода — `Ctrl+D`.


## Проверка ресурсов

```bash
ls /dev/shm        # пусто
```

## Трассировка системных вызовов

```bash
 strace -f -o trace.log -e trace=openat,close,ftruncate,mmap,munmap,unlink,futex ./parent
```

## Отчёт

`report/ОС ЛР4 Чеботарь Иван.docx`
