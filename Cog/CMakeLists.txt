
# Create the 'CoG' static library
add_library(Cog STATIC)

# Get all the source files
file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
target_sources(Cog PRIVATE "${SRC}")

# Get all the include files
target_include_directories(Cog PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/"
)