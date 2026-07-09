
# ============================================================
# 共通設定
# ============================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 共通フラグ（全環境共通）
set(COMMON_DEFS "-D_SILENCE_ALL_CXX17_DEPRECATION_WARNINGS")  # MSVCでもC++20警告を抑制
set(COMMON_FLAGS "-fexceptions -fstack-protector-strong")      # 安全性強化（GCC/Clang）

# ============================================================
# Windows (MSVC)
# ============================================================
if (MSVC)
    set(MI_OS "Windows (MSVC)")
    # /permissive- : 標準準拠モード
    # /Zc:__cplusplus : 正しい __cplusplus 定義
    # /EHsc : C++例外
    # /utf-8 : UTF-8ソース文字コード
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /permissive- /Zc:__cplusplus /EHsc /utf-8 /W4 /WX- /analyze /FC")

    # 追加の有用な警告制御
    # /external:W0 : 外部ヘッダの警告を非表示にする（自作コードに集中）
    add_compile_options(/external:W0)

    # ビルドタイプ別設定
    set(CMAKE_CXX_FLAGS_DEBUG "/Od /Zi /MTd")
    set(CMAKE_CXX_FLAGS_RELEASE "/O2 /DNDEBUG /MT")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "/O2 /Zi /MT")
    set(CMAKE_CXX_FLAGS_MINSIZEREL "/O1 /DNDEBUG /MT")

    # ============================================================
    # Linux (GCC or Clang)
    # ============================================================
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(MI_OS "Linux")
    # 警告を最大限有効化
    set(WARN_FLAGS "-Wall -Wextra -Wpedantic -Wshadow -Wcast-align -Wcast-qual -Wconversion -Wsign-conversion \
                    -Wstrict-aliasing -Wstrict-overflow=5 -Wdouble-promotion -Wnull-dereference -Wnon-virtual-dtor \
                    -Wold-style-cast -Woverloaded-virtual -Wpointer-arith -Wuninitialized -Wunused -Wundef \
                    -Wredundant-decls -Wfloat-equal -Wswitch-enum -Wformat=2 -Wmissing-include-dirs -Wlogical-op \
                    -Wuseless-cast -Wduplicated-cond -Wduplicated-branches -Wno-unknown-pragmas")

    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${COMMON_FLAGS} ${WARN_FLAGS}")
    set(CMAKE_CXX_FLAGS_DEBUG "-g3 -O0")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O2 -g3")
    set(CMAKE_CXX_FLAGS_MINSIZEREL "-Os -DNDEBUG")

    # ============================================================
    # macOS (AppleClang)
    # ============================================================
elseif (APPLE)
    set(CMAKE_MACOSX_RPATH 1)
    if (CMAKE_SYSTEM_PROCESSOR STREQUAL "arm64")
        set(MI_OS "macOS (Apple Silicon)")
    else()
        set(MI_OS "macOS (Intel)")
    endif()

    set(WARN_FLAGS "-Wall -Wextra -Wpedantic -Wshadow -Wcast-align -Wcast-qual -Wconversion -Wsign-conversion \
                    -Wfloat-equal -Wold-style-cast -Woverloaded-virtual -Wpointer-arith -Wredundant-decls \
                    -Wnon-virtual-dtor -Wswitch-enum -Wundef -Wuninitialized -Wunused -Wformat=2")

    # Clang特有: -Weverything も可だが外部ライブラリが多い場合は多すぎるので省略
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${COMMON_FLAGS} ${WARN_FLAGS}")
    set(CMAKE_CXX_FLAGS_DEBUG "-g3 -O0")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O2 -g3")
    set(CMAKE_CXX_FLAGS_MINSIZEREL "-Os -DNDEBUG")

else()
    message(WARNING "Unknown platform. Default flags applied.")
endif()

# ============================================================
# 確認出力
# ============================================================
message(STATUS "Target OS: ${MI_OS}")
message(STATUS "C++ Flags: ${CMAKE_CXX_FLAGS}")
message(STATUS "Build Type Flags (Debug/Release): ${CMAKE_BUILD_TYPE}")