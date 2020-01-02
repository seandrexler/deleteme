#!/bin/bash

cp scripts/protobuf-build.sh protobuf-c &&
cp scripts/nats-build.sh nats &&
cp scripts/natsinterface-build.sh nats-interface &&

cd protobuf-c &&
./protobuf-build.sh &&

cd ../nats &&
./nats-build.sh &&

cd ../nats-interface &&
./natsinterface-build.sh &&

cd ../openfmb-ops-protobuf &&
./generate-protos.sh &&

echo "LIBRARIES HAVE BEEN BUILD SUCCESSFULLY"
