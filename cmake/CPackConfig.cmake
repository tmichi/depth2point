# make package_source で ソースコードをpackageにする
SET(CPACK_SOURCE_IGNORE_FILES cmake-build-release;cmake-build-debug;build;.git;.DS_Store;.idea)
set(CPACK_SOURCE_GENERATOR "ZIP")
set(CPACK_SOURCE_PACKAGE_FILE_NAME ${CMAKE_PROJECT_NAME}-${CMAKE_PROJECT_VERSION}-src)
add_custom_target(dist
        COMMAND ${CMAKE_CPACK_COMMAND}
)
include(CPack)

