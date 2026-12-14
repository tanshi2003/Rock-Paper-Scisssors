FROM gcc:13-bookworm AS build
RUN apt-get update && apt-get install -y --no-install-recommends cmake git libasio-dev libboost-all-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY CMakeLists.txt .
COPY main.cpp .
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j2

FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends libstdc++6 libboost-system1.74.0 libboost-date-time1.74.0 libboost-regex1.74.0 && rm -rf /var/lib/apt/lists/*
COPY --from=build /src/build/game-api /usr/local/bin/game-api
ENV PORT=8080
EXPOSE 8080
CMD ["/usr/local/bin/game-api"]
