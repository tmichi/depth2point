IF (glfw3_FOUND)
    find_library(GLFW_LIBRARY
            NAMES "glfw"
            PATHS
            /usr
            /usr/local
            /opt/homebrew
            PATH_SUFFIXES "lib"
            )
    IF (NOT TARGET mi::glfw)
        add_library(mi::glfw UNKNOWN IMPORTED)
        set_target_properties(mi::glfw PROPERTIES
                IMPORTED_LINK_INTERFACE_LANGUAGES "CXX"
                IMPORTED_LOCATION "${GLFW_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${GLFW_INCLUDE_DIR}"
                )
    else ()
        message("glfw3 not found")
    endif ()
endif ()