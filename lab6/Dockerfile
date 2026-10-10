FROM debian:bookworm-slim@sha256:3783cc01769c7b2b1b83a5c5ad96c815348e28ed7da68e2e3687004faa906251
RUN apt-get update && apt-get install -y --no-install-recommends gcc gdb libc6-dev python3 && rm -rf /var/lib/apt/lists/*
WORKDIR /work
COPY original.c fixed.c check.py debug.gdb ./
RUN gcc -g -O0 -fno-stack-protector -Wno-implicit-function-declaration original.c -o original && gcc -g -O1 -no-pie -fsanitize=address -fno-omit-frame-pointer original.c -o original-asan && gcc -g -Wall -Wextra -Werror -D_FORTIFY_SOURCE=2 -O2 -fstack-protector-strong fixed.c -o fixed
USER 10001:10001
CMD ["python3", "check.py"]
