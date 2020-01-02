cmake_minimum_required (VERSION 2.8)
cmake_minimum_required (VERSION 2.8 FATAL_ERROR)

project (deleteme)

set (CMAKE_VERSION_MAJOR 0)
set (CMAKE_VERSION_MINOR 0)
set (CMAKE_VERSION_PATCH 1)

# Add includes
include_directories(
  "${CMAKE_SOURCE_DIR}/lib/nats-interface/inc"

  "${CMAKE_SOURCE_DIR}/shared/pbjson"

  "${CMAKE_SOURCE_DIR}/lib/nats/src"

  "${CMAKE_SOURCE_DIR}/lib/rapidjson/include"

  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/breakermodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/commonmodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/essmodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/loadmodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/reclosermodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/regulatormodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/shuntmodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/solarmodule"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/switchmodule"
)

# Add sources
set( CMAKE_SOURCES 
  "${CMAKE_SOURCE_DIR}/src/main.cpp"
  
  "${CMAKE_SOURCE_DIR}/shared/pbjson/pbjson.cpp"

  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/uml.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/breakermodule/breakermodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/commonmodule/commonmodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/essmodule/essmodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/loadmodule/loadmodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/reclosermodule/reclosermodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/regulatormodule/regulatormodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/shuntmodule/shuntmodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/solarmodule/solarmodule.pb.cc"
  "${CMAKE_SOURCE_DIR}/lib/openfmb-ops-protobuf/gen/cpp/openfmb/switchmodule/switchmodule.pb.cc"
)

# Calls the compiler
add_executable( ${PROJECT_NAME} ${CMAKE_SOURCES} )

# Find libraries
find_library( NATS_LIB
  ${CMAKE_SHARED_LIBRARY_PREFIX}nats${CMAKE_SHARED_LIBRARY_SUFFIX}
  PATHS "${CMAKE_SOURCE_DIR}/lib/nats/lib/src"
)

find_library( NATS_INTERFACE_LIB
  ${CMAKE_SHARED_LIBRARY_PREFIX}natsinterface${CMAKE_SHARED_LIBRARY_SUFFIX}
  PATHS "${CMAKE_SOURCE_DIR}/lib/nats-interface/lib"
)

find_library( PROTOBUF_LIB
  ${CMAKE_SHARED_LIBRARY_PREFIX}protobuf${CMAKE_SHARED_LIBRARY_SUFFIX}
)

target_link_libraries( ${PROJECT_NAME} ${NATS_LIB} ${PROTOBUF_LIB} ${NATS_INTERFACE_LIB} )

# Add resource files
#configure_file( "resources/default.json" "resources/default.json" COPYONLY)

# Check for OS
if( UNIX )
  set( CMAKE_DEFINITIONS
    "${CMAKE_DEFINITIONS} -Wall -Wextra -Werror -Wno-deprecated-declarations -Wno-unused-parameter -Wno-comment"
  )
endif()
