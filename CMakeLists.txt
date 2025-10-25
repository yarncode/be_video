cmake_minimum_required(VERSION 3.10)
project(RTSPServer)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)
find_package(uuid REQUIRED)

# Find GStreamer libraries
pkg_check_modules(GSTREAMER REQUIRED gstreamer-1.0)
pkg_check_modules(GSTREAMER_RTSP_SERVER REQUIRED gstreamer-rtsp-server-1.0)
pkg_check_modules(GSTREAMER_APP REQUIRED gstreamer-app-1.0)
pkg_check_modules(GLIB REQUIRED glib-2.0)

# Find threading library
find_package(Threads REQUIRED)

# Add executable with all source files
add_executable(rtsp_server
    src/main.cpp
    src/rtmp/rtmp_server.cpp
)

# Include directories
target_include_directories(rtsp_server PRIVATE
    ${GSTREAMER_INCLUDE_DIRS}
    ${GSTREAMER_RTSP_SERVER_INCLUDE_DIRS}
    ${GSTREAMER_APP_INCLUDE_DIRS}
    ${GLIB_INCLUDE_DIRS}
    ${UUID_INCLUDE_DIRS}
    src/
)

# Link libraries
target_link_libraries(rtsp_server
    ${GSTREAMER_LIBRARIES}
    ${GSTREAMER_RTSP_SERVER_LIBRARIES}
    ${GSTREAMER_APP_LIBRARIES}
    ${GLIB_LIBRARIES}
    ${UUID_LIBRARIES}
    Threads::Threads
)

# Compiler flags
target_compile_options(rtsp_server PRIVATE
    ${GSTREAMER_CFLAGS_OTHER}
    ${GSTREAMER_RTSP_SERVER_CFLAGS_OTHER}
    ${GSTREAMER_APP_CFLAGS_OTHER}
    ${GLIB_CFLAGS_OTHER}
)
