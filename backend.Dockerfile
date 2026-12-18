FROM fedora:44 AS build
RUN dnf install -y make gcc g++ cmake pnpm git wget

WORKDIR /srv/backend
COPY /packages/backend .

RUN wget https://dev.mysql.com/get/mysql97-community-release-fc44-1.noarch.rpm
RUN dnf install -y mysql97-community-release-fc44-1.noarch.rpm
RUN dnf install -y mysql-connector-c++ mysql-connector-c++-devel mysql-connector-c++-jdbc

RUN git clone https://github.com/yhirose/cpp-httplib libs/httplib
WORKDIR libs/httplib
RUN git checkout v0.72.0
RUN cmake -B build && cmake --build build && cmake --install build
WORKDIR ../..

RUN git clone https://github.com/Nathcat/CPP-API-Server libs/apiserver
WORKDIR libs/apiserver
RUN cmake -B build && cmake --build build && cmake --install build
WORKDIR ../..

RUN git clone https://github.com/nlohmann/json/tree/v3.12.0 libs/json
WORKDIR libs/json
RUN git checkout v3.12.0
RUN cmake -B build && cmake --build build && cmake --install build
WORKDIR ../..

RUN pnpm build

FROM fedora:44

WORKDIR /srv/backend
COPY --from=build /srv/backend/build .

CMD ["./NotificationCat"]

