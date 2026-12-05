# ini-converter-cpp

[English](#english) | [Русский](#русский)

---

## English

A few small C++ programs that read an INI file and convert it to other formats. The INI file is read by hand, without any ready-made libraries. The messages of the programs are in Russian.

### What is inside

| File | What it does |
| :--- | :--- |
| `main.cpp` | Reads `schedule.ini` and prints every value as `section \| key \| value` |
| `dop1.cpp` | Reads `schedule.ini` and writes `schedule.ron` |
| `dop3.cpp` | Reads `schedule.ini` and writes `schedule.xml` |
| `dop4.cpp` | Speed test: runs reading and converting 100 times and prints the time |

### How the reading works

The program goes through the file line by line:

1. Spaces at the start and at the end of the line are removed.
2. A line in `[brackets]` is a section name.
3. A line that starts with `;` or `#` is a comment and is skipped.
4. Any other line is split at the first `=`. The left part is the key, the right part is the value.

If a section has no closing bracket, or a line has no key, the program prints `Ошибка в строке N` ("error in line N") and stops.

### Example

`schedule.ini`:

```
[day]
name = Вторник

[lesson1]
time = 08:10-09:40
room = 1320
```

`main.cpp` prints:

```
day | name | Вторник
lesson1 | time | 08:10-09:40
lesson1 | room | 1320
```

`dop1.cpp` writes this to `schedule.ron`. Values made only of digits are written as numbers, everything else as text in quotes:

```
(
    day: (
        name: "Вторник",
    ),
    lesson1: (
        time: "08:10-09:40",
        room: 1320,
    ),
)
```

`dop3.cpp` writes this to `schedule.xml`. The symbols `&`, `<` and `>` are replaced with `&amp;`, `&lt;` and `&gt;`:

```
<?xml version='1.0' encoding='UTF-8'?>
<schedule>
    <day>
        <name>Вторник</name>
    </day>
    <lesson1>
        <time>08:10-09:40</time>
        <room>1320</room>
    </lesson1>
</schedule>
```

### Speed test

`dop4.cpp` repeats every action 100 times: only reading the INI file, reading and making RON, reading and making XML. It prints the time of each in milliseconds. The result is not written to a file but to an empty stream, so the speed of the disk does not change the numbers.

### Run

```
g++ main.cpp -o parser
g++ dop1.cpp -o to_ron
g++ dop3.cpp -o to_xml
g++ dop4.cpp -o speed_test
```

Run the programs from the folder where `schedule.ini` is. All of them start with `system("chcp 65001 > nul")`. It switches the Windows console to UTF-8 so Russian text is shown right. On Linux or macOS you can delete this line.

### Limits

- Up to 1000 key and value pairs.
- A value must be on one line.
- Section and key names are used as XML tags, so they must not have spaces.

---

## Русский

Несколько небольших программ на C++, которые читают INI-файл и переводят его в другие форматы. INI читается вручную, без готовых библиотек.

### Что внутри

| Файл | Что делает |
| :--- | :--- |
| `main.cpp` | Читает `schedule.ini` и выводит каждое значение как `секция \| ключ \| значение` |
| `dop1.cpp` | Читает `schedule.ini` и записывает `schedule.ron` |
| `dop3.cpp` | Читает `schedule.ini` и записывает `schedule.xml` |
| `dop4.cpp` | Проверка скорости: выполняет чтение и перевод 100 раз и выводит время |

### Как работает чтение

Программа идёт по файлу построчно:

1. Пробелы в начале и в конце строки убираются.
2. Строка в `[скобках]` это название секции.
3. Строка, которая начинается с `;` или `#`, это комментарий, она пропускается.
4. Любая другая строка делится по первому знаку `=`. Левая часть это ключ, правая значение.

Если у секции нет закрывающей скобки или в строке нет ключа, программа выводит `Ошибка в строке N` и останавливается.

### Пример

`schedule.ini`:

```
[day]
name = Вторник

[lesson1]
time = 08:10-09:40
room = 1320
```

`main.cpp` выводит:

```
day | name | Вторник
lesson1 | time | 08:10-09:40
lesson1 | room | 1320
```

`dop1.cpp` записывает в `schedule.ron` вот это. Значения только из цифр пишутся числом, всё остальное текстом в кавычках:

```
(
    day: (
        name: "Вторник",
    ),
    lesson1: (
        time: "08:10-09:40",
        room: 1320,
    ),
)
```

`dop3.cpp` записывает в `schedule.xml` вот это. Символы `&`, `<` и `>` заменяются на `&amp;`, `&lt;` и `&gt;`:

```
<?xml version='1.0' encoding='UTF-8'?>
<schedule>
    <day>
        <name>Вторник</name>
    </day>
    <lesson1>
        <time>08:10-09:40</time>
        <room>1320</room>
    </lesson1>
</schedule>
```

### Проверка скорости

`dop4.cpp` повторяет каждое действие 100 раз: только чтение INI, чтение и создание RON, чтение и создание XML. Для каждого выводится время в миллисекундах. Результат пишется не в файл, а в пустой поток, поэтому скорость диска не влияет на числа.

### Запуск

```
g++ main.cpp -o parser
g++ dop1.cpp -o to_ron
g++ dop3.cpp -o to_xml
g++ dop4.cpp -o speed_test
```

Запускай программы из папки, где лежит `schedule.ini`. Все они начинаются со строки `system("chcp 65001 > nul")`. Она переключает консоль Windows на UTF-8, чтобы русский текст отображался правильно. В Linux и macOS эту строку можно удалить.

### Ограничения

- Не больше 1000 пар «ключ и значение».
- Значение должно быть в одной строке.
- Названия секций и ключей используются как теги XML, поэтому в них не должно быть пробелов.
