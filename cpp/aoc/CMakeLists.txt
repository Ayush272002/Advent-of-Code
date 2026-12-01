find_package(CURL CONFIG REQUIRED)

include(FetchContent)
FetchContent_Declare(
        dotenv
        GIT_REPOSITORY https://github.com/Ayush272002/dotenv.git
        GIT_TAG        v1.0.1
)
FetchContent_MakeAvailable(dotenv)

file(GLOB_RECURSE AOC_LIB_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
file(GLOB_RECURSE AOC_LIB_HEADERS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_library(aoc_lib STATIC ${AOC_LIB_SOURCES} ${AOC_LIB_HEADERS})
add_library(aoc::aoc ALIAS aoc_lib)

target_compile_features(aoc_lib PUBLIC cxx_std_23)

target_include_directories(aoc_lib PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_definitions(aoc_lib PRIVATE
        AOC_ENV_FILE="${PROJECT_SOURCE_DIR}/.env"
)

target_link_libraries(aoc_lib PRIVATE CURL::libcurl dotenv)
