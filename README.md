# LAB 6 — самостоятельный репозиторий

## Стек

C, gcc12, gdb13.1, glibc, AddressSanitizer, Python3.11 для сценария. Инструменты
устанавливаются только внутри Docker image Debian bookworm-slim с закреплённым
digest. Системные gcc/gdb не требуются. Проверенный ABI — Linux x86-64.

## Запуск

Все команды из корня этого репозитория. Python3.13+, Docker Desktop/Linux engine там, где вызывается Docker. Проектные зависимости не устанавливаются глобально.

```powershell
docker build -t sdlc-lab6:local lab6
docker run --rm --network none --read-only --tmpfs /tmp:rw,noexec,nosuid,size=64m --cap-drop ALL --security-opt no-new-privileges sdlc-lab6:local
```



## Объяснение кода

`original.c` сохраняет логику задания: malloc(32) для arg, malloc(1024) для cmd,
gets без ограничения, blacklist checkArg, strcat, system. В современном заголовке
gets отсутствует, поэтому добавлено объявление для учебной сборки.
При 48 A + MARKER запись выходит из arg и меняет соседний cmd. На данном
allocator расстояние равно48; это наблюдение, не гарантия языка C.

`debug.gdb` ставит breakpoint после checkArg до strcat/system, подаёт файл из
/tmp, печатает расстояние, байты и строку cmd, затем завершает отладку. Изменённая
команда не выполняется. ASLR не выключается; relative layout показывается реально.

`check.py` сравнивает exit codes и содержимое gdb/ASan, проверяет fixed на обычном,
длинном, пустом вводе, метасимволах, имени `-a` и нескольких строках. ASan-сборка
non-PIE с symbolize=0 избегает прежней нестабильности symbolizer; обычная
gdb-сборка сохраняет PIE. Адреса при необходимости расшифровываются addr2line.

`fixed.c` использует fgets в 32-байтовый буфер и проверяет усечение, допускает
до31 байта пути, отказывает на EOF/пустой строке. execl запускает фиксированный
/bin/ls с отдельными argv и `--`: shell-метасимволы становятся частью имени,
`-a` не превращается в опцию. Нет setreuid и конструирования shell-строки.
Компиляция fixed: Wall/Wextra/Werror, FORTIFY_SOURCE2, stack-protector-strong.

## Материалы и ограничения

- [lab6-report.md](docs/lab6-report.md)

Исходный README лабораторной: [lab6/README.md](lab6/README.md). Он сохранён как историческая документация монорепозитория; актуальные самостоятельные команды приведены выше. Evidence относится к исходному аудиту 10.10.2026 и не выдаётся за новый запуск этого репозитория. Свежая проверка разделения — VALIDATION.md.

Уязвимые упражнения/сканеры используются только в собственном loopback-стенде. Не запускать несколько копий Docker-стенда одновременно: порты и имена сервисов фиксированы.
