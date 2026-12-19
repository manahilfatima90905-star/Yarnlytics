FROM ubuntu:24.04 AS build
RUN apt-get update && apt-get install -y --no-install-recommends g++ libboost-json1.83-dev libboost-system1.83-dev libsqlite3-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY api.cpp main.cpp v7.hpp ./
RUN g++ -std=c++17 -O2 api.cpp -o YarnlyticsAPI -lsqlite3 -pthread
FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends libsqlite3-0 caddy && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY --from=build /src/YarnlyticsAPI ./
COPY web ./web
COPY YARNLYTICS.db ./seed.db
COPY Caddyfile start.sh ./
RUN chmod +x start.sh
CMD ["/app/start.sh"]
