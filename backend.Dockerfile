FROM alpine:latest
RUN apk add --no-cache make gcc g++ cmake pnpm

WORKDIR /backend
COPY /packages/backend .

CMD ["pnpm", "dev"]
