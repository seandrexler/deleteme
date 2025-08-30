ARG jflag=-j1

FROM alpine AS builder
RUN apk add build-base autoconf automake bash libtool cmake openssl-dev protobuf-dev protobuf-c-dev go
WORKDIR /home
RUN mkdir -p /home/app/build
COPY . app

#build libs
WORKDIR /home/app/lib
RUN JFLAG=$jflag ./build.sh

#build app
WORKDIR /home/app/build
RUN cmake ..
RUN make $jflag

FROM alpine AS app
RUN apk add openssl protobuf protobuf-c
WORKDIR /home
RUN mkdir -p lib
# RUN mkdir -p lib/nats/lib/src lib/nats-interface/lib lib/protobuf-c/protobuf-c/.libs
COPY --from=builder /home/app/build/deleteme .
COPY --from=builder /home/app/lib/nats/lib/src/libnats.so.2.1 /home/app/lib/nats-interface/lib/libnatsinterface.so /usr/lib/

EXPOSE 4222

ENTRYPOINT ["./deleteme"]
