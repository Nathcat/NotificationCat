FROM fedora:44 AS build
RUN dnf install -y make gcc g++ cmake pnpm

WORKDIR /srv/backend
COPY /packages/backend .

RUN pnpm build

FROM fedora:44

WORKDIR /srv/backend
COPY --from=build /srv/backend/build .
RUN dnf install -y cmake
RUN cmake --install .

CMD ["./NotificationCat"]

