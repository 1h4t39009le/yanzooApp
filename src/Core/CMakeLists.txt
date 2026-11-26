set(LIBRARY_NAME coreV2Lib)
add_library(${LIBRARY_NAME} STATIC)
target_include_directories(${LIBRARY_NAME} PUBLIC ${SRC_DIR})

add_subdirectory(Entities)
add_subdirectory(Repo)
add_subdirectory(Session)
add_subdirectory(Sql)

target_link_libraries(${LIBRARY_NAME} PUBLIC
	Qt6::Core
	Qt6::Sql
)

add_subdirectory(v1)
