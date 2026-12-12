# Лабораторная работа № 4. Вариант 17

`Eco.MemoryManager1Lab` выделяет и освобождает память по алгоритму Tertiary buddy system. Для работы нужна область 4096 байт, выровненная на 64 байта. `get_Status` и `get_UsedBlocks` учитывают размеры выданных блоков с округлением. UnitTest получает компонент через шину Eco и выводит результат на экран Raspberry Pi 3B.

## Сборка и запуск в WSL

Нужны `make`, GCC из папки курса (`eco-aarch64-none-elf-gcc-13.2.0-linux-x86_64`), Eco.Framework от 01.12.2026 и `qemu-system-aarch64`. Для окна QEMU в Ubuntu WSL нужны WSLg и пакет `qemu-system-gui`. По умолчанию Makefile ищет GCC в `~/Dev/Tools`, а Eco.Framework в `~/Dev/Eco.Framework-20261201`. Для других путей задайте `ECO_TOOLCHAIN` и `ECO_FRAMEWORK`.

Команды выполняются из корня репозитория.

```sh
config=MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
make -C "$config"
bash "$config/run.sh"
```

В окне QEMU должно появиться `PASS Lab 4 result`. Готовый `kernel8.img` лежит рядом с `run.sh`. Статическая библиотека компонента находится в `Eco.MemoryManager1Lab/BuildFiles/EcoOS/arm64-v8a/StaticRelease`.

Для отладочной сборки выполните `make -C "$config" DEBUG=1`, затем `DEBUG=1 bash "$config/run.sh"`. Отладочный образ лежит в `$config/debug/kernel8.img`. `make -C "$config" clean` очищает Release, а `make -C "$config" DEBUG=1 clean` очищает Debug.
