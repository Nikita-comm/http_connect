# Инструменты Windows x64

Компилятор GCC/G++ 15.2.0, заголовки и библиотеки MinGW-w64 11.0.1, GNU Binutils 2.45.1, GNU Make 4.4.1 и GDB 17.1 взяты из дистрибутива MinGW 20.0 Стефана Лававея. Оригинальные бинарные файлы и заголовки четырёх компонентов перепакованы в ZIP для распаковки штатными средствами Windows. [Описание и состав дистрибутива](https://nuwen.net/mingw.html) · [Исходный комплект компонентов](https://nuwen.net/files/mingw/components-20.0.7z)

| Файл | Назначение |
| --- | --- |
| `make.exe` | Запускает Makefile до распаковки комплекта. |
| `programs-20.0.zip` | Компиляторы, ассемблер, компоновщик, отладчик и вспомогательные программы. |
| `sdk-20.0.zip` | Системные заголовки, стандартная библиотека C++, объектные файлы и библиотеки линковки. |

## Исходные тексты и лицензии

Инструкции, патчи и скрипты воспроизведения сборок публикует составитель дистрибутива. Основные проекты публикуют исходники соответствующих версий по ссылкам ниже. [Скрипты сборки MinGW Distro](https://github.com/StephanTLavavej/mingw-distro) · [Инструкции составителя](https://nuwen.net/mingw.html#build)

- [GCC 15.2.0](https://ftp.gnu.org/gnu/gcc/gcc-15.2.0/gcc-15.2.0.tar.xz)
- [GNU Binutils 2.45.1](https://ftp.gnu.org/gnu/binutils/binutils-2.45.1.tar.xz)
- [GNU Make 4.4.1](https://ftp.gnu.org/gnu/make/make-4.4.1.tar.gz)
- [GDB 17.1](https://ftp.gnu.org/gnu/gdb/gdb-17.1.tar.xz)
- [MinGW-w64 11.0.1](https://github.com/mingw-w64/mingw-w64/tree/v11.0.1)

Тексты лицензий входят в каталог [licenses](licenses). В заголовочных файлах сохранены уведомления авторов. [GNU GPL v3](licenses/COPYING3) · [GNU LGPL v2.1](licenses/COPYING.LIB) · [GCC Runtime Library Exception](licenses/COPYING.RUNTIME) · [Условия MinGW-w64](licenses/mingw-w64-COPYING)

