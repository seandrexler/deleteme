#!/bin/bash

mkdir -p lib &&
rm -rf lib/* &&
cd lib &&
cmake .. -DNATS_LIB_PATH=../nats/lib/src &&
make $JFLAG
