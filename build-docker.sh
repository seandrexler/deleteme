#!/bin/bash

# set the organization name
ORG="${@-seand003}/"

# clean the project
OUTPUT=$("./clean.sh")
echo $OUTPUT

# make sure git submodules are up to date
OUTPUT=$(git submodule update --init --recursive)
echo $OUTPUT

GIT_SHORT_HASH="$(git rev-parse --short HEAD)"
# git rev-parse HEAD | cut -c1-8; # alternate method for fetching a bigger hash

# specify the platforms you want to target; e.g. linux/amd64, linux/arm64, linux/arm/v7, linux/arm/v6
# BUILDX_PLATFORM="linux/amd64,linux/arm/v7"
BUILDX_PLATFORM="linux/amd64"

# specify output for docker-container driver;
# To push result image into registry use --push or to load image into docker use --load
# Note: --load will not work locally if you build for anything other than linux/amd64
# OUTPUT="--push"
OUTPUT="--load"

# generate the name for the app using the org and repo
APP_NAME="$(basename -s .git `git config --get remote.origin.url`)"
if [ -z $APP_NAME ]; then
    APP_NAME="${PWD##*/}"
fi
REPO_NAME="${ORG}${APP_NAME}"

# create a builder for mutli-arch and switch to it
docker buildx create --use --driver docker-container --name multi-arch-builder --platform=$BUILDX_PLATFORM
docker buildx inspect --bootstrap multi-arch-builder

# build the app container for amd64 and arm architectures
docker buildx build --platform $BUILDX_PLATFORM \
--build-arg jflag=-j6 \
-t $REPO_NAME:$GIT_SHORT_HASH -t $REPO_NAME \
-f default.dockerfile . --load

# cleanup; switch back to the default builder and remove the builder previously created
docker buildx use default
docker buildx rm multi-arch-builder
