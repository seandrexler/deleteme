# OPENFMB SUBCRIBER

Pulls data from a nats server for specific device types.

# Build

If you didn't clone recursively, run clean.sh from the root directory.

Change to lib and run the build.sh script. If go libaries are not installed, it will fail at the end - this is ok, though. The libaries that were needed are the cpp files.

Back at the root of the project, run the build.sh script. This will create a directory called build and place all binaries and executables inside.

1. ```./installDeps.h```
1. ```./clean.sh```
1. ```cd lib```
1. ```./build.sh```
1. ```cd ..```
1. ```./build.sh```
1. ```cd build```
1. ```./deleteme```

# Running

If you used the build.sh script in the root, a build directory will be created for you. In there, the executable is openfmb_subscriber. The command line arguements are:

-nats : Connection string for nats. If none are provided, we will attempt to generate one based on environment variables or a default fallback.

-type : The type of device to provide data for. Currently supporeted device types are:
	-breaker
	-ess
	-load
	-recloser
	-regulator
	-shunt
	-solar
	-switch

# Command Line Example

./openfmb_subscriber -nats nats://172.16.1.68:4222 -type breaker
