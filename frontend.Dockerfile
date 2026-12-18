FROM alpine:latest
RUN apk add --no-cache pnpm

WORKDIR /frontend

COPY packages/frontend .

CMD ["pnpm", "dev", "--host"]
