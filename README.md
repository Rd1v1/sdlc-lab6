# LAB 6 — запуск

Команды выполняются из корня репозитория. Нужен Docker Desktop с Linux engine. Вариант 4 (последняя цифра билета — 0).

```powershell
docker build -t sdlc-lab6:local lab6
docker run --rm --network none --read-only --tmpfs /tmp:rw,noexec,nosuid,size=64m --cap-drop ALL --security-opt no-new-privileges sdlc-lab6:local
```

Результаты gdb, ASan и проверки исправления выводятся в консоль. Контейнер удаляется после завершения.
