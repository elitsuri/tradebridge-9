# Dockerfile for C
FROM alpine:latest AS build
RUN apk add --no-cache gcc make musl-dev postgresql-dev libmicrohttpd-dev
WORKDIR /app
COPY . .
RUN make

FROM alpine:latest
RUN apk add --no-cache libmicrohttpd postgresql-libs
WORKDIR /app
COPY --from=build /app/server .
EXPOSE 8080
CMD ["./server"]
