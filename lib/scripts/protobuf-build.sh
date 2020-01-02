#https://github.com/protobuf-c/protobuf-c.git
#pulls protobuf-c

#!/bin/bash

./autogen.sh &&
./configure &&
make &&
echo "PROTOBUF LIBRARY COMPLETE"