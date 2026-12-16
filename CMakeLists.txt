cmake_minimum_required(VERSION 3.14)
project(Projet_OpenCV_CMake)

set(CMAKE_CXX_STANDARD 17)
find_package(OpenCV REQUIRED)

include_directories(include ${OpenCV_INCLUDE_DIRS})

add_executable(croix
        src/croix.cpp
)
target_link_libraries(croix ${OpenCV_LIBS})

add_executable(case_vide
                src/case_vide.cpp
                src/case_vide_test.cpp
        src/recadrer_image.cpp
        src/identifier_picto.cpp
        src/test_identification.cpp
)
target_include_directories(case_vide PRIVATE include)
target_link_libraries(case_vide ${OpenCV_LIBS})

add_executable(identification
        src/test_identification.cpp
        src/identifier_picto.cpp
        src/recadrer_image.cpp
)
target_include_directories(identification PRIVATE include)
target_link_libraries(identification ${OpenCV_LIBS})


add_executable(filtre22
        src/filtre22.cpp
)
add_executable(segmentation_cellule
        src/segmentation_cellule.cpp
        include/segmentation_cellule.hpp
)
target_link_libraries(filtre22 ${OpenCV_LIBS})

add_executable(segmentation
        src/segmentation.cpp
        src/take_num_page.cpp
        include/take_num_page.hpp
        include/segmentation.hpp
)
target_link_libraries(segmentation ${OpenCV_LIBS})

add_executable(Projet_OpenCV_CMake
        include/histogram.hpp
        src/histogram.cpp
        src/identifier_taille.cpp
        include/identifier_taille.hpp
        src/main_test_opencv.cpp
        src/take_num_page.cpp
        include/take_num_page.hpp
        src/segmentation.cpp
        include/segmentation.hpp
        src/segmentation_cellule.cpp
        include/segmentation_cellule.hpp
        src/case_vide.cpp
        include/case_vide.hpp
        src/identifier_picto.cpp
        include/identifier_picto.hpp
        src/recadrer_image.cpp
        include/recadrer_image.hpp
        src/binarisation.cpp
        include/binarisation.hpp
)
target_link_libraries(Projet_OpenCV_CMake ${OpenCV_LIBS})
