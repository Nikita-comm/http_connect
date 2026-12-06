## Установка

Установка зависимостей в Ubuntu

Установка GCC, Make и библиотеки Jansson
sudo apt install build-essential libjansson-dev libmicrohttpd-dev



## Сборка

Сборка программы сервера происходит командой:
make build



## Запуск

Запуск сервера происходит командой:
./output/server "IP сервера" 8080

Если запуск клиента и серверна на одном устройстве, достаточно указать IP вашего устройсва
Ваш IP можно узнать командой:
```bash
ip -br -4 addr show scope global
```
