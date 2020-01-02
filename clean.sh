#!/bin/bash

cd lib &&
rm -rf rapidjson protobuf-c nats nats-interface openfmb-ops-protobuf &&
cd .. &&

rm -rf build docker.tar.gz &&

git submodule update --init &&

echo "CLEAN COMPLETE"
