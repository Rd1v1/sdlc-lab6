FROM debian:bookworm-slim
RUN apt-get update \
    && apt-get install -y --no-install-recommends gcc libc6-dev gdb \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /lab
COPY fixed.c check.sh ./
RUN gcc -std=c17 -Wall -Wextra -Wpedantic -Werror -Wformat=2 \
    -fstack-protector-strong -Og -g fixed.c -o fixed \
    && gcc -std=c17 -Wall -Wextra -Wpedantic -Werror -Wformat=2 \
    -fstack-protector-strong -O1 -g -fsanitize=address,undefined \
    -fno-sanitize-recover=all -fno-omit-frame-pointer -no-pie fixed.c -o checked
USER 10001:10001
CMD ["sh", "check.sh"]
