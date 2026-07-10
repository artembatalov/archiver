add_executable(hamarc
    main.cpp
    hamarc/hamarc.cpp
    hamarc/fileio.cpp
    hamarc/argparser.cpp
)

target_compile_features(hamarc PRIVATE cxx_std_20)
