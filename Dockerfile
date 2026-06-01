FROM ubuntu:22.04 AS builder

# исключаем диалоги
ENV DEBIAN_FRONTEND=noninteractive

# Устанавливаем все зависимости для компиляции С++ в Linux
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    && rm -rf /var/lib/apt/lists/*

# Устанавливаем рабочую директорию для сборки
WORKDIR /app

# Копируем исходный код проекта в контейнер кроме .dockerignore
COPY . .

# Создаем папку сборки, конфигурируем CMake и компилируем проект
RUN mkdir -p build && cd build && \
    cmake -DCMAKE_BUILD_TYPE=Release .. && \
    cmake --build .

# Автоматический запуск тестов при сборке образа, если хоть один тест упадет — сборка прервется.
RUN cd build && \
    ./tests/run_unit_tests && \
    ./tests/scenario_isolation && \
    ./tests/scenario_rollback

FROM ubuntu:22.04

# Устанавливаем рабочую директорию внутри финального контейнера
WORKDIR /root/

# Копируем сам скомпилированный сервер из первой стадии
COPY --from=builder /app/build/kv_server .

# Создаем структуру папок для тестов и копируем скомпилированные бинарники тестов
RUN mkdir -p tests
COPY --from=builder /app/build/tests/run_unit_tests ./tests/
COPY --from=builder /app/build/tests/scenario_isolation ./tests/
COPY --from=builder /app/build/tests/scenario_rollback ./tests/

EXPOSE 8081

ENTRYPOINT ["./kv_server"]

CMD ["8081"]