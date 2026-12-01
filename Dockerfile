FROM gcc:14

WORKDIR /app

COPY main.cpp .

RUN apt-get update && apt-get install -y --no-install-recommends curl ca-certificates \
    && curl -fsSL https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h -o httplib.h \
    && g++ -std=c++17 -O2 main.cpp -o calculator -pthread \
    && apt-get purge -y curl \
    && rm -rf /var/lib/apt/lists/*

EXPOSE 8080

CMD ["./calculator"]