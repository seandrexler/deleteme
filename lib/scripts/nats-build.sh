#https://github.com/nats-io/nats.c.git
#pulls nats.c

#!/bin/bash

rm -rf lib &&
mkdir -p lib &&
cd lib &&
cmake .. -DNATS_PROTOBUF_LIBRARY=../../protobuf-c/protobuf-c/.libs/libprotobuf-c.so -DNATS_BUILD_EXAMPLES=OFF &&
make $JFLAG &&
cd .. &&
echo "NATS LIBRARY COMPLETE"
